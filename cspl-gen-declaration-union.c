#include <stdio.h>

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "config.h"

#include "cspl-strapp.h"
#include "cspl-project.h"
#include "cspl-header.h"
#include "cspl-license.h"
#include "cspl-copyright.h"

#include "cspl-comment-suspense.h"
#include "cspl-gen-declaration-union.h"

#warning add internal annotation

#define N_SPACES 2

typedef enum
{
  file_type_header,
  file_type_source
} file_type;

static void indent(FILE *f, int n);

static char *header_name(cspl_project *p, cspl_union *un);
static char *type_name(cspl_project *p, cspl_union *un);
static char *member_type_name(cspl_project *p, cspl_member *m);

static void emit_header(cspl_project *p, cspl_union *un);
static void emit_source(cspl_project *p, cspl_union *un);

static void emit_header_annotation(FILE *f, cspl_project *p, cspl_union *un);
static void emit_header_system_includes(FILE *f,
                                        cspl_project *p,
                                        cspl_union *un);
static void emit_header_local_includes(FILE *f,
                                       cspl_project *p,
                                       cspl_union *un);
static void emit_header_typedef(FILE *f, cspl_project *p, cspl_union *un);
static void emit_header_union(FILE *f, cspl_project *p, cspl_union *un);
static void emit_header_members(FILE *f, cspl_project *p, cspl_union *un);
static void emit_header_member(FILE *f,
                               cspl_project *p,
                               cspl_union *un,
                               cspl_member *m);
static void emit_header_prototypes(FILE *f, cspl_project *p, cspl_union *un);
static void emit_header_new_prototype(FILE *f, cspl_project *p, cspl_union *un);
static void emit_header_free_prototype(FILE *f,
                                       cspl_project *p,
                                       cspl_union *un);
static void emit_header_getter_and_setter_prototypes(FILE *f,
                                                     cspl_project *p,
                                                     cspl_union *un);
static void emit_header_getter_prototype(FILE *f,
                                         cspl_project *p,
                                         cspl_union *un,
                                         cspl_member *m);
static void emit_header_setter_prototype(FILE *f,
                                         cspl_project *p,
                                         cspl_union *un,
                                         cspl_member *m);

static void emit_source_annotation(FILE *f, cspl_project *p, cspl_union *un);
static void emit_source_includes(FILE *f, cspl_project *p, cspl_union *un);
static void emit_source_functions(FILE *f, cspl_project *p, cspl_union *un);
static void emit_source_basic_functions(FILE *f,
                                        cspl_project *p,
                                        cspl_union *un);
static void emit_source_new_function(FILE *f, cspl_project *p, cspl_union *un);
static void emit_source_free_function(FILE *f, cspl_project *p, cspl_union *un);
static void emit_source_getters_and_setters(FILE *f,
                                            cspl_project *p,
                                            cspl_union *un);
static void emit_source_getter_function(FILE *f,
                                        cspl_project *p,
                                        cspl_union *un,
                                        cspl_member *m);
static void emit_source_setter_function(FILE *f,
                                        cspl_project *p,
                                        cspl_union *un,
                                        cspl_member *m);

static char *make_file_name(cspl_project *p, cspl_union *un, file_type ft);
static bool has_stdbool(cspl_union *un);
static bool has_stdint(cspl_union *un);

bool cspl_generate_declaration_union(cspl_project *proj, cspl_union *un)
{
  bool errors = false;

  if (!proj || !un) goto exit;

  emit_header(proj, un);
  emit_source(proj, un);

exit:
  return errors;
}

static void indent(FILE *f, int n)
{
  int i;

  if (!f) return;

  for (i = 0; i < n * N_SPACES; i++) fputc(' ', f);
}

static char *header_name(cspl_project *p, cspl_union *un)
{
  char *hn = NULL;
  cspl_options *opts;
  char *s;

  if (!p || !un) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  hn = cspl_strapp(hn, cspl_options_get_proj_name(opts));
  hn = cspl_strapp(hn, "_");
  hn = cspl_strapp(hn, un->name);
  hn = cspl_strapp(hn, "_h");

  s = hn;
  while (*s)
  {
    *s = toupper(*s);
    ++s;
  }

exit:
  return hn;
}

static char *type_name(cspl_project *p, cspl_union *un)
{
  cspl_options *opts;
  char *tn = NULL;

  if (!p || !un) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  tn = cspl_strapp(tn, cspl_options_get_proj_name(opts));
  tn = cspl_strapp(tn, "_");
  tn = cspl_strapp(tn, un->name);

exit:
  return tn;
}

static char *member_type_name(cspl_project *p, cspl_member *m)
{
  cspl_options *opts;
  char *tn = NULL;

  if (!p || !m) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  tn = cspl_strapp(tn, cspl_options_get_proj_name(opts));
  tn = cspl_strapp(tn, "_");
  tn = cspl_strapp(tn, m->type_name);

exit:
  return tn;
}

