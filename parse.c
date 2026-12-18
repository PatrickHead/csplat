/*
 *  Copyright 2026 Patrick Head
 *
 *  This program is free software: you can redistribute it and/or modify it
 *  under the terms of the GNU General Public License as published by the
 *  Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful, but WITHOUT
 *  ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 *  FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License
 *  for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program. If not, see <https://www.gnu.org/licenses/>.
 */

/**
 *  @file parse.c
 *
 *  @brief C syntax parsing module, targetting just what is needed to parse
 *         enums, structs, and unions
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <ctype.h>

#include "parse.h"

  /*
   *  module specific function prototypes
   */

static bool parse_illumination(char **s);
static void parse_comment(char **s);
static void parse_block_comment(char **s);
static csplat_include *parse_include(char **s);
static csplat_enum *parse_enum(char **s);
static csplat_enumerations *parse_csplat_enumerations(char **s);
static csplat_enumeration *parse_csplat_enumeration(char **s);
static csplat_union *parse_union(char **s);
static csplat_struct *parse_struct(char **s);
static csplat_members *parse_csplat_members(char **s);
static csplat_member *parse_csplat_member(char **s);
static char *parse_identifier(char **s);
static char *parse_integer(char **s);
static char *parse_type_name(char **s, csplat_source_type *type);
static char **parse_type_words(char **s);
static void free_type_words(char **tws);
static char *type_words_to_type_name(char **tws);
static bool valid_type_words(char **tws);
static unsigned int type_word_to_code(char *tw);
static uint32_t type_words_signature(char **tws);
static char *parse_type_word(char **s);
static unsigned int parse_pointers(char **s);
static csplat_arrays *parse_csplat_arrays(char **s);
static csplat_array *parse_csplat_array(char **s);
static bool parse_open_block(char **s);
static bool parse_close_block(char **s);

static void gather_includes(csplat_project *p);
static void assign_sources(csplat_project *p);
static void expand_anonymous_members(csplat_project *p);
static void synthesize_includes(csplat_project *p);

static bool is_stdint_type(char *type_name);
static bool has_anonymous_members(csplat_declaration *d);
static bool type_exists_in_project(csplat_project *p, char *type_name);
static void fix_csplat_enumeration_values(csplat_enumerations *es);
static char *filename_to_project_name(const char *filename);
static char *find_path(csplat_include_directories *id, char *name);

bool fatal_error = false;  /**<  true to stop further parsing  */

  /**
   *  @brief  parses a list of files
   *
   *  @param proj - pointer to @a cspl_project struct
   *  @param n_files - number of strings in @p files
   *  @param files - array of string pointers, each containing a file name
   *
   *  @return true on error, false on success
   */

