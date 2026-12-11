#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <ctype.h>

#include "cspl-parse.h"

static bool parse_illumination(char **s);
static void parse_comment(char **s);
static void parse_block_comment(char **s);
static cspl_include *parse_include(char **s);
static cspl_enum *parse_enum(char **s);
static cspl_enumerations *parse_cspl_enumerations(char **s);
static cspl_enumeration *parse_cspl_enumeration(char **s);
static cspl_union *parse_union(char **s);
static cspl_struct *parse_struct(char **s);
static cspl_members *parse_cspl_members(char **s);
static cspl_member *parse_cspl_member(char **s);
static char *parse_identifier(char **s);
static char *parse_integer(char **s);
static char *parse_type_name(char **s, cspl_source_type *type);
static char **parse_type_words(char **s);
static void free_type_words(char **tws);
static char *type_words_to_type_name(char **tws);
static bool valid_type_words(char **tws);
static unsigned int type_word_to_code(char *tw);
static uint32_t type_words_signature(char **tws);
static char *parse_type_word(char **s);
static unsigned int parse_pointers(char **s);
static cspl_arrays *parse_cspl_arrays(char **s);
static cspl_array *parse_cspl_array(char **s);
static bool parse_open_block(char **s);
static bool parse_close_block(char **s);

static void gather_includes(cspl_project *p);
static void assign_sources(cspl_project *p);
static void expand_anonymous_members(cspl_project *p);
static void synthesize_includes(cspl_project *p);

static bool is_stdint_type(char *type_name);
static bool has_anonymous_members(cspl_declaration *d);
static bool type_exists_in_project(cspl_project *p, char *type_name);
static void fix_cspl_enumeration_values(cspl_enumerations *es);
static char *filename_to_project_name(const char *filename);
static char *find_path(cspl_include_directories *id, char *name);

bool fatal_error = false;

bool cspl_parse_files(cspl_project *proj, int n_files, char **files)
{
  int i;
  cspl_include *id;
  char *file_name;
  int errors = true;

  if (!proj || (n_files <= 0) || !files) goto exit;

  for (i = 0; i < n_files; i++)
  {
    file_name = files[i];

    if (!cspl_options_get_proj_name(proj->options))
      cspl_options_set_proj_name(proj->options,
                                 filename_to_project_name(file_name));
      
    if (cspl_parse_file(proj, file_name))
    {
      fprintf(stderr, "%s: ERROR parsing\n", file_name);
      goto exit;
    }

      /* add file_name to cspl_includes to block further use of it */

    id = cspl_include_new();
    if (!id) goto exit;

    id->type = cspl_include_type_project;
    id->path = strdup(file_name);
    id->parsed = true;

    if (!proj->includes) proj->includes = cspl_includes_new();
    cspl_includes_add(proj->includes, id);
  }

    /*
     *  gather all include files (recursively)
     */

  gather_includes(proj);

    /*
     * categorize references
     */

  assign_sources(proj);

    /*
     * replace all anonymous aggregates with members from that aggregate
     */

  expand_anonymous_members(proj);
  if (fatal_error) goto exit;

    /*
     * add required project sourced includes to each aggregate
     */

  synthesize_includes(proj);

  errors = false;

exit:
  return errors;
}

bool cspl_parse_file(cspl_project *proj, char *file_name)
{
  bool errors = true;
  size_t len;
  size_t n_read;
  char *buf = NULL;
  FILE *f = NULL;
  struct stat st;

  if (!proj || !file_name) goto exit;

  memset(&st, 0, sizeof(struct stat));

  if (stat(file_name, &st))
  {
    fprintf(stderr, "%s: ERROR can not stat\n", file_name);
    goto exit;
  }

  len = st.st_size;

  buf = malloc(len + 1);
  if (!buf) goto exit;

  memset(buf, 0, len + 1);

  f = fopen(file_name, "r");
  if (!f)
  {
    free(buf);
    goto exit;
  }

  n_read = fread(buf, 1, len, f);
  if (n_read != len)
  {
    fclose(f);
    free(buf);
    goto exit;
  }

  fclose(f);

  if (cspl_parse_buffer(proj, file_name, buf))
  {
    fprintf(stderr, "%s: ERROR parsing\n", file_name);
    goto exit;
  }

  errors = false;

exit:
  if (buf) free(buf);

  return errors;
}

bool cspl_parse_buffer(cspl_project *proj, char *file_name, char *s)
{
  char *t = s;
  cspl_include *id = NULL;
  cspl_enum *ed = NULL;
  cspl_union *un = NULL;
  cspl_struct *st = NULL;
  cspl_declaration *decl = NULL;
  char *was;
  bool errors = true;

  if (!proj || !file_name || !s) goto exit;

  while (*t)
  {
    id = NULL;
    ed = NULL;
    un = NULL;
    st = NULL;

    was = t;

    parse_illumination(&t);

    if (!(id = parse_include(&t)))
    {
      if (fatal_error) goto exit;
      if (!(ed = parse_enum(&t)))
      {
        if (fatal_error) goto exit;
        if (!(un = parse_union(&t)))
        {
          if (fatal_error) goto exit;
          st = parse_struct(&t);
          if (!st || fatal_error) goto exit;
        }
      }
    }

    if (id)
    {
      if (!proj->includes) proj->includes = cspl_includes_new();
      if (!cspl_include_exists(proj->includes, id->path))
        cspl_includes_add(proj->includes, id);
      else
      {
        fprintf(stderr,
                "%s: WARNING - %s already included\n",
                file_name,
                id->path);
        cspl_include_free(id);
      }
    }
    else if (ed || un || st)
    {
      if (!proj->declarations)
        proj->declarations = cspl_declarations_new();
      if (!proj->declarations) goto exit;

      if (!cspl_declaration_exists(proj->declarations,
                              ed ? ed->name : un ? un->name : st->name))
      {
        decl = cspl_declaration_new();
        if (!decl) goto exit;

        if (ed) decl->type = cspl_declaration_type_enum;
        else if (un) decl->type = cspl_declaration_type_union;
        else if (st) decl->type = cspl_declaration_type_struct;

        switch (decl->type)
        {
          case cspl_declaration_type_enum: decl->en = ed; break;
          case cspl_declaration_type_union: decl->un = un; break;
          case cspl_declaration_type_struct: decl->st = st; break;
        }

        cspl_declarations_add(proj->declarations, decl);
      }
      else
      {
        fprintf(stderr,
                "%s: ERROR - %s already declared\n",
                file_name,
                ed ? ed->name : un ? un->name : st->name);

        if (ed) cspl_enum_free(ed);
        else if (un) cspl_union_free(un);
        else if (st) cspl_struct_free(st);
      }
    }

    if (!*t) break;

    if (t == was) ++t;
  }

  errors = false;

exit:
  return errors;
}