static void emit_header(cspl_project *p, cspl_union *un)
{
  char *out_name = NULL;
  char *tmp;
  cspl_options *opts;
  FILE *outf = NULL;
  char *hn = NULL;

  if (!p || !un) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  tmp = make_file_name(p, un, file_type_header);
  if (!tmp) goto exit;

  out_name = cspl_strapp(out_name, cspl_options_get_output_dir(opts));
  out_name = cspl_strapp(out_name, "/");
  out_name = cspl_strapp(out_name, tmp);
  free(tmp);

  outf = fopen(out_name, "wb");
  if (!outf) goto exit;

  hn = header_name(p, un);

  cspl_copyright_emit(outf, cspl_options_get_copyright(opts));

  cspl_license_emit(outf, cspl_options_get_license_type(opts));

  emit_header_annotation(outf, p, un);

  cspl_header_emit_guard_start(outf, hn);

  emit_header_system_includes(outf, p, un);

  cspl_header_emit_cpp_compat_start(outf, p);

  emit_header_typedef(outf, p, un);

  emit_header_local_includes(outf, p, un);

  emit_header_union(outf, p, un);

  emit_header_prototypes(outf, p, un);

  cspl_header_emit_cpp_compat_end(outf, p);

  cspl_header_emit_guard_end(outf, hn);

exit:
  if (out_name) free(out_name);
  if (hn) free(hn);
  if (outf) fclose(outf);

  return;
}

static void emit_source(cspl_project *p, cspl_union *un)
{
  char *out_name = NULL;
  char *tmp;
  cspl_options *opts;
  FILE *outf = NULL;
  char *hn = NULL;

  if (!p || !un) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  tmp = make_file_name(p, un, file_type_source);
  if (!tmp) goto exit;

  out_name = cspl_strapp(out_name, cspl_options_get_output_dir(opts));
  out_name = cspl_strapp(out_name, "/");
  out_name = cspl_strapp(out_name, tmp);
  free(tmp);

  outf = fopen(out_name, "wb");
  if (!outf) goto exit;

  cspl_copyright_emit(outf, cspl_options_get_copyright(opts));

  cspl_license_emit(outf, cspl_options_get_license_type(opts));

  emit_source_annotation(outf, p, un);

  emit_source_includes(outf, p, un);

  emit_source_functions(outf, p, un);

exit:
  if (out_name) free(out_name);
  if (hn) free(hn);
  if (outf) fclose(outf);

  return;
}

static void emit_header_annotation(FILE *f, cspl_project *p, cspl_union *un)
{
  cspl_options *opts;
  char *file_name = NULL;

  if (!f || !p || !un) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  file_name = make_file_name(p, un, file_type_source);

  switch (cspl_options_get_annotation_type(opts))
  {
    case cspl_annotation_type_doxygen:

      if (!file_name) break;

      fprintf(f, "/**\n");
      fprintf(f, " *  @file %s\n", file_name);
      fprintf(f, " *\n");
      fprintf(f, " *  @brief module providing union <i>%s_%s</i> and "
                 "supporting functions\n",
                 cspl_options_get_proj_name(opts),
                 un->name);
      fprintf(f, " *\n");
      fprintf(f, " *  This file was generated by csplat %s\n", VERSION);
      fprintf(f, " */\n");
      fprintf(f, "\n");

      break;

    case cspl_annotation_type_none: break;

    case cspl_annotation_type_plain:
    default:

      fprintf(f, "/*\n");
      fprintf(f, " *  %s\n", file_name);
      fprintf(f, " *\n");
      fprintf(f, " *  module providing union <i>%s_%s</i> and "
                 "supporting functions\n",
                 cspl_options_get_proj_name(opts),
                 un->name);
      fprintf(f, " *\n");
      fprintf(f, " *  This file was generated by csplat %s\n", VERSION);
      fprintf(f, " */\n");
      fprintf(f, "\n");

      break;
  }

exit:
  if (file_name) free(file_name);

  return;
}

static void emit_header_system_includes(FILE *f,
                                        cspl_project *p,
                                        cspl_union *un)
{
  bool did_one = false;

  if (!f || !p || !un) goto exit;

  if (has_stdbool(un))
  {
    fprintf(f, "#include <stdbool.h>\n");
    did_one = true;
  }

  if (has_stdint(un))
  {
    fprintf(f, "#include <stdint.h>\n");
    did_one = true;
  }

  if (did_one) fputc('\n', f);

exit:
  return;
}

static void emit_header_local_includes(FILE *f,
                                       cspl_project *p,
                                       cspl_union *un)
{
  cspl_includes *incls;
  cspl_include *incl;
  bool did_one = false;
  int i;

  if (!f || !p || !un) goto exit;

  incls = p->includes;

  for (i = 0; incls && (i < incls->n); i++)
  {
    incl = incls->include[i];
    switch (incl->type)
    {
      case cspl_include_type_local:
        fprintf(f, "#include \"%s\"\n", incl->path);
        did_one = true;
        break;

      case cspl_include_type_system: break;
      case cspl_include_type_project: break;
    }
  }

  if (did_one) fputc('\n', f);

  did_one = false;

  incls = un->includes;

  for (i = 0; incls && (i < incls->n); i++)
  {
    incl = incls->include[i];
    switch (incl->type)
    {
      case cspl_include_type_system:
      case cspl_include_type_local:
        break;

      case cspl_include_type_project:
        fprintf(f, "#include \"%s\"\n", incl->path);
        did_one = true;
        break;
    }
  }

  if (did_one) fputc('\n', f);

exit:
  return;
}