bool csplat_parse_files(csplat_project *proj, int n_files, char **files)
{
  int i;
  csplat_include *id;
  char *file_name;
  int errors = true;

  if (!proj || (n_files <= 0) || !files) goto exit;

  for (i = 0; i < n_files; i++)
  {
    file_name = files[i];

    if (!csplat_options_get_proj_name(proj->options))
      csplat_options_set_proj_name(proj->options,
                                 filename_to_project_name(file_name));
      
    if (csplat_parse_file(proj, file_name))
    {
      fprintf(stderr, "%s: ERROR parsing\n", file_name);
      goto exit;
    }

      /* add file_name to csplat_includes to block further use of it */

    id = csplat_include_new();
    if (!id) goto exit;

    id->type = csplat_include_type_project;
    id->path = strdup(file_name);
    id->parsed = true;

    if (!proj->includes) proj->includes = csplat_includes_new();
    csplat_includes_add(proj->includes, id);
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

  /**
   *  @brief  parses a single file
   *
   *  @param proj - pointer to @a cspl_project struct
   *  @param file_name - string containing file name
   *
   *  @return true on error, false on success
   */

bool csplat_parse_file(csplat_project *proj, char *file_name)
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

  if (csplat_parse_buffer(proj, file_name, buf))
  {
    fprintf(stderr, "%s: ERROR parsing\n", file_name);
    goto exit;
  }

  errors = false;

exit:
  if (buf) free(buf);

  return errors;
}

  /**
   *  @brief  parses a string containing valid C language declarations
   *
   *  NOTE:  only parses enum, struct, and union declarations
   *
   *  @param proj - pointer to @a cspl_project struct
   *  @param file_name - string containing file name
   *  @param s - string buffer to parse
   *
   *  @return true on error, false on success
   */

bool csplat_parse_buffer(csplat_project *proj, char *file_name, char *s)
{
  char *t = s;
  csplat_include *id = NULL;
  csplat_enum *ed = NULL;
  csplat_union *un = NULL;
  csplat_struct *st = NULL;
  csplat_declaration *decl = NULL;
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
      if (!proj->includes) proj->includes = csplat_includes_new();
      if (!csplat_include_exists(proj->includes, id->path))
        csplat_includes_add(proj->includes, id);
      else
      {
        fprintf(stderr,
                "%s: WARNING - %s already included\n",
                file_name,
                id->path);
        csplat_include_free(id);
      }
    }
    else if (ed || un || st)
    {
      if (!proj->declarations)
        proj->declarations = csplat_declarations_new();
      if (!proj->declarations) goto exit;

      if (!csplat_declaration_exists(proj->declarations,
                              ed ? ed->name : un ? un->name : st->name))
      {
        decl = csplat_declaration_new();
        if (!decl) goto exit;

        if (ed) decl->type = csplat_declaration_type_enum;
        else if (un) decl->type = csplat_declaration_type_union;
        else if (st) decl->type = csplat_declaration_type_struct;

        switch (decl->type)
        {
          case csplat_declaration_type_enum: decl->en = ed; break;
          case csplat_declaration_type_union: decl->un = un; break;
          case csplat_declaration_type_struct: decl->st = st; break;
        }

        csplat_declarations_add(proj->declarations, decl);
      }
      else
      {
        fprintf(stderr,
                "%s: ERROR - %s already declared\n",
                file_name,
                ed ? ed->name : un ? un->name : st->name);

        if (ed) csplat_enum_free(ed);
        else if (un) csplat_union_free(un);
        else if (st) csplat_struct_free(st);
      }
    }

    if (!*t) break;

    if (t == was) ++t;
  }

  errors = false;

exit:
  return errors;
}

  /*
   *  module specific functions
   */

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
  csplat_comment *comment = NULL;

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

    comment = csplat_comment_new();
    if (!comment) goto exit;

    csplat_comment_add_line(comment, line);

    csplat_comment_suspense_suspend(comment);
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
  csplat_comment *comment = NULL;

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

    comment = csplat_comment_new();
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
        csplat_comment_add_line(comment, line);

      free(line);

      start = end + 1;

      first_line = false;
    }

    csplat_comment_suspense_suspend(comment);
  }

  *s = t;

exit:
  if (lines) free(lines);

  return;
}

csplat_include *parse_include(char **s)
{
  csplat_include *id = NULL;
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
    path = csplat_strapp(path, addend);
    ++t;
  }
 
  if (*t != terminator)
  {
    if (path) free(path);
    path = NULL;
    goto exit;
  }
  
  ++t;

  id = csplat_include_new();
  if (!id) goto exit;

  id->path = path;
  id->type = (terminator == '"') ? csplat_include_type_local : csplat_include_type_system;

  if (id->type == csplat_include_type_local)
  {
    ext = strrchr(path, '.');
    if (ext)
    {
      ++ext;
      if (!strcmp(ext, "decl")) id->type = csplat_include_type_project;
    }
  }

  parse_illumination(&t);

  *s = t;

exit:
  return id;
}

csplat_enum *parse_enum(char **s)
{
  csplat_enum *ed = NULL;
  char *t = NULL;
  char *name = NULL;
  csplat_comment *comment = NULL;

  if (!s) goto exit;
  if (!*s) goto exit;
  t = *s;
  if (!*t) goto exit;

  parse_illumination(&t);

  comment = csplat_comment_suspense_pending();
  if (comment) comment = csplat_comment_dup(comment);

  if (!strncmp(t, "enum", 4))
  {
    csplat_comment_suspense_clear();

    t += 4;

    if (!parse_illumination(&t)) goto exit;

    name = parse_identifier(&t);
    if (!name) goto exit;

    parse_illumination(&t);

    if (!parse_open_block(&t)) goto exit;

    ed = csplat_enum_new();
    if (!ed) goto exit;
    ed->name = name;

    parse_illumination(&t);
    if (!*t) goto exit;

    ed->enumerations = parse_csplat_enumerations(&t);
  }

  parse_illumination(&t);

  if (!parse_close_block(&t))
  {
    csplat_enum_free(ed);
    ed = NULL;
    goto exit;
  }

  csplat_comment_suspense_clear();

  ed->comment = comment;
  comment = NULL;

  parse_illumination(&t);

  *s = t;

  if (ed) fix_csplat_enumeration_values(ed->enumerations);

exit:
  if (comment) csplat_comment_free(comment);

  return ed;
}