bool parse_illumination(char **s)
{
  bool found_it = false;
  char *t = *s;

  if (!s || !t) goto exit;

  while (*t)
  {
    parse_block_comment(&t);
    parse_comment(&t);
    if (!isspace(*t)) break;
    ++t;
  }

  if (*s != t) found_it = true;

  *s = t;

exit:
  return found_it;
}

void parse_comment(char **s)
{
  char *t;
  char *start;
  char *line = NULL;
  cspl_comment *comment = NULL;

  if (!s) goto exit;
  if (!*s) goto exit;
  t = *s;
  if (!*t) goto exit;


  if (!strncmp(t, "//", 2))
  {
    t += 2;
    start = t;

    while (*t && (*t != '\n')) ++t;

    while (*start && isspace(*start)) ++start;

    if (*t == '\n') --t;
    while ((t >= *s) && isspace(*t)) --t;
    ++t;

    line = strndup(start, t - start);
    if (!line) goto exit;

    comment = cspl_comment_new();
    if (!comment) goto exit;

    cspl_comment_add_line(comment, line);

    cspl_comment_suspense_suspend(comment);
  }

  *s = t;

exit:
  if (line) free(line);

  return;
}

void parse_block_comment(char **s)
{
  char *t;
  char *start;
  char *end;
  char *end_of_lines;
  char *line = NULL;
  char *lines = NULL;
  bool first_line = true;
  cspl_comment *comment = NULL;

  if (!s) return;

  t = *s;
  if (!t || !*t) return;

  if (!strncmp(t, "/*", 2))
  {
    t += 2;
    start = t;

    while (*t && strncmp(t, "*/", 2)) ++t;
    if (!*t) goto exit;

    end = t;
    t += 2;

    while (*start && isblank(*start)) ++start;

    --end;
    while ((end >= *s) && isblank(*end)) --end;
    ++end;

    lines = strndup(start, end - start);
    if (!lines) goto exit;

    end_of_lines = start + strlen(lines);

    comment = cspl_comment_new();
    if (!comment) goto exit;

    while (start < end_of_lines)
    {
      while ((start < end_of_lines) && (isblank(*start) || (*start == '*')))
        ++start;
      end = start;

      while ((end < end_of_lines) && (*end != '\n')) ++end;

      --end;
      while ((end >= start) && isblank(*end)) --end;
      ++end;

      line = strndup(start, (int)(end - start));
      if (!line) break;

      if (!first_line || strlen(line))
        cspl_comment_add_line(comment, line);

      free(line);

      start = end + 1;

      first_line = false;
    }

    cspl_comment_suspense_suspend(comment);
  }

  *s = t;

exit:
  if (lines) free(lines);

  return;
}

cspl_include *parse_include(char **s)
{
  cspl_include *id = NULL;
  char terminator = '\0';
  char *path = NULL;
  char addend[2];
  char *t;
  char *ext;

  if (!s) goto exit;
  if (!*s) goto exit;
  t = *s;
  if (!*t) goto exit;

  memset(addend, 0, 2);

  parse_illumination(&t);
  if (!*t) goto exit;

  if (*t != '#') goto exit;

  ++t;

  parse_illumination(&t);

  if (strncmp(t, "include", 7)) goto exit;
  t += 7;

  parse_illumination(&t);

  if (*t == '"') terminator = '"';
  else if (*t == '<') terminator = '>';
  else goto exit;

  ++t;
  
  while (*t && (*t != terminator))
  {
    addend[0] = *t;
    path = cspl_strapp(path, addend);
    ++t;
  }
 
  if (*t != terminator)
  {
    if (path) free(path);
    path = NULL;
    goto exit;
  }
  
  ++t;

  id = cspl_include_new();
  if (!id) goto exit;

  id->path = path;
  id->type = (terminator == '"') ? cspl_include_type_local : cspl_include_type_system;

  if (id->type == cspl_include_type_local)
  {
    ext = strrchr(path, '.');
    if (ext)
    {
      ++ext;
      if (!strcmp(ext, "decl")) id->type = cspl_include_type_project;
    }
  }

  parse_illumination(&t);

  *s = t;

exit:
  return id;
}

cspl_enum *parse_enum(char **s)
{
  cspl_enum *ed = NULL;
  char *t = NULL;
  char *name = NULL;
  cspl_comment *comment = NULL;

  if (!s) goto exit;
  if (!*s) goto exit;
  t = *s;
  if (!*t) goto exit;

  parse_illumination(&t);

  comment = cspl_comment_suspense_pending();
  if (comment) comment = cspl_comment_dup(comment);

  if (!strncmp(t, "enum", 4))
  {
    cspl_comment_suspense_clear();

    t += 4;

    if (!parse_illumination(&t)) goto exit;

    name = parse_identifier(&t);
    if (!name) goto exit;

    parse_illumination(&t);

    if (!parse_open_block(&t)) goto exit;

    ed = cspl_enum_new();
    if (!ed) goto exit;
    ed->name = name;

    parse_illumination(&t);
    if (!*t) goto exit;

    ed->enumerations = parse_cspl_enumerations(&t);
  }

  parse_illumination(&t);

  if (!parse_close_block(&t))
  {
    cspl_enum_free(ed);
    ed = NULL;
    goto exit;
  }

  cspl_comment_suspense_clear();

  ed->comment = comment;
  comment = NULL;

  parse_illumination(&t);

  *s = t;

  if (ed) fix_cspl_enumeration_values(ed->enumerations);

exit:
  if (comment) cspl_comment_free(comment);

  return ed;
}

cspl_enumerations *parse_cspl_enumerations(char **s)
{
  cspl_enumerations *es = NULL;
  cspl_enumeration *e;
  char *t;

  t = *s;

  parse_illumination(&t);

  while ((e = parse_cspl_enumeration(&t)))
  {
    if (!es) es = cspl_enumerations_new();
    if (!es) goto exit;
    cspl_enumerations_add(es, e);
  }

  parse_illumination(&t);

  *s = t;

exit:
  return es;
}

cspl_enumeration *parse_cspl_enumeration(char **s)
{
  cspl_enumeration *e = NULL;
  cspl_comment *comment = NULL;
  char *name;
  char *value;
  char *t;

  t = *s;

  parse_illumination(&t);

  if (!strncmp(t, "}", 1)) goto exit;

  name = parse_identifier(&t);
  if (!name) goto exit;

  e = cspl_enumeration_new();
  if (!e)
  {
    free(name);
    goto exit;
  }

  e->name = name;

  parse_illumination(&t);

  if (*t == '=')
  {
    ++t;

    parse_illumination(&t);

    value = parse_integer(&t);
    if (value)
    {
      e->value = atoi(value);
      free(value);
    }

    parse_illumination(&t);
  }

  if ((*t != ',') && (*t != '}'))
  {
    cspl_enumeration_free(e);
    e = NULL;
    goto exit;
  }

  if (*t == ',') ++t;

  parse_illumination(&t);

  if ((comment = cspl_comment_suspense_pending()))
  {
    comment = cspl_comment_dup(comment);
    e->comment = comment;
    cspl_comment_suspense_clear();
  }

  *s = t;

exit:
  return e;
}