static void emit_header_typedef(FILE *f, cspl_project *p, cspl_union *un)
{
  cspl_options *opts;
  char *tn = NULL;

  if (!f || !p || !un) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  tn = type_name(p, un);
  if (!tn) goto exit;
  
  switch (cspl_options_get_annotation_type(opts))
  {
    case cspl_annotation_type_doxygen:

      fprintf(f, "  /**\n");
      fprintf(f, "   *  typedef union %s %s\n", tn, tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  @brief create type for union @a %s\n", tn);
      fprintf(f, "   */\n");
      fprintf(f, "\n");

      break;

    case cspl_annotation_type_none: break;

    case cspl_annotation_type_plain:
    default:

      fprintf(f, "  /*\n");
      fprintf(f, "   *  create type for union %s\n", tn);
      fprintf(f, "   */\n");
      fprintf(f, "\n");

      break;
  }

  fprintf(f, "typedef union %s %s;\n", tn, tn);

  fputc('\n', f);

exit:
  if (tn) free(tn);

  return;
}

static void emit_header_union(FILE *f, cspl_project *p, cspl_union *un)
{
  cspl_options *opts;
  char *tn = NULL;
  int i;

  if (!f || !p || !un) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  tn = type_name(p, un);
  if (!tn) goto exit;
  
  if (un->comment)
  {
    switch (cspl_options_get_annotation_type(opts))
    {
      case cspl_annotation_type_doxygen:

        fprintf(f, "  /**\n");
        fprintf(f, "   *  @union %s\n", tn);
        fprintf(f, "   *\n");
        fprintf(f, "   *  @brief %s\n", un->comment->line[0]);
        if (un->comment->n_lines > 1) fprintf(f, "   *\n");
        for (i = 1; i < un->comment->n_lines; i++)
          fprintf(f, "   *  %s\n", un->comment->line[i]);
        fprintf(f, "   */\n");
        fprintf(f, "\n");

        break;

      case cspl_annotation_type_none: break;

      case cspl_annotation_type_plain:
      default:

        fprintf(f, "  /*\n");
        fprintf(f, "   *  union %s\n", tn);
        fprintf(f, "   *\n");
        for (i = 1; i < un->comment->n_lines; i++)
          fprintf(f, "   *  %s\n", un->comment->line[i]);
        fprintf(f, "   */\n");
        fprintf(f, "\n");

        break;
    }
  }

  fprintf(f, "union %s\n", tn);
  fprintf(f, "{\n");

  emit_header_members(f, p, un);

  fprintf(f, "};\n");

  fputc('\n', f);

exit:
  if (tn) free(tn);

  return;
}

static void emit_header_members(FILE *f, cspl_project *p, cspl_union *un)
{
  int i;
  cspl_members *ms;
  cspl_member *m;

  if (!f || !p || !un) goto exit;

  ms = un->members;
  if (!ms) goto exit;

  for (i = 0; i < ms->n; i++)
  {
    m = ms->member[i];
    emit_header_member(f, p, un, m);
    fprintf(f, "\n");
  }

exit:
  return;
}

static void emit_header_member(FILE *f,
                               cspl_project *p,
                               cspl_union *un,
                               cspl_member *m)
{
  char *tn;
  cspl_options *opts;
  int st_len;
  char *comment = NULL;
  int i;

  if (!f || !p || !un || !m) goto exit;

    /* all anonymous references should be resolved already */
  if (!m->name) goto exit;

  tn = type_name(p, un);
  if (!tn) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  switch (m->source)
  {
    case cspl_source_type_project:
      fprintf(f, "  %s_%s ", cspl_options_get_proj_name(opts), m->type_name);
      break;

    default:
      fprintf(f, "  %s ", m->type_name);
      break;
  }
  for (i = 0; i < m->n_pointers; i++) fputc('*', f);
  if (m->name) fputs(m->name, f);
  for (i = 0; m->arrays && (i < m->arrays->n); i++)
    fprintf(f, "[%d]", m->arrays->array[i]->size);
  fputs(";", f);

  st_len = strlen(tn) + strlen(m->name) + 4;

  if (m->comment)
  {
    switch (cspl_options_get_annotation_type(opts))
    {
      case cspl_annotation_type_doxygen:
        comment = format_comment_lines(m->comment,
                                       st_len,
                                       cspl_annotation_type_doxygen);
        fprintf(f, comment);
        break;

      case cspl_annotation_type_none: break;

      case cspl_annotation_type_plain:
      default:
        comment = format_comment_lines(m->comment,
                                       st_len,
                                       cspl_annotation_type_plain);
        fprintf(f, comment);
        break;
    }
  }

exit:
  if (tn) free(tn);
  if (comment) free(comment);

  return;
}

static void emit_header_prototypes(FILE *f, cspl_project *p, cspl_union *un)
{
  fputs("  /*\n   *  basic maintenance functions\n   */\n\n", f);
  emit_header_new_prototype(f, p, un);
  emit_header_free_prototype(f, p, un);
  fputc('\n', f);
  emit_header_getter_and_setter_prototypes(f, p, un);
}

static void emit_header_new_prototype(FILE *f, cspl_project *p, cspl_union *un)
{
  char *tn;

  if (!f || !p || !un) goto exit;

  tn = type_name(p, un);
  if (!tn) goto exit;

  fprintf(f, "%s *%s_new(void);\n", tn, tn);

exit:
  return;
}

static void emit_header_free_prototype(FILE *f,
                                       cspl_project *p,
                                       cspl_union *un)
{
  char *tn;

  if (!f || !p || !un) goto exit;

  tn = type_name(p, un);
  if (!tn) goto exit;

  fprintf(f, "void %s_free(%s *un);\n", tn, tn);

exit:
  return;
}

static void emit_header_getter_and_setter_prototypes(FILE *f,
                                                     cspl_project *p,
                                                     cspl_union *un)
{
  int i;
  cspl_members *ms = NULL;
  cspl_member *m = NULL;

  if (!f || !p || !un) goto exit;

  ms = un->members;
  if (!ms) goto exit;

  fputs("  /*\n   *  getters and setters for union members\n   */\n\n", f);

  for (i = 0; i < ms->n; i++)
  {
    m = ms->member[i];
    emit_header_getter_prototype(f, p, un, m);
    emit_header_setter_prototype(f, p, un, m);
    fputc('\n', f);
  }

exit:
  return;
}

static void emit_header_getter_prototype(FILE *f,
                                         cspl_project *p,
                                         cspl_union *un,
                                         cspl_member *m)
{
  cspl_options *opts;
  char *ptr_str = NULL;
  char *arr_str = NULL;
  char num_str[25];
  char *tn;
  int i;

  if (!f || !p || !un || !m) goto exit;

    /* there should be no members w/o name at this point, but just in case */
  if (!m->name) goto exit;

  tn = type_name(p, un);
  if (!tn) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  memset(num_str, 0, 25);

  if (m->n_pointers)
  {
    for (i = 0; i < m->n_pointers; i++)
      ptr_str = cspl_strapp(ptr_str, "*");

    if (m->arrays && m->arrays->n)
    {
      for (i = 1; i < m->arrays->n; i++)
      {
        arr_str = cspl_strapp(arr_str, "[");
        sprintf(num_str, "%d", m->arrays->array[i]->size);
        arr_str = cspl_strapp(arr_str, num_str);
        arr_str = cspl_strapp(arr_str, "]");
      }
    }
  }
  else if (m->arrays && m->arrays->n)
  {
    for (i = 1; i < m->arrays->n; i++)
    {
      arr_str = cspl_strapp(arr_str, "[");
      sprintf(num_str, "%d", m->arrays->array[i]->size);
      arr_str = cspl_strapp(arr_str, num_str);
      arr_str = cspl_strapp(arr_str, "]");
    }
  }

  if (m->source == cspl_source_type_project)
  {
    fprintf(f,
            "%s_%s %s%s_get_%s(%s *un);\n",
            cspl_options_get_proj_name(opts),
            m->type_name,
            ptr_str ? ptr_str : "",
            tn,
            m->name,
            tn);
  }
  else
  {
    if (m->arrays && m->arrays->n)
    {
      if (arr_str)
      {
        fprintf(f,
                "%s %s(*%s_get_%s(%s *un))%s;\n",
                m->type_name,
                ptr_str ? &ptr_str[1] : "",
                tn,
                m->name,
                tn,
                arr_str);
      }
      else
      {
        fprintf(f,
                "%s %s*%s_get_%s(%s *un);\n",
                m->type_name,
                ptr_str ? &ptr_str[1] : "",
                tn,
                m->name,
                tn);
      }
    }
    else
    {
      fprintf(f,
              "%s %s%s_get_%s(%s *un);\n",
              m->type_name,
              ptr_str ? ptr_str : "",
              tn,
              m->name,
              tn);
    }
  }

exit:
  if (arr_str) free(arr_str);
  if (ptr_str) free(ptr_str);

  return;
}

static void emit_header_setter_prototype(FILE *f,
                                         cspl_project *p,
                                         cspl_union *un,
                                         cspl_member *m)
{
  cspl_options *opts;
  char *tn;
  char *ptr_str = NULL;
  char *arr_str = NULL;
  char num_str[25];
  int i;

  if (!f || !p || !un || !m) goto exit;

  tn = type_name(p, un);
  if (!tn) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  memset(num_str, 0, 25);

  if (m->arrays && m->arrays->n)
  {
    for (i = 1; i < m->arrays->n; i++)
    {
      arr_str = cspl_strapp(arr_str, "[");
      sprintf(num_str, "%d", m->arrays->array[i]->size);
      arr_str = cspl_strapp(arr_str, num_str);
      arr_str = cspl_strapp(arr_str, "]");
    }
  }

  if (m->n_pointers)
  {
    for (i = 0; i < m->n_pointers; i++)
      ptr_str = cspl_strapp(ptr_str, "*");
  }

  if (m->source == cspl_source_type_project)
  {
    fprintf(f,
            "void %s_set_%s(%s *un, %s_%s %s%s);\n",
            tn,
            m->name,
            tn,
            cspl_options_get_proj_name(opts),
            m->type_name,
            ptr_str ? ptr_str : "",
            m->name);
  }
  else
  {
    if (m->arrays && m->arrays->n)
    {
      if (arr_str)
      {
        fprintf(f,
                "void %s_set_%s(%s *un, %s %s(*%s)%s);\n",
                tn,
                m->name,
                tn,
                m->type_name,
                ptr_str ? ptr_str : "",
                m->name,
                arr_str);
      }
      else
      {
        fprintf(f,
                "void %s_set_%s(%s *un, %s %s*%s);\n",
                tn,
                m->name,
                tn,
                m->type_name,
                ptr_str ? ptr_str : "",
                m->name);
      }
    }
    else
    {
      fprintf(f,
              "void %s_set_%s(%s *un, %s %s%s);\n",
              tn,
              m->name,
              tn,
              m->type_name,
              ptr_str ? ptr_str : "",
              m->name);
    }
  }

exit:
  if (ptr_str) free(ptr_str);

  return;
}

static void emit_source_annotation(FILE *f, cspl_project *p, cspl_union *un)
{
  cspl_options *opts;
  char *file_name = NULL;

  if (!f || !p || !un) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  file_name = make_file_name(p, un, file_type_source);

  switch (cspl_options_get_annotation_type(opts))
  {
    case cspl_annotation_type_doxygen:

      if (!file_name) break;

      fprintf(f, "/**\n");
      fprintf(f, " *  @file %s\n", file_name);
      fprintf(f, " *\n");
      fprintf(f, " *  @brief module providing union <i>%s_%s</i> and "
                 "functions to create,\n"
                 " *  maintain, and destroy said union.\n",
                 cspl_options_get_proj_name(opts),
                 un->name);
      fprintf(f, " *\n");
      fprintf(f, " *  This file was generated by csplat %s\n", VERSION);
      fprintf(f, " */\n");
      fprintf(f, "\n");

      break;

    case cspl_annotation_type_none:

    case cspl_annotation_type_plain:
    default:

      fprintf(f, "/*\n");
      fprintf(f, " *  %s\n", file_name);
      fprintf(f, " *\n");
      fprintf(f, " *  module providing union <i>%s_%s</i> and functions to "
                 "convert create,\n"
                 " *  maintain, and destroy said union.\n",
                 cspl_options_get_proj_name(opts),
                 un->name);
      fprintf(f, " *\n");
      fprintf(f, " *  This file was generated by csplat %s\n", VERSION);
      fprintf(f, " */\n");
      fprintf(f, "\n");

      break;
  }

exit:
  if (file_name) free(file_name);

  return;
}

static void emit_source_includes(FILE *f, cspl_project *p, cspl_union *un)
{
  cspl_includes *incls;
  cspl_include *incl;
  char *hn = NULL;
  int i;

  if (!f || !p || !un) goto exit;

  incls = p->includes;
  if (!incls) goto exit;

  hn = make_file_name(p, un, file_type_header);

    /* emit system includes first */
  for (i = 0; i < incls->n; i++)
  {
    incl = incls->include[i];
    switch (incl->type)
    {
      case cspl_include_type_system:
        fprintf(f, "#include <%s>\n", incl->path);
        break;
      default: break;
    }
  }

    /* emit system includes we know we need */
  fprintf(f, "#include <stdlib.h>\n");
  fprintf(f, "#include <string.h>\n");

  if (i) fprintf(f, "\n");

    /* emit local includes */
  for (i = 0; i < incls->n; i++)
  {
    incl = incls->include[i];
    switch (incl->type)
    {
      case cspl_include_type_local:
        fprintf(f, "#include \"%s\"\n", incl->path);
        break;
      default: break;
    }
  }

    /* union specific include */
  fprintf(f, "#include \"%s\"\n", hn);

  if (i) fprintf(f, "\n");

exit:
  if (hn) free(hn);

  return;
}

static void emit_source_functions(FILE *f, cspl_project *p, cspl_union *un)
{
  if (!f || !p || !un) goto exit;

  emit_source_basic_functions(f, p, un);
  emit_source_getters_and_setters(f, p, un);

exit:
  return;
}

static void emit_source_basic_functions(FILE *f,
                                        cspl_project *p,
                                        cspl_union *un)
{
  if (!f || !p || !un) goto exit;

  emit_source_new_function(f, p, un);
  emit_source_free_function(f, p, un);

exit:
  return;
}

static void emit_source_new_function(FILE *f, cspl_project *p, cspl_union *un)
{
  char *tn;
  cspl_options *opts;

  if (!f || !p || !un) goto exit;

  tn = type_name(p, un);
  if (!tn) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  switch (cspl_options_get_annotation_type(opts))
  {
    case cspl_annotation_type_doxygen:

      fprintf(f, "  /**\n");
      fprintf(f, "   *  @brief creates a new st of @a %s\n", tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  @par Parameters\n");
      fprintf(f, "   *    None.\n");
      fprintf(f, "   *\n");
      fprintf(f, "   *  @return pointer to @a %s\n", tn);
      fprintf(f, "   */\n");
      fprintf(f, "\n");

      break;

    case cspl_annotation_type_none: break;

    case cspl_annotation_type_plain:
    default:

      fprintf(f, "  /*\n");
      fprintf(f, "   *  creates a new st of %s\n", tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  Parameters\n");
      fprintf(f, "   *    None.\n");
      fprintf(f, "   *\n");
      fprintf(f, "   *  Returns\n");
      fprintf(f, "   *    pointer to %s\n", tn);
      fprintf(f, "   */\n");
      fprintf(f, "\n");

      break;
  }

  fprintf(f, "%s *%s_new(void)\n", tn, tn);
  fputs("{\n", f);
  fprintf(f, "  %s *un;\n", tn);
  fputs("\n", f);
  fprintf(f, "  un = malloc(sizeof(%s));\n", tn);
  fprintf(f, "  if (un) memset(un, 0, sizeof(%s));\n", tn);
  fputs("\n", f);
  fputs("  return un;\n", f);
  fputs("}\n", f);
  fputs("\n", f);

exit:
  if (tn) free(tn);

  return;
}

static void emit_source_free_function(FILE *f, cspl_project *p, cspl_union *un)
{
  char *tn = NULL;
  char *mtn = NULL;
  cspl_options *opts;
  cspl_member *m;
  bool did_member_free = false;
  int i;

  if (!f || !p || !un) goto exit;

  tn = type_name(p, un);
  if (!tn) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  switch (cspl_options_get_annotation_type(opts))
  {
    case cspl_annotation_type_doxygen:

      fprintf(f, "  /**\n");
      fprintf(f, "   *  @brief frees all memory allocated to @p un\n");
      fprintf(f, "   *\n");
      fprintf(f, "   *  @param un - pointer to @a %s\n", tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  @par Returns\n");
      fprintf(f, "   *    Nothing.\n");
      fprintf(f, "   */\n");
      fprintf(f, "\n");

      break;

    case cspl_annotation_type_none: break;

    case cspl_annotation_type_plain:
    default:

      fprintf(f, "  /*\n");
      fprintf(f, "   *  frees all memory allocated to un\n");
      fprintf(f, "   *\n");
      fprintf(f, "   *  Parameters\n");
      fprintf(f, "   *    un - pointer to %s\n", tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  Returns\n");
      fprintf(f, "   *    Nothing.\n");
      fprintf(f, "   */\n");
      fprintf(f, "\n");

      break;
  }

  fprintf(f, "void %s_free(%s *un)\n", tn, tn);
  fputs("{\n", f);
  fprintf(f, "  int i;\n");
  fputs("\n", f);
  fprintf(f, "  if (!un) return;\n");
  fputs("\n", f);
    
  for (i = 0; un->members && (i < un->members->n); i++)
  {
    m = un->members->member[i];

    switch (m->source)
    {
      case cspl_source_type_primitive:
        break;

      case cspl_source_type_external:
        break;

      case cspl_source_type_project:

        if (m->arrays && m->arrays->n) break;
        if (m->n_pointers != 1) break;
        mtn = member_type_name(p, m);
        if (!mtn) break;
        fprintf(f,
                "  if (un->%s) %s_free(un->%s);\n",
                m->name,
                mtn,
                m->name);
        did_member_free = true;

        break;

      case cspl_source_type_TBD:
      default:
        break;
    }
  }

  if (did_member_free) fputs("\n", f);

  fprintf(f, "  free(un);\n");
  fputs("}\n", f);
  fputs("\n", f);

exit:
  if (tn) free(tn);
  if (mtn) free(mtn);

  return;
}

static void emit_source_getters_and_setters(FILE *f,
                                            cspl_project *p,
                                            cspl_union *un)
{
  cspl_members *ms;
  cspl_member *m;
  int i;

  if (!f || !p || !un) goto exit;

  ms = un->members;
  if (!ms) goto exit;

  for (i = 0; i < ms->n; i++)
  {
    m = ms->member[i];
    if (!m) continue;
    emit_source_getter_function(f, p, un, m);
    emit_source_setter_function(f, p, un, m);
  }

exit:
  return;
}

static void emit_source_getter_function(FILE *f,
                                        cspl_project *p,
                                        cspl_union *un,
                                        cspl_member *m)
{
  char *tn = NULL;
  char *ptr_str = NULL;
  char *arr_str = NULL;
  char num_str[25];
  cspl_options *opts;
  int i;

  if (!f || !p || !un || !m) goto exit;

  tn = type_name(p, un);
  if (!tn) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  memset(num_str, 0, 25);

  switch (cspl_options_get_annotation_type(opts))
  {
    case cspl_annotation_type_doxygen:

      fprintf(f, "  /**\n");
      fprintf(f, "   *  @brief returns %s from @p st\n", m->name);
      fprintf(f, "   *\n");
      fprintf(f, "   *  @param st - pointer to @a %s\n", tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  @return value of @a %s\n", m->name);
      fprintf(f, "   */\n");
      fprintf(f, "\n");

      break;

    case cspl_annotation_type_none: break;

    case cspl_annotation_type_plain:
    default:

      fprintf(f, "  /*\n");
      fprintf(f, "   *  returns %s from st\n", m->name);
      fprintf(f, "   *\n");
      fprintf(f, "   *  Parameters\n");
      fprintf(f, "   *    st - pointer to %s\n", tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  Returns\n");
      fprintf(f, "   *    value of @a %s\n", m->name);
      fprintf(f, "   */\n");
      fprintf(f, "\n");

      break;
  }

  if (m->arrays && m->arrays->n)
  {
    for (i = 1; i < m->arrays->n; i++)
    {
      arr_str = cspl_strapp(arr_str, "[");
      sprintf(num_str, "%d", m->arrays->array[i]->size);
      arr_str = cspl_strapp(arr_str, num_str);
      arr_str = cspl_strapp(arr_str, "]");
    }

    for (i = 1; i < m->n_pointers; i++)
      ptr_str = cspl_strapp(ptr_str, "*");
  }
  else if (m->n_pointers)
  {
    for (i = 0; i < m->n_pointers; i++)
      ptr_str = cspl_strapp(ptr_str, "*");
  }

  if (m->source == cspl_source_type_project)
  {
    fprintf(f,
            "%s_%s %s%s_get_%s(%s *un)\n",
            cspl_options_get_proj_name(opts),
            m->type_name,
            ptr_str ? ptr_str : "",
            tn,
            m->name,
            tn);
  }
  else
  {
    if (m->arrays && m->arrays->n)
    {
      if (arr_str)
      {
        fprintf(f,
                "%s %s(*%s_get_%s(%s *un))%s\n",
                m->type_name,
                ptr_str ? ptr_str : "",
                tn,
                m->name,
                tn,
                arr_str);
      }
      else
      {
        fprintf(f,
                "%s %s*%s_get_%s(%s *un)\n",
                m->type_name,
                ptr_str ? ptr_str : "",
                tn,
                m->name,
                tn);
      }
    }
    else
    {
      fprintf(f,
              "%s %s%s_get_%s(%s *un)\n",
              m->type_name,
              ptr_str ? ptr_str : "",
              tn,
              m->name,
              tn);
    }
  }

  fputs("{\n", f);

  if (ptr_str)
  {
    if (m->source == cspl_source_type_project)
    {
      fprintf(f,
              "  return un ? (%s_%s %s)un->%s : NULL;\n",
              cspl_options_get_proj_name(opts),
              m->type_name,
              ptr_str,
              m->name);
    }
    else
      fprintf(f,
              "  return un ? (%s %s)un->%s : NULL;\n",
              m->type_name,
              ptr_str,
              m->name);
  }
  else
    fprintf(f, "  return un->%s;\n", m->name);
    
  fputs("}\n", f);
  fputs("\n", f);

exit:
  if (tn) free(tn);
  if (ptr_str) free(ptr_str);
  if (arr_str) free(arr_str);

  return;
}

static void emit_source_setter_function(FILE *f,
                                        cspl_project *p,
                                        cspl_union *un,
                                        cspl_member *m)
{
  char *tn = NULL;
  char *mtn = NULL;
  char *ptr_str = NULL;
  char *arr_str = NULL;
  char num_str[25];
  cspl_options *opts;
  int ndnt = 1;
  int i;

  if (!f || !p || !un || !m) goto exit;

  tn = type_name(p, un);
  if (!tn) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  memset(num_str, 0, 25);

  switch (cspl_options_get_annotation_type(opts))
  {
    case cspl_annotation_type_doxygen:

      fprintf(f, "  /**\n");
      fprintf(f, "   *  @brief sets value of %s in @p st\n", m->name);
      fprintf(f, "   *\n");
      fprintf(f, "   *  @param st - pointer to @a %s\n", tn);
      fprintf(f,
              "   *  @param %s - value of or pointer to @a %s\n",
              m->name,
              m->type_name);
      fprintf(f, "   *\n");
      fprintf(f, "   *  @par Returns\n");
      fprintf(f, "   *    Nothing.\n");
      fprintf(f, "   */\n");
      fprintf(f, "\n");

      break;

    case cspl_annotation_type_none: break;

    case cspl_annotation_type_plain:
    default:

      fprintf(f, "  /*\n");
      fprintf(f, "   *  sets value of %s in st\n", m->name);
      fprintf(f, "   *\n");
      fprintf(f, "   *  Parameters\n");
      fprintf(f, "   *    st - pointer to %s\n", tn);
      fprintf(f,
              "   *    %s - value of or pointer to %s\n",
              m->name,
              m->type_name);
      fprintf(f, "   *\n");
      fprintf(f, "   *  Returns\n");
      fprintf(f, "   *    Nothing.\n");
      fprintf(f, "   */\n");
      fprintf(f, "\n");

      break;
  }

  if (m->arrays && m->arrays->n)
  {
    for (i = 1; i < m->arrays->n; i++)
    {
      arr_str = cspl_strapp(arr_str, "[");
      sprintf(num_str, "%d", m->arrays->array[i]->size);
      arr_str = cspl_strapp(arr_str, num_str);
      arr_str = cspl_strapp(arr_str, "]");
    }
  }

  if (m->n_pointers)
  {
    for (i = 0; i < m->n_pointers; i++)
      ptr_str = cspl_strapp(ptr_str, "*");
  }

  if (m->source == cspl_source_type_project)
  {
    fprintf(f,
            "void %s_set_%s(%s *un, %s_%s %s%s)\n",
            tn,
            m->name,
            tn,
            cspl_options_get_proj_name(opts),
            m->type_name,
            ptr_str ? ptr_str : "",
            m->name);
  }
  else
  {
    if (m->arrays && m->arrays->n)
    {
      if (arr_str)
      {
        fprintf(f,
                "void %s_set_%s(%s *un, %s %s(*%s)%s)\n",
                tn,
                m->name,
                tn,
                m->type_name,
                ptr_str ? ptr_str : "",
                m->name,
                arr_str);
      }
      else
      {
        fprintf(f,
                "void %s_set_%s(%s *un, %s %s*%s)\n",
                tn,
                m->name,
                tn,
                m->type_name,
                ptr_str ? ptr_str : "",
                m->name);
      }
    }
    else
    {
      fprintf(f,
              "void %s_set_%s(%s *un, %s %s%s)\n",
              tn,
              m->name,
              tn,
              m->type_name,
              ptr_str ? ptr_str : "",
              m->name);
    }
  }
  fputs("{\n", f);

  if (arr_str) free(arr_str);
  arr_str = NULL;

  if (m->arrays && m->arrays->n)
  {
    fprintf(f, "  int ");

    for (i = 0; i < m->arrays->n; i++)
      fprintf(f, "%si%d", i ? ", " : "", i + 1);

    fprintf(f, ";\n");

    fputc('\n', f);
  }

  fprintf(f, "  if (!un) return;\n");

    /*
     * for unions, always just set the member value to the supplied value
     * if different action is required here, it needs to be in implemented in
     * user's logic
     * if type is array with no pointers, do specific array copy
     */

  if (m->arrays && m->arrays->n)
  {
    fprintf(f, "  if (!%s) return;\n", m->name);

    fputc('\n', f);

    ndnt = 1;

    for (i = 0; i < m->arrays->n; i++)
    {
      arr_str = cspl_strapp(arr_str, "[i");
      sprintf(num_str, "%d", i + 1);
      arr_str = cspl_strapp(arr_str, num_str);
      arr_str = cspl_strapp(arr_str, "]");

      indent(f, ndnt);
      fprintf(f,
              "for (i%d = 0; i%d < %d; i%d++)\n",
              i + 1,
              i + 1,
              m->arrays->array[i]->size,
              i + 1);

      indent(f, ndnt);
      fprintf(f, "{\n");

      ++ndnt;
    }

    indent(f, ndnt);
    fprintf(f,
            "un->%s%s = %s%s;\n",
            m->name,
            arr_str,
            m->name,
            arr_str);

    --ndnt;

    for (i = 0; i < m->arrays->n; i++)
    {
      indent(f, ndnt);
      fprintf(f, "}\n");

      --ndnt;
    }
  }
  else
  {
    fputs("\n", f);
    fprintf(f, "  un->%s = %s;\n", m->name, m->name);
  }

  fputs("}\n", f);
  fputs("\n", f);

exit:
  if (tn) free(tn);
  if (mtn) free(mtn);
  if (ptr_str) free(ptr_str);
  if (arr_str) free(arr_str);

  return;
}

static char *make_file_name(cspl_project *p, cspl_union *un, file_type ft)
{
  char *file_name = NULL;
  cspl_options *opts;

  if (!p || !un) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  file_name = cspl_strapp(file_name, cspl_options_get_proj_name(opts));
  file_name = cspl_strapp(file_name, "-");
  file_name = cspl_strapp(file_name, un->name);
  switch (ft)
  {
    case file_type_header: file_name = cspl_strapp(file_name, ".h"); break;
    case file_type_source: file_name = cspl_strapp(file_name, ".c"); break;
  }

exit:
  return file_name;
}

static bool has_stdbool(cspl_union *un)
{
  bool has_one = false;
  cspl_members *ms;
  cspl_member *m;
  int i;

  if (!un) goto exit;

  ms = un->members;
  if (!ms) goto exit;

  for (i = 0; i < ms->n; i++)
  {
    m = ms->member[i];
    if (!m) continue;
    if (m->has_stdbool)
    {
      has_one = true;
      goto exit;
    }
  }

exit:
  return has_one;
}

static bool has_stdint(cspl_union *un)
{
  bool has_one = false;
  cspl_members *ms;
  cspl_member *m;
  int i;

  if (!un) goto exit;

  ms = un->members;
  if (!ms) goto exit;

  for (i = 0; i < ms->n; i++)
  {
    m = ms->member[i];
    if (!m) continue;
    if (m->has_stdint)
    {
      has_one = true;
      goto exit;
    }
  }

exit:
  return has_one;
}