csplat_enumerations *parse_csplat_enumerations(char **s)
{
  csplat_enumerations *es = NULL;
  csplat_enumeration *e;
  char *t;

  t = *s;

  parse_illumination(&t);

  while ((e = parse_csplat_enumeration(&t)))
  {
    if (!es) es = csplat_enumerations_new();
    if (!es) goto exit;
    csplat_enumerations_add(es, e);
  }

  parse_illumination(&t);

  *s = t;

exit:
  return es;
}

csplat_enumeration *parse_csplat_enumeration(char **s)
{
  csplat_enumeration *e = NULL;
  csplat_comment *comment = NULL;
  char *name;
  char *value;
  char *t;

  t = *s;

  parse_illumination(&t);

  if (!strncmp(t, "}", 1)) goto exit;

  name = parse_identifier(&t);
  if (!name) goto exit;

  e = csplat_enumeration_new();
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
    csplat_enumeration_free(e);
    e = NULL;
    goto exit;
  }

  if (*t == ',') ++t;

  parse_illumination(&t);

  if ((comment = csplat_comment_suspense_pending()))
  {
    comment = csplat_comment_dup(comment);
    e->comment = comment;
    csplat_comment_suspense_clear();
  }

  *s = t;

exit:
  return e;
}

csplat_union *parse_union(char **s)
{
  csplat_union *un = NULL;
  char *t = NULL;
  char *name = NULL;
  csplat_comment *comment = NULL;

  if (!s) goto exit;
  if (!*s) goto exit;
  t = *s;
  if (!*t) goto exit;

  parse_illumination(&t);

  comment = csplat_comment_suspense_pending();
  if (comment) comment = csplat_comment_dup(comment);

  if (!strncmp(t, "union", 5))
  {
    csplat_comment_suspense_clear();

    t += 5;

    if (!parse_illumination(&t)) goto exit;

    name = parse_identifier(&t);
    if (!name) goto exit;

    parse_illumination(&t);

    if (!parse_open_block(&t)) goto exit;

    un = csplat_union_new();
    if (!un) goto exit;
    un->name = name;

    parse_illumination(&t);
    if (!*t) goto exit;

    un->members = parse_csplat_members(&t);
  }

  parse_illumination(&t);

  if (!parse_close_block(&t))
  {
    csplat_union_free(un);
    un = NULL;
    goto exit;
  }

  csplat_comment_suspense_clear();

  un->comment = comment;
  comment = NULL;

  parse_illumination(&t);

  *s = t;

exit:
  return un;
}