cspl_union *parse_union(char **s)
{
  cspl_union *un = NULL;
  char *t = NULL;
  char *name = NULL;
  cspl_comment *comment = NULL;

  if (!s) goto exit;
  if (!*s) goto exit;
  t = *s;
  if (!*t) goto exit;

  parse_illumination(&t);

  comment = cspl_comment_suspense_pending();
  if (comment) comment = cspl_comment_dup(comment);

  if (!strncmp(t, "union", 5))
  {
    cspl_comment_suspense_clear();

    t += 5;

    if (!parse_illumination(&t)) goto exit;

    name = parse_identifier(&t);
    if (!name) goto exit;

    parse_illumination(&t);

    if (!parse_open_block(&t)) goto exit;

    un = cspl_union_new();
    if (!un) goto exit;
    un->name = name;

    parse_illumination(&t);
    if (!*t) goto exit;

    un->members = parse_cspl_members(&t);
  }

  parse_illumination(&t);

  if (!parse_close_block(&t))
  {
    cspl_union_free(un);
    un = NULL;
    goto exit;
  }

  cspl_comment_suspense_clear();

  un->comment = comment;
  comment = NULL;

  parse_illumination(&t);

  *s = t;

exit:
  return un;
}

cspl_struct *parse_struct(char **s)
{
  cspl_struct *st = NULL;
  char *t = NULL;
  char *name = NULL;
  cspl_comment *comment = NULL;

  if (!s) goto exit;
  if (!*s) goto exit;
  t = *s;
  if (!*t) goto exit;

  parse_illumination(&t);

  comment = cspl_comment_suspense_pending();
  if (comment) comment = cspl_comment_dup(comment);

  if (!strncmp(t, "struct", 6))
  {
    cspl_comment_suspense_clear();

    t += 6;

    if (!parse_illumination(&t)) goto exit;

    name = parse_identifier(&t);
    if (!name) goto exit;

    parse_illumination(&t);

    if (!parse_open_block(&t)) goto exit;

    st = cspl_struct_new();
    if (!st) goto exit;
    st->name = name;

    parse_illumination(&t);
    if (!*t) goto exit;

    st->members = parse_cspl_members(&t);
    if (!st->members)
    {
      fatal_error = true;
      goto exit;
    }
  }

  parse_illumination(&t);

  if (!parse_close_block(&t))
  {
    fatal_error = true;
    goto exit;
  }

  cspl_comment_suspense_clear();

  st->comment = comment;
  comment = NULL;

  parse_illumination(&t);

  *s = t;

exit:
  if (fatal_error)
  {
    cspl_struct_free(st);
    st = NULL;
  }

  return st;
}

cspl_members *parse_cspl_members(char **s)
{
  cspl_members *ms = NULL;
  cspl_member *m;
  char *t;

  t = *s;

  parse_illumination(&t);

  while ((m = parse_cspl_member(&t)))
  {
    if (!ms) ms = cspl_members_new();
    if (!ms) goto exit;
    cspl_members_add(ms, m);
  }

  parse_illumination(&t);

  *s = t;

exit:
  return ms;
}

cspl_member *parse_cspl_member(char **s)
{
  cspl_member *m = NULL;
  cspl_comment *comment = NULL;
  char *type_name;
  char *name = NULL;
  int n_pointers = 0;
  char *t;
  cspl_arrays *as = NULL;
  cspl_source_type source = cspl_source_type_primitive;

  t = *s;

  parse_illumination(&t);

  if (*t == '}') goto exit;

  type_name = parse_type_name(&t, &source);
  if (!type_name) goto exit;

  while (*t && isblank(*t)) ++t;

  if (*t != ';')
  {
    parse_illumination(&t);

    n_pointers = parse_pointers(&t);

    parse_illumination(&t);

    name = parse_identifier(&t);
    if (!name) goto exit;

    as = parse_cspl_arrays(&t);
  }

  parse_illumination(&t);

  if (*t != ';') goto exit;

  ++t;

  m = cspl_member_new();
  if (!m)
  {
    free(type_name);
    free(name);
    goto exit;
  }

  m->type_name = type_name;
  m->name = name;
  m->source = source;
  m->n_pointers = n_pointers;
  m->arrays = as;
  if (!strcmp(type_name, "bool")) m->has_stdbool = true;
  else if (is_stdint_type(type_name)) m->has_stdint = true;

  parse_illumination(&t);

  if ((comment = cspl_comment_suspense_pending()))
  {
    comment = cspl_comment_dup(comment);
    m->comment = comment;
    cspl_comment_suspense_clear();
  }

  *s = t;

exit:
  return m;
}

char *parse_identifier(char **s)
{
  char *id = NULL;
  char newch[2];
  char *t;

  if (!s) goto exit;
  if (!*s) goto exit;
  t = *s;
  if (!*t) goto exit;

  memset(newch, 0, 2);

  if ((*t != '_') && !isalpha(*t)) goto exit;

  newch[0] = *t;
  id = cspl_strapp(id, newch);
  if (!id) goto exit;

  ++t;

  while (*t)
  {
    if ((*t != '_') && !isalnum(*t)) break;

    newch[0] = *t;
    id = cspl_strapp(id, newch);
    if (!id) goto exit;

    ++t;
  }

  *s = t;

exit:
  return id;
}

char *parse_integer(char **s)
{
  char *integer = NULL;
  char newch[2];
  char *t;

  if (!s) goto exit;
  if (!*s) goto exit;
  t = *s;
  if (!*t) goto exit;

  memset(newch, 0, 2);

  while (*t)
  {
    if (!isdigit(*t)) break;

    newch[0] = *t;
    integer = cspl_strapp(integer, newch);
    if (!integer) goto exit;

    ++t;
  }

  if (!integer) goto exit;

  *s = t;

exit:
  return integer;
}

char *parse_type_name(char **s, cspl_source_type *type)
{
  char **type_words = NULL;
  char *type_name = NULL;
  char *t;

  if (!s) goto exit;
  if (!*s) goto exit;
  t = *s;
  if (!*t) goto exit;

  *type = cspl_source_type_primitive;

  parse_illumination(&t);

  type_words = parse_type_words(&t);

  if (type_words && type_words[0])
  {
    type_name = type_words_to_type_name(type_words);
    if (!type_name) goto exit;
  }
  else
  {
    *type = cspl_source_type_TBD;
    type_name = parse_identifier(&t);
    if (!type_name) goto exit;
  }

  *s = t;

exit:
  if (type_words) free_type_words(type_words);

  return type_name;
}

char **parse_type_words(char **s)
{
  char **type_words = NULL;
  char **tmp;
  char *word;
  char *t;
  int count = 0;

  if (!s) goto exit;
  if (!*s) goto exit;
  t = *s;
  if (!*t) goto exit;

  type_words = realloc(type_words, sizeof(char *));
  if (!type_words) goto exit;

  type_words[0] = NULL;

  parse_illumination(&t);

  while ((word = parse_type_word(&t)))
  {
    tmp = realloc(type_words, sizeof(char *) * (count + 2));
    if (!tmp)
    {
      free_type_words(type_words);
      type_words = NULL;
      goto exit;
    }
    type_words = tmp;

    type_words[count] = word;
    type_words[count + 1] = NULL;

    ++count;

    parse_illumination(&t);
  }

  if (!type_words[0])
  {
    free_type_words(type_words);
    type_words = NULL;
    goto exit;
  }

  *s = t;

exit:
  return type_words;
}

void free_type_words(char **tws)
{
  char *tw;
  int i;

  if (!tws) return;

  for (i = 0, tw = tws[i]; tw; i++, tw = tws[i]) free(tw);

  free(tws);
}

char *type_words_to_type_name(char **tws)
{
  char *type_name = NULL;
  uint32_t signature;

  if (!valid_type_words(tws)) goto exit;

  signature = type_words_signature(tws);
  if (!signature) goto exit;

  switch (signature)
  {
    case 0x00000001: type_name = "char"; break;
    case 0x00000002: type_name = "short"; break;
    case 0x00000003: type_name = "int"; break;
    case 0x00000004: type_name = "long"; break;
    case 0x00000005: type_name = "float"; break;
    case 0x00000006: type_name = "double"; break;
    case 0x00000009: type_name = "bool"; break;
    case 0x0000000a: type_name = "int8_t"; break;
    case 0x0000000b: type_name = "int16_t"; break;
    case 0x0000000c: type_name = "int32_t"; break;
    case 0x0000000d: type_name = "int64_t"; break;
    case 0x0000000e: type_name = "int_least8_t"; break;
    case 0x0000000f: type_name = "int_least16_t"; break;
    case 0x00000010: type_name = "int_least32_t"; break;
    case 0x00000011: type_name = "int_least64_t"; break;
    case 0x00000012: type_name = "int_fast8_t"; break;
    case 0x00000013: type_name = "int_fast16_t"; break;
    case 0x00000014: type_name = "int_fast32_t"; break;
    case 0x00000015: type_name = "int_fast64_t"; break;
    case 0x00000016: type_name = "intmax_t"; break;
    case 0x00000017: type_name = "uint8_t"; break;
    case 0x00000018: type_name = "uint16_t"; break;
    case 0x00000019: type_name = "uint32_t"; break;
    case 0x0000001a: type_name = "uint64_t"; break;
    case 0x0000001b: type_name = "uint_least8_t"; break;
    case 0x0000001c: type_name = "uint_least16_t"; break;
    case 0x0000001d: type_name = "uint_least32_t"; break;
    case 0x0000001e: type_name = "uint_least64_t"; break;
    case 0x0000001f: type_name = "uint_fast8_t"; break;
    case 0x00000020: type_name = "uint_fast16_t"; break;
    case 0x00000021: type_name = "uint_fast32_t"; break;
    case 0x00000022: type_name = "uint_fast64_t"; break;
    case 0x00000023: type_name = "uintmax_t"; break;
    case 0x00000701: type_name = "signed char"; break;
    case 0x00000801: type_name = "unsigned char"; break;
    case 0x00000802: type_name = "unsigned short"; break;
    case 0x00000803: type_name = "unsigned int"; break;
    case 0x00000804: type_name = "unsigned long"; break;
    case 0x00000404: type_name = "long long"; break;
    case 0x00000406: type_name = "long double"; break;
    case 0x00080404: type_name = "unsigned long long"; break;

    default: break;
  }

  if (type_name) type_name = strdup(type_name);

exit:
  return type_name;
}

bool valid_type_words(char **tws)
{
  bool valid = false;
  uint32_t signature;

  signature = type_words_signature(tws);
  if (!signature) goto exit;

  switch (signature)
  {
    case 0x00000001:
    case 0x00000002:
    case 0x00000003:
    case 0x00000004:
    case 0x00000005:
    case 0x00000006:
    case 0x00000009:
    case 0x0000000a:
    case 0x0000000b:
    case 0x0000000c:
    case 0x0000000d:
    case 0x0000000e:
    case 0x0000000f:
    case 0x00000010:
    case 0x00000011:
    case 0x00000012:
    case 0x00000013:
    case 0x00000014:
    case 0x00000015:
    case 0x00000016:
    case 0x00000017:
    case 0x00000018:
    case 0x00000019:
    case 0x0000001a:
    case 0x0000001b:
    case 0x0000001c:
    case 0x0000001d:
    case 0x0000001e:
    case 0x0000001f:
    case 0x00000020:
    case 0x00000021:
    case 0x00000022:
    case 0x00000023:
    case 0x00000701:
    case 0x00000801:
    case 0x00000802:
    case 0x00000803:
    case 0x00000804:
    case 0x00000404:
    case 0x00000406:
    case 0x00080404:
      valid = true;
      break;

    default: break;
  }

exit:
  return valid;
}

unsigned int type_word_to_code(char *tw)
{
  if (!tw) return 0;

  if (!strcmp(tw, "char")) return 1;
  if (!strcmp(tw, "short")) return 2;
  if (!strcmp(tw, "int")) return 3;
  if (!strcmp(tw, "long")) return 4;
  if (!strcmp(tw, "float")) return 5;
  if (!strcmp(tw, "double")) return 6;
  if (!strcmp(tw, "signed")) return 7;
  if (!strcmp(tw, "unsigned")) return 8;
  if (!strcmp(tw, "bool")) return 9;
  if (!strcmp(tw, "int8_t")) return 10;
  if (!strcmp(tw, "int16_t")) return 11;
  if (!strcmp(tw, "int32_t")) return 12;
  if (!strcmp(tw, "int64_t")) return 13;
  if (!strcmp(tw, "int_least8_t")) return 14;
  if (!strcmp(tw, "int_least16_t")) return 15;
  if (!strcmp(tw, "int_least32_t")) return 16;
  if (!strcmp(tw, "int_least64_t")) return 17;
  if (!strcmp(tw, "int_fast8_t")) return 18;
  if (!strcmp(tw, "int_fast16_t")) return 19;
  if (!strcmp(tw, "int_fast32_t")) return 20;
  if (!strcmp(tw, "int_fast64_t")) return 21;
  if (!strcmp(tw, "intmax_t")) return 22;
  if (!strcmp(tw, "uint8_t")) return 23;
  if (!strcmp(tw, "uint16_t")) return 24;
  if (!strcmp(tw, "uint32_t")) return 25;
  if (!strcmp(tw, "uint64_t")) return 26;
  if (!strcmp(tw, "uint_least8_t")) return 27;
  if (!strcmp(tw, "uint_least16_t")) return 28;
  if (!strcmp(tw, "uint_least32_t")) return 29;
  if (!strcmp(tw, "uint_least64_t")) return 30;
  if (!strcmp(tw, "uint_fast8_t")) return 31;
  if (!strcmp(tw, "uint_fast16_t")) return 32;
  if (!strcmp(tw, "uint_fast32_t")) return 33;
  if (!strcmp(tw, "uint_fast64_t")) return 34;
  if (!strcmp(tw, "uintmax_t")) return 35;

  return 0;
}