csplat_struct *parse_struct(char **s)
{
  csplat_struct *st = NULL;
  char *t = NULL;
  char *name = NULL;
  csplat_comment *comment = NULL;

  if (!s) goto exit;
  if (!*s) goto exit;
  t = *s;
  if (!*t) goto exit;

  parse_illumination(&t);

  comment = csplat_comment_suspense_pending();
  if (comment) comment = csplat_comment_dup(comment);

  if (!strncmp(t, "struct", 6))
  {
    csplat_comment_suspense_clear();

    t += 6;

    if (!parse_illumination(&t)) goto exit;

    name = parse_identifier(&t);
    if (!name) goto exit;

    parse_illumination(&t);

    if (!parse_open_block(&t)) goto exit;

    st = csplat_struct_new();
    if (!st) goto exit;
    st->name = name;

    parse_illumination(&t);
    if (!*t) goto exit;

    st->members = parse_csplat_members(&t);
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

  csplat_comment_suspense_clear();

  st->comment = comment;
  comment = NULL;

  parse_illumination(&t);

  *s = t;

exit:
  if (fatal_error)
  {
    csplat_struct_free(st);
    st = NULL;
  }

  return st;
}

csplat_members *parse_csplat_members(char **s)
{
  csplat_members *ms = NULL;
  csplat_member *m;
  char *t;

  t = *s;

  parse_illumination(&t);

  while ((m = parse_csplat_member(&t)))
  {
    if (!ms) ms = csplat_members_new();
    if (!ms) goto exit;
    csplat_members_add(ms, m);
  }

  parse_illumination(&t);

  *s = t;

exit:
  return ms;
}

csplat_member *parse_csplat_member(char **s)
{
  csplat_member *m = NULL;
  csplat_comment *comment = NULL;
  char *type_name;
  char *name = NULL;
  int n_pointers = 0;
  char *t;
  csplat_arrays *as = NULL;
  csplat_source_type source = csplat_source_type_primitive;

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

    as = parse_csplat_arrays(&t);
  }

  parse_illumination(&t);

  if (*t != ';') goto exit;

  ++t;

  m = csplat_member_new();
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

  if ((comment = csplat_comment_suspense_pending()))
  {
    comment = csplat_comment_dup(comment);
    m->comment = comment;
    csplat_comment_suspense_clear();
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
  id = csplat_strapp(id, newch);
  if (!id) goto exit;

  ++t;

  while (*t)
  {
    if ((*t != '_') && !isalnum(*t)) break;

    newch[0] = *t;
    id = csplat_strapp(id, newch);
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
    integer = csplat_strapp(integer, newch);
    if (!integer) goto exit;

    ++t;
  }

  if (!integer) goto exit;

  *s = t;

exit:
  return integer;
}

char *parse_type_name(char **s, csplat_source_type *type)
{
  char **type_words = NULL;
  char *type_name = NULL;
  char *t;

  if (!s) goto exit;
  if (!*s) goto exit;
  t = *s;
  if (!*t) goto exit;

  *type = csplat_source_type_primitive;

  parse_illumination(&t);

  type_words = parse_type_words(&t);

  if (type_words && type_words[0])
  {
    type_name = type_words_to_type_name(type_words);
    if (!type_name) goto exit;
  }
  else
  {
    *type = csplat_source_type_TBD;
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

csplat_arrays *parse_csplat_arrays(char **s)
{
  csplat_arrays *as = NULL;
  csplat_array *a;
  char *t;

  t = *s;

  parse_illumination(&t);

  while ((a = parse_csplat_array(&t)))
  {
    if (!as) as = csplat_arrays_new();
    if (!as) goto exit;
    csplat_arrays_add(as, a);
  }

  *s = t;

exit:
  return as;
}

csplat_array *parse_csplat_array(char **s)
{
  csplat_array *a = NULL;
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

  a = csplat_array_new();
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

static void gather_includes(csplat_project *p)
{
  csplat_includes *is;
  csplat_include *id;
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
    if ((id->type == csplat_include_type_project) && !id->parsed)
    {
      path = find_path(csplat_options_get_include_directories(p->options),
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

      if (csplat_parse_buffer(p, path, buf))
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

static void assign_sources(csplat_project *p)
{
  int i;
  int j;
  csplat_declarations *ds;
  csplat_declaration *d;
  csplat_members *ms;
  csplat_member *m;

  if (!p || !p->declarations) return;

  ds = p->declarations;

  for (i = 0; i < ds->n; i++)
  {
    d = ds->declaration[i];

    switch (d->type)
    {
      case csplat_declaration_type_enum: break;

      case csplat_declaration_type_union:
      case csplat_declaration_type_struct:
        switch (d->type)
        {
          case csplat_declaration_type_union: ms = d->un->members; break;
          case csplat_declaration_type_struct: ms = d->st->members; break;
          default: break;
        }

        for (j = 0; j < ms->n; j++)
        {
          m = ms->member[j];
          if (m->source == csplat_source_type_TBD)
          {
            if (type_exists_in_project(p, m->type_name))
              m->source = csplat_source_type_project;
            else
              m->source = csplat_source_type_external;
          }
        }

        break;
    }
  }
}

static void expand_anonymous_members(csplat_project *p)
{
  csplat_declarations *ds;
  csplat_declaration *d;
  csplat_declaration *ref_d;
  csplat_members *ms;
  csplat_members *new_ms;
  csplat_members *ref_ms;
  csplat_member *m;
  csplat_member *ref_m;
  csplat_member *new_m;
  csplat_struct *st;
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
        case csplat_declaration_type_struct:
          st = d->st;
          ms = st->members;
          break;

        default: break;
      }

      if (!ms) goto outer;

      m = csplat_members_find_anonymous(ms);
      if (!m) goto outer;

      ref_d = csplat_declarations_find(ds, m->type_name);
      if (!ref_d) goto outer;

      switch (ref_d->type)
      {
        case csplat_declaration_type_struct:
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

      new_ms = csplat_members_new();
      if (!new_ms) goto outer;

      for (j = 0; j < ms->n; j++)
      {
        if (ms->member[j] == m) break;
        new_m = csplat_member_dup(ms->member[j]);
        if (!new_m) break;
        csplat_members_add(new_ms, new_m);
      }
      start_again = j + 1;

      for (j = 0; j < ref_ms->n; j++)
      {
        ref_m = ref_ms->member[j];
        new_m = csplat_member_dup(ref_m);
        if (!new_m) break;
        csplat_members_add(new_ms, new_m);
      }

      for (j = start_again; j < ms->n; j++)
      {
        if (ms->member[j] == m) break;
        new_m = csplat_member_dup(ms->member[j]);
        if (!new_m) break;
        csplat_members_add(new_ms, new_m);
      }
      csplat_members_free(d->un->members);
      d->un->members = new_ms;
    }

outer:
  }

exit:
  return;
}

static void synthesize_includes(csplat_project *p)
{
  csplat_declarations *ds = NULL;
  csplat_declaration *d = NULL;
  csplat_members *ms = NULL;
  csplat_member *m = NULL;
  csplat_includes **p_is = NULL;
  csplat_include *incl = NULL;
  csplat_options *opts;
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
      case csplat_declaration_type_union:
        if (d->un)
        {
          ms = d->un->members;
          agg_name = d->un->name;
          p_is = &d->un->includes;
        }
        break;

      case csplat_declaration_type_struct:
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

      if (m->source == csplat_source_type_project)
      {
        include_name = csplat_strapp(include_name,
                                   csplat_options_get_proj_name(opts));
        include_name = csplat_strapp(include_name, "-");
        include_name = csplat_strapp(include_name, m->type_name);
        include_name = csplat_strapp(include_name, ".h");
        if (csplat_include_exists(*p_is, include_name))
        {
          free(include_name);
          include_name = NULL;
          continue;
        }

        if (!*p_is) *p_is = csplat_includes_new();
        if (!*p_is) break;
        incl = csplat_include_new();
        if (!incl) break;
        incl->type = csplat_include_type_project;
        incl->path = include_name;
        incl->parsed = true;
        csplat_includes_add(*p_is, incl);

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

static bool has_anonymous_members(csplat_declaration *d)
{
  bool result = false;
  csplat_union *un = NULL;
  csplat_struct *st = NULL;
  csplat_members *ms = NULL;
  csplat_member *m = NULL;
  int i;

  if (!d) goto exit;

  switch (d->type)
  {
    case csplat_declaration_type_union:
      un = d->un;
      ms = un->members;
      break;

    case csplat_declaration_type_struct:
      st = d->st;
      ms = st->members;
      break;

    case csplat_declaration_type_enum:
    default:
      break;
  }

  if (!ms) goto exit;

  for (i = 0; i < ms->n; i++)
  {
    m = ms->member[i];
    if (!m->name && (m->source == csplat_source_type_project))
    {
      result = true;
      break;
    }
  }

exit:
  return result;
}

bool type_exists_in_project(csplat_project *p, char *type_name)
{
  csplat_declarations *ds;
  csplat_declaration *d;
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
      case csplat_declaration_type_enum: name = d->en->name; break;
      case csplat_declaration_type_union: name = d->un->name; break;
      case csplat_declaration_type_struct: name = d->st->name; break;
    }

    if (name && !strcmp(name, type_name)) return true;
  }

  return false;
}

void fix_csplat_enumeration_values(csplat_enumerations *es)
{
  csplat_enumeration *e;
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

char *find_path(csplat_include_directories *id, char *name)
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