uint32_t type_words_signature(char **tws)
{
  unsigned char v0, v1, v2, v3;
  uint32_t signature = 0;
  char *tw;
  int i;

  if (!tws) goto exit;

  v0 = v1 = v2 = v3 = 0;

  for (i = 0, tw = tws[i]; tw; i++, tw = tws[i])
  {
    switch (i)
    {
      case 0: v0 = type_word_to_code(tw); break;
      case 1: v1 = type_word_to_code(tw); break;
      case 2: v2 = type_word_to_code(tw); break;
      case 3: v3 = type_word_to_code(tw); break;
    }
  }

  signature = (v3 << 24) | (v2 << 16) | (v1 << 8) | v0;

  switch (signature)
  {
      /* char */
    case 0x00000001: break;
      /* short */
    case 0x00000002: break;
      /* int */
    case 0x00000003: break;
      /* long */
    case 0x00000004: break;
      /* float */
    case 0x00000005: break;
      /* double */
    case 0x00000006: break;
      /* signed, same as int */
    case 0x00000007: signature = 0x00000003; break;
      /* unsigned, same as unsigned int */
    case 0x00000008: signature = 0x00000803; break;
      /* signed char */
    case 0x00000701: break;
      /* char signed */
    case 0x00000107: signature = 0x00000701; break;
      /* unsigned char */
    case 0x00000801: break;
      /* char unsigned */
    case 0x00000108: signature = 0x00000801; break;
      /* short int */
    case 0x00000203: signature = 0x00000002; break;
      /* int short */
    case 0x00000302: signature = 0x00000002; break;
      /* signed short */
    case 0x00000702: signature = 0x00000002; break;
      /* short signed */
    case 0x00000207: signature = 0x00000002; break;
      /* unsigned short */
    case 0x00000802: break;
      /* short unsigned */
    case 0x00000208: signature = 0x00000802; break;
      /* signed int */
    case 0x00000703: signature = 0x00000003; break;
      /* int signed */
    case 0x00000307: signature = 0x00000003; break;
      /* unsigned int */
    case 0x00000803: break;
      /* int unsigned */
    case 0x00000308: signature = 0x00000803; break;
      /* long int */
    case 0x00000403: signature = 0x00000004; break;
      /* int long */
    case 0x00000304: signature = 0x00000004; break;
      /* signed long */
    case 0x00000704: signature = 0x00000004; break;
      /* long signed */
    case 0x00000407: signature = 0x00000004; break;
      /* unsigned long */
    case 0x00000804: break;
      /* long unsigned */
    case 0x00000408: signature = 0x00000804; break;
      /* long long */
    case 0x00000404: break;
      /* long double */
    case 0x00000406: break;
      /* double long */
    case 0x00000604: signature = 0x00000406; break;
      /* signed short int */
    case 0x00070203: signature = 0x00000002; break;
      /* signed int short */
    case 0x00070302: signature = 0x00000002; break;
      /* short signed int */
    case 0x00020703: signature = 0x00000002; break;
      /* short int signed */
    case 0x00020307: signature = 0x00000002; break;
      /* int signed short */
    case 0x00030702: signature = 0x00000002; break;
      /* int short signed */
    case 0x00030207: signature = 0x00000002; break;
      /* unsigned short int */
    case 0x00080203: signature = 0x00000802; break;
      /* unsigned int short */
    case 0x00080302: signature = 0x00000802; break;
      /* short unsigned int */
    case 0x00020803: signature = 0x00000802; break;
      /* short int unsigned */
    case 0x00020308: signature = 0x00000802; break;
      /* int unsigned short */
    case 0x00030802: signature = 0x00000802; break;
      /* int short unsigned */
    case 0x00030208: signature = 0x00000802; break;
      /* signed long int */
    case 0x00070403: signature = 0x00000004; break;
      /* signed int long */
    case 0x00070304: signature = 0x00000004; break;
      /* long signed int */
    case 0x00040703: signature = 0x00000004; break;
      /* long int signed */
    case 0x00040307: signature = 0x00000004; break;
      /* int signed long */
    case 0x00030704: signature = 0x00000004; break;
      /* int long signed */
    case 0x00030407: signature = 0x00000004; break;
      /* unsigned long int */
    case 0x00080403: signature = 0x00000804; break;
      /* unsigned int long */
    case 0x00080304: signature = 0x00000804; break;
      /* long unsigned int */
    case 0x00040803: signature = 0x00000804; break;
      /* long int unsigned */
    case 0x00040308: signature = 0x00000804; break;
      /* int unsigned long */
    case 0x00030804: signature = 0x00000804; break;
      /* int long unsigned */
    case 0x00030408: signature = 0x00000804; break;
      /* signed long long */
    case 0x00070404: signature = 0x00000404; break;
      /* long signed long */
    case 0x00040704: signature = 0x00000404; break;
      /* long long signed */
    case 0x00040407: signature = 0x00000404; break;
      /* unsigned long long */
    case 0x00080404: break;
      /* long unsigned long */
    case 0x00040804: signature = 0x00080404; break;
      /* long long unsigned */
    case 0x00040408: signature = 0x00080404; break;
      /* long long int */
    case 0x00040403: signature = 0x00000404; break;
      /* long int long */
    case 0x00040304: signature = 0x00000404; break;
      /* int long long */
    case 0x00030404: signature = 0x00000404; break;
      /* signed long long int */
    case 0x07040403: signature = 0x00000404; break;
      /* long signed long int */
    case 0x04070403: signature = 0x00000404; break;
      /* long long signed int */
    case 0x04040703: signature = 0x00000404; break;
      /* long long int signed */
    case 0x04040307: signature = 0x00000404; break;
      /* signed long int long */
    case 0x07040304: signature = 0x00000404; break;
      /* long signed int long */
    case 0x04070304: signature = 0x00000404; break;
      /* long int signed long */
    case 0x04030704: signature = 0x00000404; break;
      /* long int long signed */
    case 0x04030407: signature = 0x00000404; break;
      /* signed int long long */
    case 0x07030404: signature = 0x00000404; break;
      /* int signed long long */
    case 0x03070404: signature = 0x00000404; break;
      /* int long signed long */
    case 0x03040704: signature = 0x00000404; break;
      /* int long long signed */
    case 0x03040407: signature = 0x00000404; break;
      /* unsigned long long int */
    case 0x08040403: signature = 0x00080404; break;
      /* long unsigned long int */
    case 0x04080403: signature = 0x00080404; break;
      /* long long unsigned int */
    case 0x04040803: signature = 0x00080404; break;
      /* long long int unsigned */
    case 0x04040308: signature = 0x00080404; break;
      /* unsigned long int long */
    case 0x08040304: signature = 0x00080404; break;
      /* long unsigned int long */
    case 0x04080304: signature = 0x00080404; break;
      /* long int unsigned long */
    case 0x04030804: signature = 0x00080404; break;
      /* long int long unsigned */
    case 0x04030408: signature = 0x00080404; break;
      /* unsigned int long long */
    case 0x08030404: signature = 0x00080404; break;
      /* int unsigned long long */
    case 0x03080404: signature = 0x00080404; break;
      /* int long unsigned long */
    case 0x03040804: signature = 0x00080404; break;
      /* int long long unsigned */
    case 0x03040408: signature = 0x00080404; break;
  }

exit:
  return signature;
}

char *parse_type_word(char **s)
{
  char *type_word = NULL;
  char *t;

  if (!s) goto exit;
  if (!*s) goto exit;
  t = *s;
  if (!*t) goto exit;

  *s = t;

  if (!strncmp(t, "char", 4))
  {
    t += 4;
    type_word = "char";
  }
  else if (!strncmp(t, "short", 5))
  {
    t += 5;
    type_word = "short";
  }
  else if (!strncmp(t, "int", 3))
  {
    t += 3;
    type_word = "int";
  }
  else if (!strncmp(t, "long", 4))
  {
    t += 4;
    type_word = "long";
  }
  else if (!strncmp(t, "float", 5))
  {
    t += 5;
    type_word = "float";
  }
  else if (!strncmp(t, "double", 6))
  {
    t += 6;
    type_word = "double";
  }
  else if (!strncmp(t, "unsigned", 8))
  {
    t += 8;
    type_word = "unsigned";
  }
  else if (!strncmp(t, "signed", 6))
  {
    t += 6;
    type_word = "signed";
  }
  else if (!strncmp(t, "bool", 4))
  {
    t += 4;
    type_word = "bool";
  }
  else if (!strncmp(t, "int8_t", 6))
  {
    t += 6;
    type_word = "int8_t";
  }
  else if (!strncmp(t, "int16_t", 7))
  {
    t += 7;
    type_word = "int16_t";
  }
  else if (!strncmp(t, "int32_t", 7))
  {
    t += 7;
    type_word = "int32_t";
  }
  else if (!strncmp(t, "int64_t", 7))
  {
    t += 7;
    type_word = "int64_t";
  }
  else if (!strncmp(t, "int_least8_t", 12))
  {
    t += 12;
    type_word = "int_least8_t";
  }
  else if (!strncmp(t, "int_least16_t", 13))
  {
    t += 13;
    type_word = "int_least16_t";
  }
  else if (!strncmp(t, "int_least32_t", 13))
  {
    t += 13;
    type_word = "int_least32_t";
  }
  else if (!strncmp(t, "int_least64_t", 13))
  {
    t += 13;
    type_word = "int_least64_t";
  }
  else if (!strncmp(t, "int_fast8_t", 11))
  {
    t += 11;
    type_word = "int_fast8_t";
  }
  else if (!strncmp(t, "int_fast16_t", 12))
  {
    t += 12;
    type_word = "int_fast16_t";
  }
  else if (!strncmp(t, "int_fast32_t", 12))
  {
    t += 12;
    type_word = "int_fast32_t";
  }
  else if (!strncmp(t, "int_fast64_t", 12))
  {
    t += 12;
    type_word = "int_fast64_t";
  }
  else if (!strncmp(t, "intmax_t", 8))
  {
    t += 8;
    type_word = "intmax_t";
  }
  else if (!strncmp(t, "uint8_t", 7))
  {
    t += 7;
    type_word = "uint8_t";
  }
  else if (!strncmp(t, "uint16_t", 8))
  {
    t += 8;
    type_word = "uint16_t";
  }
  else if (!strncmp(t, "uint32_t", 8))
  {
    t += 8;
    type_word = "uint32_t";
  }
  else if (!strncmp(t, "uint64_t", 8))
  {
    t += 8;
    type_word = "uint64_t";
  }
  else if (!strncmp(t, "uint_least8_t", 13))
  {
    t += 13;
    type_word = "uint_least8_t";
  }
  else if (!strncmp(t, "uint_least16_t", 14))
  {
    t += 14;
    type_word = "uint_least16_t";
  }
  else if (!strncmp(t, "uint_least32_t", 14))
  {
    t += 14;
    type_word = "uint_least32_t";
  }
  else if (!strncmp(t, "uint_least64_t", 14))
  {
    t += 14;
    type_word = "uint_least64_t";
  }
  else if (!strncmp(t, "uint_fast8_t", 12))
  {
    t += 12;
    type_word = "uint_fast8_t";
  }
  else if (!strncmp(t, "uint_fast16_t", 13))
  {
    t += 13;
    type_word = "uint_fast16_t";
  }
  else if (!strncmp(t, "uint_fast32_t", 13))
  {
    t += 13;
    type_word = "uint_fast32_t";
  }
  else if (!strncmp(t, "uint_fast64_t", 13))
  {
    t += 13;
    type_word = "uint_fast64_t";
  }
  else if (!strncmp(t, "uintmax_t", 9))
  {
    t += 9;
    type_word = "uintmax_t";
  }
  else goto exit;

  type_word = strdup(type_word);

  *s = t;

exit:
  return type_word;
}

unsigned int parse_pointers(char **s)
{
  unsigned int n_pointers = 0;
  char *t;

  if (!s) goto exit;
  if (!*s) goto exit;
  t = *s;
  if (!*t) goto exit;

  parse_illumination(&t);

  while (*t && (*t == '*'))
  {
    ++n_pointers;
    ++t;
  }

  *s = t;

exit:
  return n_pointers;
}

cspl_arrays *parse_cspl_arrays(char **s)
{
  cspl_arrays *as = NULL;
  cspl_array *a;
  char *t;

  t = *s;

  parse_illumination(&t);

  while ((a = parse_cspl_array(&t)))
  {
    if (!as) as = cspl_arrays_new();
    if (!as) goto exit;
    cspl_arrays_add(as, a);
  }

  *s = t;

exit:
  return as;
}

cspl_array *parse_cspl_array(char **s)
{
  cspl_array *a = NULL;
  char *value;
  char *t;

  if (!s) goto exit;
  if (!*s) goto exit;
  t = *s;
  if (!*t) goto exit;

  parse_illumination(&t);

  if (*t != '[') goto exit;

  ++t;

  parse_illumination(&t);

  value = parse_integer(&t);
  if (!value) goto exit;

  parse_illumination(&t);

  if (*t != ']') goto exit;
  ++t;

  *s = t;

  a = cspl_array_new();
  if (!a)
  {
    free(value);
    goto exit;
  }

  a->size = atoi(value);

  free(value);

  *s = t;

exit:
  return a;
}

bool parse_open_block(char **s)
{
  char *t;
  bool found_it = false;

  if (!s) goto exit;
  if (!*s) goto exit;
  t = *s;
  if (!*t) goto exit;

  parse_illumination(&t);

  if (*t != '{') goto exit;

  found_it = true;

  ++t;

  *s = t;

exit:
  return found_it;
}

bool parse_close_block(char **s)
{
  char *t;
  bool found_it = false;

  if (!s) goto exit;
  if (!*s) goto exit;
  t = *s;
  if (!*t) goto exit;

  parse_illumination(&t);

  if (*t != '}') goto exit;

  ++t;

  parse_illumination(&t);

  if (*t != ';') goto exit;

  found_it = true;

  ++t;

  *s = t;

exit:
  return found_it;
}

static void gather_includes(cspl_project *p)
{
  cspl_includes *is;
  cspl_include *id;
  int i;
  char *path;
  size_t len;
  size_t n_read;
  char *buf;
  struct stat st;
  FILE *f;

  if (!p || !p->includes) return;

  memset(&st, 0, sizeof(struct stat));

  is = p->includes;

  for (i = 0; i < is->n; i++)
  {
    id = is->include[i];
    if ((id->type == cspl_include_type_project) && !id->parsed)
    {
      path = find_path(cspl_options_get_include_directories(p->options),
                       id->path);
      if (!path) continue;

      if (stat(path, &st))
      {
        fprintf(stderr, "%s: ERROR can not stat\n", path);
        continue;
      }

      len = st.st_size;

      buf = malloc(len + 1);
      if (!buf) return;

      memset(buf, 0, len + 1);

      f = fopen(path, "r");
      if (!f)
      {
        free(buf);
        fatal_error = true;
        goto exit;
      }

      n_read = fread(buf, 1, len, f);
      if (n_read != len)
      {
        fclose(f);
        free(buf);
        fatal_error = true;
        goto exit;
      }

      fclose(f);

      if (cspl_parse_buffer(p, path, buf))
      {
        fprintf(stderr, "%s: ERROR parsing\n", path);
        fatal_error = true;
        goto exit;
      }

      id->parsed = true;

      free(buf);
      free(path);
    }
  }

exit:
  return;
}

static void assign_sources(cspl_project *p)
{
  int i;
  int j;
  cspl_declarations *ds;
  cspl_declaration *d;
  cspl_members *ms;
  cspl_member *m;

  if (!p || !p->declarations) return;

  ds = p->declarations;

  for (i = 0; i < ds->n; i++)
  {
    d = ds->declaration[i];

    switch (d->type)
    {
      case cspl_declaration_type_enum: break;

      case cspl_declaration_type_union:
      case cspl_declaration_type_struct:
        switch (d->type)
        {
          case cspl_declaration_type_union: ms = d->un->members; break;
          case cspl_declaration_type_struct: ms = d->st->members; break;
          default: break;
        }

        for (j = 0; j < ms->n; j++)
        {
          m = ms->member[j];
          if (m->source == cspl_source_type_TBD)
          {
            if (type_exists_in_project(p, m->type_name))
              m->source = cspl_source_type_project;
            else
              m->source = cspl_source_type_external;
          }
        }

        break;
    }
  }
}

static void expand_anonymous_members(cspl_project *p)
{
  cspl_declarations *ds;
  cspl_declaration *d;
  cspl_declaration *ref_d;
  cspl_members *ms;
  cspl_members *new_ms;
  cspl_members *ref_ms;
  cspl_member *m;
  cspl_member *ref_m;
  cspl_member *new_m;
  cspl_struct *st;
  int i;
  int j;
  int start_again;

  if (!p) goto exit;

  // look through each member in each union or struct
  // for each project sourced anonymous aggregate, look up type for each sourced
  // member and insert each member from that aggregate
  // remove the original reference
  // recurse until no more candidates exist, need some way to skip unknown
  // items
  ds = p->declarations;
  if (!ds) goto exit;

  for (i = 0; i < ds->n; i++)
  {
    d = ds->declaration[i];

    ms = NULL;
    while (has_anonymous_members(d))
    {
      switch (d->type)
      {
        case cspl_declaration_type_struct:
          st = d->st;
          ms = st->members;
          break;

        default: break;
      }

      if (!ms) goto outer;

      m = cspl_members_find_anonymous(ms);
      if (!m) goto outer;

      ref_d = cspl_declarations_find(ds, m->type_name);
      if (!ref_d) goto outer;

      switch (ref_d->type)
      {
        case cspl_declaration_type_struct:
          st = d->st;
          ms = st->members;
          break;

        default:
          fatal_error = true;
          goto exit;
      }

        /* build new members
         * keeping anything before the current member
         * adding all members from ref
         * and then keeping all that follows member
         * do NOT keep member itself */

      ref_ms = ref_d->un->members;
      if (!ref_ms) goto outer;

      new_ms = cspl_members_new();
      if (!new_ms) goto outer;

      for (j = 0; j < ms->n; j++)
      {
        if (ms->member[j] == m) break;
        new_m = cspl_member_dup(ms->member[j]);
        if (!new_m) break;
        cspl_members_add(new_ms, new_m);
      }
      start_again = j + 1;

      for (j = 0; j < ref_ms->n; j++)
      {
        ref_m = ref_ms->member[j];
        new_m = cspl_member_dup(ref_m);
        if (!new_m) break;
        cspl_members_add(new_ms, new_m);
      }

      for (j = start_again; j < ms->n; j++)
      {
        if (ms->member[j] == m) break;
        new_m = cspl_member_dup(ms->member[j]);
        if (!new_m) break;
        cspl_members_add(new_ms, new_m);
      }
      cspl_members_free(d->un->members);
      d->un->members = new_ms;
    }

outer:
  }

exit:
  return;
}

static void synthesize_includes(cspl_project *p)
{
  cspl_declarations *ds = NULL;
  cspl_declaration *d = NULL;
  cspl_members *ms = NULL;
  cspl_member *m = NULL;
  cspl_includes **p_is = NULL;
  cspl_include *incl = NULL;
  cspl_options *opts;
  char *agg_name = NULL;
  char *include_name = NULL;
  int i;
  int j;

  if (!p) goto exit;

  ds = p->declarations;
  if (!ds) goto exit;

  opts = p->options;
  if (!opts) goto exit;

    // look through each member in each union or struct
    // synthesize an include name for each project sourced member
    // add new include name to parent aggregate

  for (i = 0; i < ds->n; i++)
  {
    d = ds->declaration[i];
    if (!d) continue;

    switch (d->type)
    {
      case cspl_declaration_type_union:
        if (d->un)
        {
          ms = d->un->members;
          agg_name = d->un->name;
          p_is = &d->un->includes;
        }
        break;

      case cspl_declaration_type_struct:
        if (d->st)
        {
          ms = d->st->members;
          agg_name = d->st->name;
          p_is = &d->st->includes;
        }
        break;

      default: continue;
    }

    if (!ms || !p_is || !agg_name) continue;

    for (j = 0; j < ms->n; j++)
    {
      include_name = NULL;

      m = ms->member[j];
      if (!m) continue;

      if (!strcmp(m->type_name, agg_name)) continue;

      if (m->source == cspl_source_type_project)
      {
        include_name = cspl_strapp(include_name,
                                   cspl_options_get_proj_name(opts));
        include_name = cspl_strapp(include_name, "-");
        include_name = cspl_strapp(include_name, m->type_name);
        include_name = cspl_strapp(include_name, ".h");
        if (cspl_include_exists(*p_is, include_name))
        {
          free(include_name);
          include_name = NULL;
          continue;
        }

        if (!*p_is) *p_is = cspl_includes_new();
        if (!*p_is) break;
        incl = cspl_include_new();
        if (!incl) break;
        incl->type = cspl_include_type_project;
        incl->path = include_name;
        incl->parsed = true;
        cspl_includes_add(*p_is, incl);

        include_name = NULL;
      }
    }
  }

exit:
  return;
}

static bool is_stdint_type(char *type_name)
{
  bool is_stdint = false;

  if (!type_name) goto exit;

  if (!strcmp(type_name, "int8_t")) is_stdint = true;
  else if (!strcmp(type_name, "int16_t")) is_stdint = true;
  else if (!strcmp(type_name, "int32_t")) is_stdint = true;
  else if (!strcmp(type_name, "int64_t")) is_stdint = true;
  else if (!strcmp(type_name, "int_least8_t")) is_stdint = true;
  else if (!strcmp(type_name, "int_least16_t")) is_stdint = true;
  else if (!strcmp(type_name, "int_least32_t")) is_stdint = true;
  else if (!strcmp(type_name, "int_least64_t")) is_stdint = true;
  else if (!strcmp(type_name, "int_fast8_t")) is_stdint = true;
  else if (!strcmp(type_name, "int_fast16_t")) is_stdint = true;
  else if (!strcmp(type_name, "int_fast32_t")) is_stdint = true;
  else if (!strcmp(type_name, "int_fast64_t")) is_stdint = true;
  else if (!strcmp(type_name, "intmax_t")) is_stdint = true;
  else if (!strcmp(type_name, "uint8_t")) is_stdint = true;
  else if (!strcmp(type_name, "uint16_t")) is_stdint = true;
  else if (!strcmp(type_name, "uint32_t")) is_stdint = true;
  else if (!strcmp(type_name, "uint64_t")) is_stdint = true;
  else if (!strcmp(type_name, "uint_least8_t")) is_stdint = true;
  else if (!strcmp(type_name, "uint_least16_t")) is_stdint = true;
  else if (!strcmp(type_name, "uint_least32_t")) is_stdint = true;
  else if (!strcmp(type_name, "uint_least64_t")) is_stdint = true;
  else if (!strcmp(type_name, "uint_fast8_t")) is_stdint = true;
  else if (!strcmp(type_name, "uint_fast16_t")) is_stdint = true;
  else if (!strcmp(type_name, "uint_fast32_t")) is_stdint = true;
  else if (!strcmp(type_name, "uint_fast64_t")) is_stdint = true;
  else if (!strcmp(type_name, "uintmax_t")) is_stdint = true;

exit:
  return is_stdint;
}

static bool has_anonymous_members(cspl_declaration *d)
{
  bool result = false;
  cspl_union *un = NULL;
  cspl_struct *st = NULL;
  cspl_members *ms = NULL;
  cspl_member *m = NULL;
  int i;

  if (!d) goto exit;

  switch (d->type)
  {
    case cspl_declaration_type_union:
      un = d->un;
      ms = un->members;
      break;

    case cspl_declaration_type_struct:
      st = d->st;
      ms = st->members;
      break;

    case cspl_declaration_type_enum:
    default:
      break;
  }

  if (!ms) goto exit;

  for (i = 0; i < ms->n; i++)
  {
    m = ms->member[i];
    if (!m->name && (m->source == cspl_source_type_project))
    {
      result = true;
      break;
    }
  }

exit:
  return result;
}

bool type_exists_in_project(cspl_project *p, char *type_name)
{
  cspl_declarations *ds;
  cspl_declaration *d;
  char *name = NULL;
  int i;

  if (!p || !type_name) return false;

  ds = p->declarations;
  if (!ds) return false;

  for (i = 0; i < ds->n; i++)
  {
    d = ds->declaration[i];

    switch (d->type)
    {
      case cspl_declaration_type_enum: name = d->en->name; break;
      case cspl_declaration_type_union: name = d->un->name; break;
      case cspl_declaration_type_struct: name = d->st->name; break;
    }

    if (name && !strcmp(name, type_name)) return true;
  }

  return false;
}

void fix_cspl_enumeration_values(cspl_enumerations *es)
{
  cspl_enumeration *e;
  int count = 0;
  int i;

  if (!es) goto exit;

  for (i = 0; i < es->n; i++)
  {
    e = es->enumeration[i];
    if (!e) continue;
    if (e->value) count = e->value + 1;
    else e->value = count++;
  }

exit:
  return;
}

static char *filename_to_project_name(const char *filename)
{
  char *pname = NULL;
  char *t;
  int len;

  if (!filename) goto exit;

  t = (char *)filename;

  while (*t) ++t;
  while (t >= filename)
  {
    if (*t == '.') break;
    --t;
  }

  len = (int)(t - filename);
  if (!len) len = strlen(filename);
  pname = strndup(filename, len);

exit:
  return pname;
}

char *find_path(cspl_include_directories *id, char *name)
{
  char *path = NULL;
  int i;
  int name_len;
  int path_len;
  char *dir;

  if (!id || !name) goto exit;

  name_len = strlen(name);

  path_len = name_len + strlen(".") + 2;
  path = malloc(path_len);
  if (!path) goto exit;

  sprintf(path, "%s/%s", ".", name);

  if (!access(path, F_OK)) goto exit;

  free(path);
  path = NULL;

  for (i = 0; i < id->n; i++)
  {
    dir = id->dir[i];
    if (!dir) continue;

    path_len = strlen(dir) + name_len + 2;
    path = malloc(path_len);
    if (!path) goto exit;

    sprintf(path, "%s/%s", dir, name);

    if (!access(path, F_OK)) goto exit;

    free(path);
    path = NULL;
  }

exit:
  return path;
}

