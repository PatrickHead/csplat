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
 *  @file gen-decl-struct.h
 *
 *  @brief generate API functions for a struct declaration
 */

#include <stdio.h>

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "config.h"

#include "strapp.h"
#include "project.h"
#include "header.h"
#include "license.h"
#include "copyright.h"

#include "comment-suspense.h"
#include "gen-decl-struct.h"

#define N_SPACES 2  /**<  defines spaces per indent */

  /**
   *  @brief identifies type of file to generate
   */

typedef enum
{
  file_type_header,  /**<  header file generation  */
  file_type_source   /**<  source file generation  */
} file_type;

  /*
   *  module specific function prototypes
   */

static void indent(FILE *f, int n);

static char *header_name(csplat_project *p, csplat_struct *st);
static char *type_name(csplat_project *p, csplat_struct *st);
static char *member_type_name(csplat_project *p, csplat_member *m);

static void emit_header(csplat_project *p, csplat_struct *st);
static void emit_source(csplat_project *p, csplat_struct *st);

static void emit_header_annotation(FILE *f,
                                   csplat_project *p,
                                   csplat_struct *st);
static void emit_header_includes(FILE *f, csplat_project *p, csplat_struct *st);
static void emit_header_typedef(FILE *f, csplat_project *p, csplat_struct *st);
static void emit_header_struct(FILE *f, csplat_project *p, csplat_struct *st);
static void emit_header_members(FILE *f, csplat_project *p, csplat_struct *st);
static void emit_header_member(FILE *f,
                               csplat_project *p,
                               csplat_struct *st,
                               csplat_member *m);
static void emit_header_prototypes(FILE *f,
                                   csplat_project *p,
                                   csplat_struct *st);
static void emit_header_new_prototype(FILE *f,
                                      csplat_project *p,
                                      csplat_struct *st);
static void emit_header_dup_prototype(FILE *f,
                                      csplat_project *p,
                                      csplat_struct *st);
static void emit_header_free_prototype(FILE *f,
                                       csplat_project *p,
                                       csplat_struct *st);
static void emit_header_getter_and_setter_prototypes(FILE *f,
                                                     csplat_project *p,
                                                     csplat_struct *st);
static void emit_header_getter_prototype(FILE *f,
                                         csplat_project *p,
                                         csplat_struct *st,
                                         csplat_member *m);
static void emit_header_setter_prototype(FILE *f,
                                         csplat_project *p,
                                         csplat_struct *st,
                                         csplat_member *m);
static void emit_header_register_prototypes(FILE *f,
                                            csplat_project *p,
                                            csplat_struct *st);

static void emit_source_annotation(FILE *f,
                                   csplat_project *p,
                                   csplat_struct *st);
static void emit_source_includes(FILE *f, csplat_project *p, csplat_struct *st);
static void emit_source_globals(FILE *f, csplat_project *p, csplat_struct *st);
static void emit_source_functions(FILE *f,
                                  csplat_project *p,
                                  csplat_struct *st);
static void emit_source_basic_functions(FILE *f,
                                        csplat_project *p,
                                        csplat_struct *st);
static void emit_source_new_function(FILE *f,
                                     csplat_project *p,
                                     csplat_struct *st);
static void emit_source_dup_function(FILE *f,
                                     csplat_project *p,
                                     csplat_struct *st);
static void emit_source_free_function(FILE *f,
                                      csplat_project *p,
                                      csplat_struct *st);
static void emit_source_getters_and_setters(FILE *f,
                                            csplat_project *p,
                                            csplat_struct *st);
static void emit_source_getter_function(FILE *f,
                                        csplat_project *p,
                                        csplat_struct *st,
                                        csplat_member *m);
static void emit_source_setter_function(FILE *f,
                                        csplat_project *p,
                                        csplat_struct *st,
                                        csplat_member *m);
static void emit_source_register_functions(FILE *f,
                                           csplat_project *p,
                                           csplat_struct *st);
static void emit_source_register_new_function(FILE *f,
                                              csplat_project *p,
                                              csplat_struct *st);
static void emit_source_register_dup_function(FILE *f,
                                              csplat_project *p,
                                              csplat_struct *st);
static void emit_source_register_free_function(FILE *f,
                                               csplat_project *p,
                                               csplat_struct *st);
static void emit_source_register_member_set_function(FILE *f,
                                                     csplat_project *p,
                                                     csplat_struct *st,
                                                     csplat_member *m);

static char *make_file_name(csplat_project *p, csplat_struct *st, file_type ft);
static bool has_stdbool(csplat_struct *st);
static bool has_stdint(csplat_struct *st);

  /**
   *  @brief  generates API functions to manage an instance of @p st
   *
   *  @param proj - pointer to @a cspl_project struct
   *  @param st - pointer to @a cspl_struct struct
   *
   *  @return true on error, false on success
   */

bool csplat_generate_declaration_struct(csplat_project *proj, csplat_struct *st)
{
  bool errors =  false;

  if (!proj || !st) goto exit;

  emit_header(proj, st);
  emit_source(proj, st);

exit:
  return errors;
}

  /*
   *  module specific functions
   */

static void indent(FILE *f, int n)
{
  int i;

  if (!f) return;

  for (i = 0; i < n * N_SPACES; i++) fputc(' ', f);
}

static char *header_name(csplat_project *p, csplat_struct *st)
{
  char *hn = NULL;
  csplat_options *opts;
  char *s;

  if (!p || !st) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  hn = csplat_strapp(hn, csplat_options_get_proj_name(opts));
  hn = csplat_strapp(hn, "_");
  hn = csplat_strapp(hn, st->name);
  hn = csplat_strapp(hn, "_h");

  s = hn;
  while (*s)
  {
    *s = toupper(*s);
    ++s;
  }

exit:
  return hn;
}

static char *type_name(csplat_project *p, csplat_struct *st)
{
  csplat_options *opts;
  char *tn = NULL;

  if (!p || !st) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  tn = csplat_strapp(tn, csplat_options_get_proj_name(opts));
  tn = csplat_strapp(tn, "_");
  tn = csplat_strapp(tn, st->name);

exit:
  return tn;
}

static char *member_type_name(csplat_project *p, csplat_member *m)
{
  csplat_options *opts;
  char *tn = NULL;

  if (!p || !m) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  tn = csplat_strapp(tn, csplat_options_get_proj_name(opts));
  tn = csplat_strapp(tn, "_");
  tn = csplat_strapp(tn, m->type_name);

exit:
  return tn;
}

static void emit_header(csplat_project *p, csplat_struct *st)
{
  char *out_name = NULL;
  char *tmp;
  csplat_options *opts;
  FILE *outf = NULL;
  char *hn = NULL;

  if (!p || !st) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  tmp = make_file_name(p, st, file_type_header);
  if (!tmp) goto exit;

  out_name = csplat_strapp(out_name, csplat_options_get_output_dir(opts));
  out_name = csplat_strapp(out_name, "/");
  out_name = csplat_strapp(out_name, tmp);
  free(tmp);

  outf = fopen(out_name, "wb");
  if (!outf) goto exit;

  hn = header_name(p, st);

  csplat_copyright_emit(outf, csplat_options_get_copyright(opts));

  csplat_license_emit(outf, csplat_options_get_license_type(opts));

  emit_header_annotation(outf, p, st);

  csplat_header_emit_guard_start(outf, hn);

  emit_header_includes(outf, p, st);

  csplat_header_emit_cpp_compat_start(outf, p);

  emit_header_typedef(outf, p, st);

  emit_header_struct(outf, p, st);

  emit_header_prototypes(outf, p, st);

  csplat_header_emit_cpp_compat_end(outf, p);

  csplat_header_emit_guard_end(outf, hn);

exit:
  if (out_name) free(out_name);
  if (hn) free(hn);
  if (outf) fclose(outf);

  return;
}

static void emit_source(csplat_project *p, csplat_struct *st)
{
  char *out_name = NULL;
  char *tmp;
  csplat_options *opts;
  FILE *outf = NULL;
  char *hn = NULL;

  if (!p || !st) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  tmp = make_file_name(p, st, file_type_source);
  if (!tmp) goto exit;

  out_name = csplat_strapp(out_name, csplat_options_get_output_dir(opts));
  out_name = csplat_strapp(out_name, "/");
  out_name = csplat_strapp(out_name, tmp);
  free(tmp);

  outf = fopen(out_name, "wb");
  if (!outf) goto exit;

  csplat_copyright_emit(outf, csplat_options_get_copyright(opts));

  csplat_license_emit(outf, csplat_options_get_license_type(opts));

  emit_source_annotation(outf, p, st);

  emit_source_includes(outf, p, st);

  emit_source_globals(outf, p, st);

  emit_source_functions(outf, p, st);

exit:
  if (out_name) free(out_name);
  if (hn) free(hn);
  if (outf) fclose(outf);

  return;
}

static void emit_header_annotation(FILE *f, csplat_project *p, csplat_struct *st)
{
  csplat_options *opts;
  char *file_name = NULL;

  if (!f || !p || !st) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  file_name = make_file_name(p, st, file_type_source);

  switch (csplat_options_get_annotation_type(opts))
  {
    case csplat_annotation_type_doxygen:

      if (!file_name) break;

      fprintf(f, "/**\n");
      fprintf(f, " *  @file %s\n", file_name);
      fprintf(f, " *\n");
      fprintf(f, " *  @brief module providing struct <i>%s_%s</i> and "
                 "supporting functions\n",
                 csplat_options_get_proj_name(opts),
                 st->name);
      fprintf(f, " *\n");
      fprintf(f, " *  This file was generated by csplat %s\n", VERSION);
      fprintf(f, " */\n");
      fprintf(f, "\n");

      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
    default:

      fprintf(f, "/*\n");
      fprintf(f, " *  %s\n", file_name);
      fprintf(f, " *\n");
      fprintf(f, " *  module providing struct <i>%s_%s</i> and "
                 "supporting functions\n",
                 csplat_options_get_proj_name(opts),
                 st->name);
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

static void emit_header_includes(FILE *f, csplat_project *p, csplat_struct *st)
{
  csplat_includes *incls;
  csplat_include *incl;
  bool did_one = false;
  int i;

  if (!f || !p || !st) goto exit;

  incls = p->includes;

  if (has_stdbool(st))
  {
    fprintf(f, "#include <stdbool.h>\n");
    did_one = true;
  }

  if (has_stdint(st))
  {
    fprintf(f, "#include <stdint.h>\n");
    did_one = true;
  }

  for (i = 0; incls && (i < incls->n); i++)
  {
    incl = incls->include[i];
    switch (incl->type)
    {
      case csplat_include_type_system:
        fprintf(f, "#include <%s>\n", incl->path);
        did_one = true;
        break;

      case csplat_include_type_local:
        fprintf(f, "#include \"%s\"\n", incl->path);
        did_one = true;
        break;

      case csplat_include_type_project: break;
    }
  }

  if (did_one) fputc('\n', f);

  did_one = false;

  incls = st->includes;

  for (i = 0; incls && (i < incls->n); i++)
  {
    incl = incls->include[i];
    switch (incl->type)
    {
      case csplat_include_type_system:
      case csplat_include_type_local:
        break;

      case csplat_include_type_project:
        fprintf(f, "#include \"%s\"\n", incl->path);
        did_one = true;
        break;
    }
  }

  if (did_one) fputc('\n', f);

exit:
  return;
}

static void emit_header_typedef(FILE *f, csplat_project *p, csplat_struct *st)
{
  csplat_options *opts;
  char *tn = NULL;

  if (!f || !p || !st) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  tn = type_name(p, st);
  if (!tn) goto exit;
  
  switch (csplat_options_get_annotation_type(opts))
  {
    case csplat_annotation_type_doxygen:

      fprintf(f, "  /**\n");
      fprintf(f, "   *  typedef struct %s %s\n", tn, tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  @brief create type for struct @a %s\n", tn);
      fprintf(f, "   */\n");
      fprintf(f, "\n");

      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
    default:

      fprintf(f, "  /*\n");
      fprintf(f, "   *  create type for struct %s\n", tn);
      fprintf(f, "   */\n");
      fprintf(f, "\n");

      break;
  }

  fprintf(f, "typedef struct %s %s;\n", tn, tn);

  fputc('\n', f);

exit:
  if (tn) free(tn);

  return;
}

static void emit_header_struct(FILE *f, csplat_project *p, csplat_struct *st)
{
  csplat_options *opts;
  char *tn = NULL;
  int i;

  if (!f || !p || !st) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  tn = type_name(p, st);
  if (!tn) goto exit;
  
  if (st->comment)
  {
    switch (csplat_options_get_annotation_type(opts))
    {
      case csplat_annotation_type_doxygen:

        fprintf(f, "  /**\n");
        fprintf(f, "   *  @struct %s\n", tn);
        fprintf(f, "   *\n");
        fprintf(f, "   *  @brief %s\n", st->comment->line[0]);
        if (st->comment->n_lines > 1) fprintf(f, "   *\n");
        for (i = 1; i < st->comment->n_lines; i++)
          fprintf(f, "   *  %s\n", st->comment->line[i]);
        fprintf(f, "   */\n");
        fprintf(f, "\n");

        break;

      case csplat_annotation_type_none: break;

      case csplat_annotation_type_plain:
      default:

        fprintf(f, "  /*\n");
        fprintf(f, "   *  struct %s\n", tn);
        fprintf(f, "   *\n");
        for (i = 1; i < st->comment->n_lines; i++)
          fprintf(f, "   *  %s\n", st->comment->line[i]);
        fprintf(f, "   */\n");
        fprintf(f, "\n");

        break;
    }
  }

  fprintf(f, "struct %s\n", tn);
  fprintf(f, "{\n");

  emit_header_members(f, p, st);

  fprintf(f, "};\n");

  fputc('\n', f);

exit:
  if (tn) free(tn);

  return;
}

static void emit_header_members(FILE *f, csplat_project *p, csplat_struct *st)
{
  int i;
  csplat_members *ms;
  csplat_member *m;

  if (!f || !p || !st) goto exit;

  ms = st->members;
  if (!ms) goto exit;

  for (i = 0; i < ms->n; i++)
  {
    m = ms->member[i];
    emit_header_member(f, p, st, m);
    fprintf(f, "\n");
  }

exit:
  return;
}

static void emit_header_member(FILE *f,
                               csplat_project *p,
                               csplat_struct *st,
                               csplat_member *m)
{
  char *tn;
  csplat_options *opts;
  int st_len;
  char *comment = NULL;
  int i;

  if (!f || !p || !st || !m) goto exit;

    /* all anonymous references should be resolved already */
  if (!m->name) goto exit;

  tn = type_name(p, st);
  if (!tn) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  switch (m->source)
  {
    case csplat_source_type_project:
      fprintf(f, "  %s_%s ", csplat_options_get_proj_name(opts), m->type_name);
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
    switch (csplat_options_get_annotation_type(opts))
    {
      case csplat_annotation_type_doxygen:
        comment = format_comment_lines(m->comment,
                                       st_len,
                                       csplat_annotation_type_doxygen);
        fprintf(f, comment);
        break;

      case csplat_annotation_type_none: break;

      case csplat_annotation_type_plain:
      default:
        comment = format_comment_lines(m->comment,
                                       st_len,
                                       csplat_annotation_type_plain);
        fprintf(f, comment);
        break;
    }
  }

exit:
  if (tn) free(tn);
  if (comment) free(comment);

  return;
}

static void emit_header_prototypes(FILE *f, csplat_project *p, csplat_struct *st)
{
  fputs("  /*\n   *  basic maintenance functions\n   */\n\n", f);
  emit_header_new_prototype(f, p, st);
  emit_header_dup_prototype(f, p, st);
  emit_header_free_prototype(f, p, st);
  fputc('\n', f);
  emit_header_getter_and_setter_prototypes(f, p, st);
  emit_header_register_prototypes(f, p, st);
}

static void emit_header_new_prototype(FILE *f, csplat_project *p, csplat_struct *st)
{
  char *tn;

  if (!f || !p || !st) goto exit;

  tn = type_name(p, st);
  if (!tn) goto exit;

  fprintf(f, "%s *%s_new(void);\n", tn, tn);

exit:
  return;
}

static void emit_header_dup_prototype(FILE *f, csplat_project *p, csplat_struct *st)
{
  char *tn;

  if (!f || !p || !st) goto exit;

  tn = type_name(p, st);
  if (!tn) goto exit;

  fprintf(f, "%s *%s_dup(%s *st);\n", tn, tn, tn);

exit:
  return;
}

static void emit_header_free_prototype(FILE *f,
                                       csplat_project *p,
                                       csplat_struct *st)
{
  char *tn;

  if (!f || !p || !st) goto exit;

  tn = type_name(p, st);
  if (!tn) goto exit;

  fprintf(f, "void %s_free(%s *st);\n", tn, tn);

exit:
  return;
}

static void emit_header_getter_and_setter_prototypes(FILE *f,
                                                     csplat_project *p,
                                                     csplat_struct *st)
{
  int i;
  csplat_members *ms = NULL;
  csplat_member *m = NULL;

  if (!f || !p || !st) goto exit;

  ms = st->members;
  if (!ms) goto exit;

  fputs("  /*\n   *  getters and setters for structure members\n   */\n\n", f);

  for (i = 0; i < ms->n; i++)
  {
    m = ms->member[i];
    emit_header_getter_prototype(f, p, st, m);
    emit_header_setter_prototype(f, p, st, m);
    fputc('\n', f);
  }

exit:
  return;
}

static void emit_header_getter_prototype(FILE *f,
                                         csplat_project *p,
                                         csplat_struct *st,
                                         csplat_member *m)
{
  csplat_options *opts = NULL;
  char *ptr_str = NULL;
  char *arr_str = NULL;
  char num_str[25];
  char *tn;
  int i;

  if (!f || !p || !st || !m) goto exit;

    /* there should be no members w/o name at this point, but just in case */
  if (!m->name) goto exit;

  tn = type_name(p, st);
  if (!tn) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  memset(num_str, 0, 25);

  if (m->n_pointers)
  {
    for (i = 0; i < m->n_pointers; i++)
      ptr_str = csplat_strapp(ptr_str, "*");

    if (m->arrays && m->arrays->n)
    {    
      for (i = 1; i < m->arrays->n; i++) 
      {    
        arr_str = csplat_strapp(arr_str, "[");
        sprintf(num_str, "%d", m->arrays->array[i]->size);
        arr_str = csplat_strapp(arr_str, num_str);
        arr_str = csplat_strapp(arr_str, "]");
      }    
    }    
  }
  else if (m->arrays)
  {
    for (i = 1; i < m->arrays->n; i++) 
    {    
      arr_str = csplat_strapp(arr_str, "[");
      sprintf(num_str, "%d", m->arrays->array[i]->size);
      arr_str = csplat_strapp(arr_str, num_str);
      arr_str = csplat_strapp(arr_str, "]");
    }    
  }

  switch (m->source)
  {
    default:
      break;
  }
  if (m->source == csplat_source_type_project)
  {
    fprintf(f,
            "%s_%s %s%s_get_%s(%s *st);\n",
            csplat_options_get_proj_name(opts),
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
                "%s %s(*%s_get_%s(%s *st))%s;\n",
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
                "%s %s*%s_get_%s(%s *st);\n",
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
              "%s %s%s_get_%s(%s *st);\n",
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
                                         csplat_project *p,
                                         csplat_struct *st,
                                         csplat_member *m)
{
  csplat_options *opts = NULL;
  char *tn;
  char *ptr_str = NULL;
  char *arr_str = NULL;
  char num_str[25];
  int i;

  if (!f || !p || !st || !m) goto exit;

  tn = type_name(p, st);
  if (!tn) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  memset(num_str, 0, 25);

  if (m->arrays && m->arrays->n)
  {
    for (i = 1; i < m->arrays->n; i++)
    {
      arr_str = csplat_strapp(arr_str, "[");
      sprintf(num_str, "%d", m->arrays->array[i]->size);
      arr_str = csplat_strapp(arr_str, num_str);
      arr_str = csplat_strapp(arr_str, "]");
    }
  }

  if (m->n_pointers)
  {
    for (i = 0; i < m->n_pointers; i++)
      ptr_str = csplat_strapp(ptr_str, "*");
  }

  if (m->source == csplat_source_type_project)
  {
    fprintf(f,
            "void %s_set_%s(%s *st, %s_%s %s%s);\n",
            tn,
            m->name,
            tn,
            csplat_options_get_proj_name(opts),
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
                "void %s_set_%s(%s *st, %s %s(*%s)%s);\n",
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
                "void %s_set_%s(%s *st, %s %s*%s);\n",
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
              "void %s_set_%s(%s *st, %s %s%s);\n",
              tn,
              m->name,
              tn,
              m->type_name,
              ptr_str ? ptr_str : "",
              m->name);
    }
  }

exit:
  if (arr_str) free(arr_str);
  if (ptr_str) free(ptr_str);

  return;
}

static void emit_header_register_prototypes(FILE *f,
                                            csplat_project *p,
                                            csplat_struct *st)
{
  csplat_options *opts = NULL;
  char *tn = NULL;
  csplat_members *ms;
  csplat_member *m;
  int i;
  int j;
  char *ptr_str = NULL;
  char *arr_str = NULL;
  char num_str[25];

  if (!f || !p || !st) goto exit;

  tn = type_name(p, st);
  if (!tn) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  memset(num_str, 0, 25);

    /*
     *  basic callback register functions
     */

  fprintf(f, "void %s_register_new_callback(void (*cb)(%s *st));\n", tn, tn);
  fprintf(f, "void %s_register_dup_callback(void (*cb)(%s *st));\n", tn, tn);
  fprintf(f, "void %s_register_free_callback(void (*cb)(%s *st));\n", tn, tn);

    /*
     *  member callback register functions
     */

  ms = st->members;
  if (ms)
  {
    for (i = 0; i < ms->n; i++)
    {
      m = ms->member[i];
      if (!m) continue;

      ptr_str = NULL;
      arr_str = NULL;

      if (m->arrays && m->arrays->n)
      {
        for (j = 1; j < m->arrays->n; j++)
        {
          arr_str = csplat_strapp(arr_str, "[");
          sprintf(num_str, "%d", m->arrays->array[j]->size);
          arr_str = csplat_strapp(arr_str, num_str);
          arr_str = csplat_strapp(arr_str, "]");
        }
      }

      if (m->n_pointers)
      {
        for (j = 0; j < m->n_pointers; j++)
          ptr_str = csplat_strapp(ptr_str, "*");
      }

      if (m->source == csplat_source_type_project)
      {
        fprintf(f,
                "void %s_register_set_%s_callback"
                "(void (*cb)(%s *st, %s_%s %s%s));\n",
                tn,
                m->name,
                tn,
                csplat_options_get_proj_name(opts),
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
                    "void %s_register_set_%s_callback"
                    "(void (*cb)(%s *st, %s %s(*%s)%s));\n",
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
                    "void %s_register_set_%s_callback"
                    "(void (*cb)(%s *st, %s *%s));\n",
                    tn,
                    m->name,
                    tn,
                    m->type_name,
                    m->name);
          }
        }
        else
        {
          fprintf(f,
                  "void %s_register_set_%s_callback"
                  "(void (*cb)(%s *st, %s %s%s));\n",
                  tn,
                  m->name,
                  tn,
                  m->type_name,
                  ptr_str ? ptr_str : "",
                  m->name);
        }
      }

      if (ptr_str) free(ptr_str);
      if (arr_str) free(arr_str);
    }
  }

  fprintf(f, "\n");

exit:
  if (tn) free(tn);

  return;
}

static void emit_source_annotation(FILE *f, csplat_project *p, csplat_struct *st)
{
  csplat_options *opts;
  char *file_name = NULL;

  if (!f || !p || !st) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  file_name = make_file_name(p, st, file_type_source);

  switch (csplat_options_get_annotation_type(opts))
  {
    case csplat_annotation_type_doxygen:

      if (!file_name) break;

      fprintf(f, "/**\n");
      fprintf(f, " *  @file %s\n", file_name);
      fprintf(f, " *\n");
      fprintf(f, " *  @brief module providing struct <i>%s_%s</i> and "
                 "functions to create,\n"
                 " *  maintain, and destroy said struct.\n",
                 csplat_options_get_proj_name(opts),
                 st->name);
      fprintf(f, " *\n");
      fprintf(f, " *  This file was generated by csplat %s\n", VERSION);
      fprintf(f, " */\n");
      fprintf(f, "\n");

      break;

    case csplat_annotation_type_none:

    case csplat_annotation_type_plain:
    default:

      fprintf(f, "/*\n");
      fprintf(f, " *  %s\n", file_name);
      fprintf(f, " *\n");
      fprintf(f, " *  module providing struct <i>%s_%s</i> and functions to "
                 "create,\n"
                 " *  maintain, and destroy said struct.\n",
                 csplat_options_get_proj_name(opts),
                 st->name);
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

static void emit_source_includes(FILE *f, csplat_project *p, csplat_struct *st)
{
  csplat_includes *incls;
  csplat_include *incl;
  char *hn = NULL;
  int i;

  if (!f || !p || !st) goto exit;

  incls = p->includes;
  if (!incls) goto exit;

  hn = make_file_name(p, st, file_type_header);

    /* emit system includes first */
  for (i = 0; i < incls->n; i++)
  {
    incl = incls->include[i];
    switch (incl->type)
    {
      case csplat_include_type_system:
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
      case csplat_include_type_local:
        fprintf(f, "#include \"%s\"\n", incl->path);
        break;
      default: break;
    }
  }

    /* struct specific include */
  fprintf(f, "#include \"%s\"\n", hn);

  if (i) fprintf(f, "\n");

exit:
  if (hn) free(hn);

  return;
}

static void emit_source_globals(FILE *f, csplat_project *p, csplat_struct *st)
{
  csplat_options *opts = NULL;
  char *tn = NULL;
  csplat_members *ms;
  csplat_member *m;
  char *ptr_str = NULL;
  char *arr_str = NULL;
  char num_str[25];
  int i;
  int j;

  if (!f || !p || !st) goto exit;

  tn = type_name(p, st);
  if (!tn) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  memset(num_str, 0, 25);

  fprintf(f, "  /*\n");
  fprintf(f, "   *  globals\n");
  fprintf(f, "   */\n");
  fprintf(f, "\n");

  fprintf(f, "void (*%s_new_cb)(%s *st) = NULL;\n", tn, tn);
  fprintf(f, "void (*%s_dup_cb)(%s *st) = NULL;\n", tn, tn);
  fprintf(f, "void (*%s_free_cb)(%s *st) = NULL;\n", tn, tn);

  ms = st->members;

  for (i = 0; ms && (i < ms->n); i++)
  {
    m = ms->member[i];
    if (!m) continue;

    ptr_str = NULL;
    arr_str = NULL;

    if (m->arrays && m->arrays->n)
    {
      for (j = 1; j < m->arrays->n; j++)
      {
        arr_str = csplat_strapp(arr_str, "[");
        sprintf(num_str, "%d", m->arrays->array[j]->size);
        arr_str = csplat_strapp(arr_str, num_str);
        arr_str = csplat_strapp(arr_str, "]");
      }
    }

    if (m->n_pointers)
    {
      for (j = 0; j < m->n_pointers; j++)
        ptr_str = csplat_strapp(ptr_str, "*");
    }

    if (m->source == csplat_source_type_project)
    {
      fprintf(f,
              "void (*%s_set_%s_cb)(%s *st, %s_%s %s%s);\n",
              tn,
              m->name,
              tn,
              csplat_options_get_proj_name(opts),
              m->type_name,
              ptr_str,
              m->name);
    }
    else
    {
      if (m->arrays && m->arrays->n)
      {
        if (arr_str)
        {
          fprintf(f,
                  "void (*%s_set_%s_cb)(%s *st, %s %s(*%s)%s);\n",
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
                  "void (*%s_set_%s_cb)(%s *st, %s *%s);\n",
                  tn,
                  m->name,
                  tn,
                  m->type_name,
                  m->name);
        }
      }
      else
      {
        fprintf(f,
                "void (*%s_set_%s_cb)(%s *st, %s %s%s);\n",
                tn,
                m->name,
                tn,
                m->type_name,
                ptr_str ? ptr_str : "",
                m->name);
      }
    }

    if (ptr_str) free(ptr_str);
    if (arr_str) free(arr_str);
  }

  fprintf(f, "\n");

exit:
  if (tn) free(tn);

  return;
}

static void emit_source_functions(FILE *f, csplat_project *p, csplat_struct *st)
{
  if (!f || !p || !st) goto exit;

  emit_source_basic_functions(f, p, st);
  emit_source_getters_and_setters(f, p, st);
  emit_source_register_functions(f, p, st);

exit:
  return;
}

static void emit_source_basic_functions(FILE *f,
                                        csplat_project *p,
                                        csplat_struct *st)
{
  if (!f || !p || !st) goto exit;

  emit_source_new_function(f, p, st);
  emit_source_dup_function(f, p, st);
  emit_source_free_function(f, p, st);

exit:
  return;
}

static void emit_source_new_function(FILE *f,
                                     csplat_project *p,
                                     csplat_struct *st)
{
  char *tn;
  csplat_options *opts;

  if (!f || !p || !st) goto exit;

  tn = type_name(p, st);
  if (!tn) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  switch (csplat_options_get_annotation_type(opts))
  {
    case csplat_annotation_type_doxygen:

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

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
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
  fprintf(f, "  %s *st;\n", tn);
  fputs("\n", f);
  fprintf(f, "  st = malloc(sizeof(%s));\n", tn);
  fprintf(f, "  if (st) memset(st, 0, sizeof(%s));\n", tn);
  fputs("\n", f);
  fprintf(f, "  if (%s_new_cb) %s_new_cb(st);\n", tn, tn);
  fputs("\n", f);
  fputs("  return st;\n", f);
  fputs("}\n", f);
  fputs("\n", f);

exit:
  if (tn) free(tn);

  return;
}

static void emit_source_dup_function(FILE *f,
                                     csplat_project *p,
                                     csplat_struct *st)
{
  char *tn = NULL;
  char *mtn = NULL;
  csplat_options *opts;
  csplat_member *m;
  bool did_member_dup = false;
  int i;
  int j;
  int max;
  int ndnt;
  char *arr_str = NULL;
  char num_str[25];

  if (!f || !p || !st) goto exit;

  tn = type_name(p, st);
  if (!tn) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  memset(num_str, 0, 25);

  switch (csplat_options_get_annotation_type(opts))
  {
    case csplat_annotation_type_doxygen:

      fprintf(f, "  /**\n");
      fprintf(f, "   *  @brief creates in-depth copy of @p st\n");
      fprintf(f, "   *\n");
      fprintf(f, "   *  @param st - pointer to @a %s\n", tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  @return pointer to @a %s\n", tn);
      fprintf(f, "   */\n");
      fprintf(f, "\n");

      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
    default:

      fprintf(f, "  /*\n");
      fprintf(f, "   *  creates in-depth copy of st\n");
      fprintf(f, "   *\n");
      fprintf(f, "   *  Parameters\n");
      fprintf(f, "   *    st - pointer to @a %s\n", tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  Returns\n");
      fprintf(f, "   *    pointer to @a %s\n", tn);
      fprintf(f, "   */\n");

      break;
  }

  max = 0;

  fprintf(f, "%s *%s_dup(%s *st)\n", tn, tn, tn);
  fputs("{\n", f);
  fprintf(f, "  %s *n_st = NULL;\n", tn);
  fprintf(f, "  int i;\n");
  for (i = 0; st->members && (i < st->members->n); i++)
  {
    for (i = 0; st->members && (i < st->members->n); i++)
    {
      m = st->members->member[i];
      if ((m->source == csplat_source_type_primitive) ||
          (m->source == csplat_source_type_project))
      {
        if (!m->n_pointers && m->arrays && (max < m->arrays->n))
          max = m->arrays->n;
      }
    }
    for (j = 0; j < max; j++) fprintf(f, "  int i%d;\n", j + 1);
  }
  fputs("\n", f);

  fprintf(f, "  if (!st) goto exit;\n");
  fputs("\n", f);

  fprintf(f, "  n_st = %s_new();\n", tn);
  fprintf(f, "  if (!n_st) goto exit;\n");
  fputs("\n", f);

  fprintf(f, "  memcpy(n_st, st, sizeof(%s));\n", tn);
  fputs("\n", f);
    
  for (i = 0; st->members && (i < st->members->n); i++)
  {
    m = st->members->member[i];

    switch (m->source)
    {
      case csplat_source_type_primitive:

        if (m->arrays && m->arrays->n)
        {
          if (m->n_pointers)
            fprintf(f, "  n_st->%s = st->%s;\n", m->name, m->name);
          else
          {
            arr_str = NULL;

            ndnt = 1;

            for (j = 0; j < m->arrays->n; j++)
            {
              arr_str = csplat_strapp(arr_str, "[i");
              sprintf(num_str, "%d", j + 1);
              arr_str = csplat_strapp(arr_str, num_str);
              arr_str = csplat_strapp(arr_str, "]");

              indent(f, ndnt);
              fprintf(f,
                      "for (i%d = 0; i%d < %d; i%d++)\n",
                      j + 1,
                      j + 1,
                      m->arrays->array[j]->size,
                      j + 1);

              indent(f, ndnt);
              fprintf(f, "{\n");

              ++ndnt;
            }

            indent(f, ndnt);
            fprintf(f,
                    "n_st->%s%s = st->%s%s;\n",
                    m->name,
                    arr_str,
                    m->name,
                    arr_str);

            --ndnt;

            for (j = 0; j < m->arrays->n; j++)
            {
              indent(f, ndnt);
              fprintf(f, "}\n");

              --ndnt;
            }

            if (arr_str) free(arr_str);
            arr_str = NULL;
          }
        }
        else if (m->n_pointers == 1)
        {
          if (!strcmp(m->type_name, "char"))
            fprintf(f,
                    "  if (st->%s) n_st->%s = strdup(st->%s);\n",
                    m->name,
                    m->name,
                    m->name);
          else
            fprintf(f, "  n_st->%s = st->%s;\n", m->name, m->name);
        }
        else
          fprintf(f, "  n_st->%s = st->%s;\n", m->name, m->name);

        did_member_dup = true;

        break;

      case csplat_source_type_external:
        fprintf(f, "  n_st->%s = st->%s;\n", m->name, m->name);

        did_member_dup = true;

        break;

      case csplat_source_type_project:

        mtn = member_type_name(p, m);
        if (!mtn) break;

        if (m->arrays && m->arrays->n)
        {
          if (m->n_pointers == 1)
          {
            fprintf(f,
                    "  for (i%d = 0; i%d < %d; i%d++)\n",
                    j + 1,
                    j + 1,
                    m->arrays->array[j]->size,
                    j + 1);
            fprintf(f,
                    "    n_st->%s = %s_dup(st->%s);\n",
                    m->name,
                    mtn,
                    m->name);
          }
          else if (m->n_pointers)
            fprintf(f, "  n_st->%s = st->%s;\n", m->name, m->name);
          else
          {
            arr_str = NULL;

            ndnt = 1;

            for (j = 0; j < m->arrays->n; j++)
            {
              arr_str = csplat_strapp(arr_str, "[i");
              sprintf(num_str, "%d", j + 1);
              arr_str = csplat_strapp(arr_str, num_str);
              arr_str = csplat_strapp(arr_str, "]");

              indent(f, ndnt);
              fprintf(f,
                      "for (i%d = 0; i%d < %d; i%d++)\n",
                      j + 1,
                      j + 1,
                      m->arrays->array[j]->size,
                      j + 1);

              indent(f, ndnt);
              fprintf(f, "{\n");

              ++ndnt;
            }

            indent(f, ndnt);
            fprintf(f,
                    "n_st->%s%s = st->%s%s;\n",
                    m->name,
                    arr_str,
                    m->name,
                    arr_str);

            --ndnt;

            for (j = 0; j < m->arrays->n; j++)
            {
              indent(f, ndnt);
              fprintf(f, "}\n");

              --ndnt;
            }

            if (arr_str) free(arr_str);
            arr_str = NULL;
          }
        }
        else if (m->n_pointers == 1)
        {
          fprintf(f,
                  "  n_st->%s = %s_dup(st->%s);\n",
                  m->name,
                  mtn,
                  m->name);
        }
        else
          fprintf(f, "  n_st->%s = st->%s;\n", m->name, m->name);

        did_member_dup = true;


        break;

      case csplat_source_type_TBD:
      default:
        break;
    }
  }

  if (did_member_dup) fputs("\n", f);

  fputs("exit:\n", f);
  fputs("  return n_st;\n", f);

  fputs("}\n", f);
  fputs("\n", f);

exit:
  if (tn) free(tn);
  if (mtn) free(mtn);

  return;
}

static void emit_source_free_function(FILE *f,
                                      csplat_project *p,
                                      csplat_struct *st)
{
  char *tn = NULL;
  char *mtn = NULL;
  csplat_options *opts;
  csplat_member *m;
  bool did_member_free = false;
  int i;

  if (!f || !p || !st) goto exit;

  tn = type_name(p, st);
  if (!tn) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  switch (csplat_options_get_annotation_type(opts))
  {
    case csplat_annotation_type_doxygen:

      fprintf(f, "  /**\n");
      fprintf(f, "   *  @brief frees all memory allocated to @p st\n");
      fprintf(f, "   *\n");
      fprintf(f, "   *  @param st - pointer to @a %s\n", tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  @par Returns\n");
      fprintf(f, "   *    Nothing.\n");
      fprintf(f, "   */\n");
      fprintf(f, "\n");

      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
    default:

      fprintf(f, "  /*\n");
      fprintf(f, "   *  frees all memory allocated to st\n");
      fprintf(f, "   *\n");
      fprintf(f, "   *  Parameters\n");
      fprintf(f, "   *    st - pointer to %s\n", tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  Returns\n");
      fprintf(f, "   *    Nothing.\n");
      fprintf(f, "   */\n");
      fprintf(f, "\n");

      break;
  }

  fprintf(f, "void %s_free(%s *st)\n", tn, tn);
  fputs("{\n", f);
  fprintf(f, "  int i;\n");
  fputs("\n", f);
  fprintf(f, "  if (!st) return;\n");
  fputs("\n", f);
    
  for (i = 0; st->members && (i < st->members->n); i++)
  {
    m = st->members->member[i];

    switch (m->source)
    {
      case csplat_source_type_primitive:
        break;

      case csplat_source_type_external:
        break;

      case csplat_source_type_project:

        if (m->arrays && m->arrays->n) break;
        if (m->n_pointers != 1) break;
        mtn = member_type_name(p, m);
        if (!mtn) break;
        fprintf(f,
                "  if (st->%s) %s_free(st->%s);\n",
                m->name,
                mtn,
                m->name);
        did_member_free = true;

        break;

      case csplat_source_type_TBD:
      default:
        break;
    }
  }

  if (did_member_free) fputs("\n", f);

  fprintf(f, "  if (%s_free_cb) %s_free_cb(st);\n", tn, tn);
  fputs("\n", f);

  fprintf(f, "  free(st);\n");
  fputs("}\n", f);
  fputs("\n", f);

exit:
  if (tn) free(tn);
  if (mtn) free(mtn);

  return;
}

static void emit_source_getters_and_setters(FILE *f,
                                            csplat_project *p,
                                            csplat_struct *st)
{
  csplat_members *ms;
  csplat_member *m;
  int i;

  if (!f || !p || !st) goto exit;

  ms = st->members;
  if (!ms) goto exit;

  for (i = 0; i < ms->n; i++)
  {
    m = ms->member[i];
    if (!m) continue;
    emit_source_getter_function(f, p, st, m);
    emit_source_setter_function(f, p, st, m);
  }

exit:
  return;
}

static void emit_source_getter_function(FILE *f,
                                        csplat_project *p,
                                        csplat_struct *st,
                                        csplat_member *m)
{
  char *tn = NULL;
  char *ptr_str = NULL;
  char *arr_str = NULL;
  char num_str[25];
  csplat_options *opts;
  int i;

  if (!f || !p || !st || !m) goto exit;

  tn = type_name(p, st);
  if (!tn) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  memset(num_str, 0, 25);

  switch (csplat_options_get_annotation_type(opts))
  {
    case csplat_annotation_type_doxygen:

      fprintf(f, "  /**\n");
      fprintf(f, "   *  @brief returns %s from @p st\n", m->name);
      fprintf(f, "   *\n");
      fprintf(f, "   *  @param st - pointer to @a %s\n", tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  @return value of @a %s\n", m->name);
      fprintf(f, "   */\n");
      fprintf(f, "\n");

      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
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
      arr_str = csplat_strapp(arr_str, "[");
      sprintf(num_str, "%d", m->arrays->array[i]->size);
      arr_str = csplat_strapp(arr_str, num_str);
      arr_str = csplat_strapp(arr_str, "]");
    }

    for (i = 1; i < m->n_pointers; i++)
      ptr_str = csplat_strapp(ptr_str, "*");
  }
  else if (m->n_pointers)
  {
    for (i = 0; i < m->n_pointers; i++)
      ptr_str = csplat_strapp(ptr_str, "*");
  }

  if (m->source == csplat_source_type_project)
  {
    fprintf(f,
            "%s_%s %s%s_get_%s(%s *st)\n",
            csplat_options_get_proj_name(opts),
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
                "%s %s(*%s_get_%s(%s *st))%s\n",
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
                "%s %s*%s_get_%s(%s *st)\n",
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
              "%s %s%s_get_%s(%s *st)\n",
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
    if (m->source == csplat_source_type_project)
    {
      fprintf(f,
              "  return st ? (%s_%s %s)st->%s : NULL;\n",
              csplat_options_get_proj_name(opts),
              m->type_name,
              ptr_str,
              m->name);
    }
    else
      fprintf(f,
              "  return st ? (%s %s)st->%s : NULL;\n",
              m->type_name,
              ptr_str,
              m->name);
  }
  else
    fprintf(f, "  return st->%s;\n", m->name);
    
  fputs("}\n", f);
  fputs("\n", f);

exit:
  if (tn) free(tn);
  if (ptr_str) free(ptr_str);
  if (arr_str) free(arr_str);

  return;
}

static void emit_source_setter_function(FILE *f,
                                        csplat_project *p,
                                        csplat_struct *st,
                                        csplat_member *m)
{
  char *tn = NULL;
  char *mtn = NULL;
  char *ptr_str = NULL;
  char *arr_str = NULL;
  char num_str[25];
  csplat_options *opts;
  int i;
  int ndnt;

  if (!f || !p || !st || !m) goto exit;

  tn = type_name(p, st);
  if (!tn) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  memset(num_str, 0, 25);

  switch (csplat_options_get_annotation_type(opts))
  {
    case csplat_annotation_type_doxygen:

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

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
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
      arr_str = csplat_strapp(arr_str, "[");
      sprintf(num_str, "%d", m->arrays->array[i]->size);
      arr_str = csplat_strapp(arr_str, num_str);
      arr_str = csplat_strapp(arr_str, "]");
    }
  }

  if (m->n_pointers)
  {
    for (i = 0; i < m->n_pointers; i++)
      ptr_str = csplat_strapp(ptr_str, "*");
  }

  if (m->source == csplat_source_type_project)
  {
    fprintf(f,
            "void %s_set_%s(%s *st, %s_%s %s%s)\n",
            tn,
            m->name,
            tn,
            csplat_options_get_proj_name(opts),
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
                "void %s_set_%s(%s *st, %s %s(*%s)%s)\n",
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
                "void %s_set_%s(%s *st, %s %s*%s)\n",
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
              "void %s_set_%s(%s *st, %s %s%s)\n",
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

  fprintf(f, "  if (!st) return;\n");
  fputs("\n", f);

  fprintf(f, "  if (%s_set_%s_cb)\n", tn, m->name);
  fprintf(f, "    %s_set_%s_cb(st, %s);\n", tn, m->name, m->name);

  fputs("  else\n", f);

  if (m->arrays)
  {
    if (m->n_pointers)
      fprintf(f, "  st->%s = %s;\n", m->name, m->name);
    else
    {
      fprintf(f, "  {\n");

      fprintf(f, "    if (!%s) return;\n", m->name);

      fputc('\n', f);

      ndnt = 3;

      for (i = 0; i < m->arrays->n; i++)
      {
        arr_str = csplat_strapp(arr_str, "[i");
        sprintf(num_str, "%d", i + 1);
        arr_str = csplat_strapp(arr_str, num_str);
        arr_str = csplat_strapp(arr_str, "]");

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
              "st->%s%s = %s%s;\n",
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

      fprintf(f, "  }\n");
    }
  }
  else if ((m->n_pointers == 1) && !m->arrays)
  {
    switch (m->source)
    {
      case csplat_source_type_primitive:
        if (!strcmp(m->type_name, "char"))
        {
          fputs("  {\n", f);
          fprintf(f, "    if (st->%s) free(st->%s);\n", m->name, m->name);
          fprintf(f, "    st->%s = NULL;\n", m->name);
          fprintf(f,
                  "    if (%s) st->%s = strdup(%s);\n",
                  m->name,
                  m->name,
                  m->name);
          fputs("  }\n", f);
        }
        else
        {
          fprintf(f, "    st->%s = %s;\n", m->name, m->name);
        }
        break;

      case csplat_source_type_project:

        mtn = member_type_name(p, m);
        if (!mtn) break;

        fputs("  {\n", f);
        fprintf(f,
                "    if (st->%s) %s_free(st->%s);\n",
                m->name,
                mtn,
                m->name);
        fprintf(f, "    st->%s = NULL;\n", m->name);
        fprintf(f,
                "    if (%s) st->%s = %s_dup(%s);\n",
                m->name,
                m->name,
                mtn,
                m->name);
        fputs("  }\n", f);

        break;

      case csplat_source_type_external:
      default:
        break;
    }
  }
  else if (m->n_pointers)
    fprintf(f, "    st->%s = %s;\n", m->name, m->name);
  else
    fprintf(f, "    st->%s = %s;\n", m->name, m->name);

  fputs("}\n", f);
  fputs("\n", f);

exit:
  if (tn) free(tn);
  if (mtn) free(mtn);
  if (ptr_str) free(ptr_str);

  return;
}

static void emit_source_register_functions(FILE *f,
                                           csplat_project *p,
                                           csplat_struct *st)
{
  csplat_members *ms;
  csplat_member *m;
  int i;

  if (!f || !p || !st) goto exit;

  emit_source_register_new_function(f, p, st);
  emit_source_register_dup_function(f, p, st);
  emit_source_register_free_function(f, p, st);

  ms = st->members;
  for (i = 0; ms && (i < ms->n); i++)
  {
    m = ms->member[i];
    if (!m) continue;
    emit_source_register_member_set_function(f, p, st, m);
  }

exit:
  return;
}

static void emit_source_register_new_function(FILE *f,
                                              csplat_project *p,
                                              csplat_struct *st)
{
  char *tn = NULL;
  csplat_options *opts;

  if (!f || !p || !st) goto exit;

  tn = type_name(p, st);
  if (!tn) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  switch (csplat_options_get_annotation_type(opts))
  {
    case csplat_annotation_type_doxygen:

      fprintf(f, "  /**\n");
      fprintf(f,
              "   *  @brief registers callback for @a %s_new() function\n",
              tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  callback function provides user enhancements"
                 " to the allocation\n");
      fprintf(f, "   *  and/or initialization of a newly created @a %s"
                 " st\n", tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  @param cb - callback function pointer\n");
      fprintf(f, "   *\n");
      fprintf(f, "   *  @par Returns\n");
      fprintf(f, "   *    Nothing.\n");
      fprintf(f, "   */\n");
      fprintf(f, "\n");

      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
    default:

      fprintf(f, "  /*\n");
      fprintf(f,
              "   *  registers callback for %s_new() function\n",
              tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  callback function provides user enhancements"
                 " to the allocation\n");
      fprintf(f, "   *  and/or initialization of a newly created @a %s"
                 " st\n", tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  Parameters\n");
      fprintf(f, "   *    cb - callback function pointer\n");
      fprintf(f, "   *\n");
      fprintf(f, "   *  Returns\n");
      fprintf(f, "   *    Nothing.\n");
      fprintf(f, "   */\n");
      fprintf(f, "\n");

      break;
  }

  fprintf(f, "void %s_register_new_callback(void (*cb)(%s *st))\n", tn, tn);
  fprintf(f, "{\n");
  fprintf(f, "  %s_new_cb = cb;\n", tn);
  fprintf(f, "}\n");
  fprintf(f, "\n");

exit:
  if (tn) free(tn);

  return;
}

static void emit_source_register_dup_function(FILE *f,
                                              csplat_project *p,
                                              csplat_struct *st)
{
  char *tn = NULL;
  csplat_options *opts;

  if (!f || !p || !st) goto exit;

  tn = type_name(p, st);
  if (!tn) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  switch (csplat_options_get_annotation_type(opts))
  {
    case csplat_annotation_type_doxygen:

      fprintf(f, "  /**\n");
      fprintf(f,
              "   *  @brief registers callback for @a %s_dup() function\n",
              tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  callback function provides user enhancements"
                 " to the duplication\n");
      fprintf(f, "   *  of @a %s st\n", tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  @param cb - callback function pointer\n");
      fprintf(f, "   *\n");
      fprintf(f, "   *  @par Returns\n");
      fprintf(f, "   *    Nothing.\n");
      fprintf(f, "   */\n");
      fprintf(f, "\n");

      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
    default:

      fprintf(f, "  /*\n");
      fprintf(f,
              "   *  registers callback for %s_dup() function\n",
              tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  callback function provides user enhancements"
                 " to the duplication\n");
      fprintf(f, "   *  of @a %s st\n", tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  Parameters\n");
      fprintf(f, "   *    cb - callback function pointer\n");
      fprintf(f, "   *\n");
      fprintf(f, "   *  Returns\n");
      fprintf(f, "   *    Nothing.\n");
      fprintf(f, "   */\n");
      fprintf(f, "\n");

      break;
  }

  fprintf(f, "void %s_register_dup_callback(void (*cb)(%s *st))\n", tn, tn);
  fprintf(f, "{\n");
  fprintf(f, "  %s_dup_cb = cb;\n", tn);
  fprintf(f, "}\n");
  fprintf(f, "\n");

exit:
  if (tn) free(tn);

  return;
}

static void emit_source_register_free_function(FILE *f,
                                               csplat_project *p,
                                               csplat_struct *st)
{
  char *tn = NULL;
  csplat_options *opts;

  if (!f || !p || !st) goto exit;

  tn = type_name(p, st);
  if (!tn) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  switch (csplat_options_get_annotation_type(opts))
  {
    case csplat_annotation_type_doxygen:

      fprintf(f, "  /**\n");
      fprintf(f,
              "   *  @brief registers callback for @a %s_free() function\n",
              tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  callback function provides user enhancements"
                 " to the freeing of memory\n");
      fprintf(f, "   *  allocated to @a %s st\n", tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  @param cb - callback function pointer\n");
      fprintf(f, "   *\n");
      fprintf(f, "   *  @par Returns\n");
      fprintf(f, "   *    Nothing.\n");
      fprintf(f, "   */\n");
      fprintf(f, "\n");

      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
    default:

      fprintf(f, "  /*\n");
      fprintf(f,
              "   *  registers callback for %s_free() function\n",
              tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  callback function provides user enhancements"
                 " to the freeing of memory\n");
      fprintf(f, "   *  allocated to @a %s st\n", tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  Parameters\n");
      fprintf(f, "   *    cb - callback function pointer\n");
      fprintf(f, "   *\n");
      fprintf(f, "   *  Returns\n");
      fprintf(f, "   *    Nothing.\n");
      fprintf(f, "   */\n");
      fprintf(f, "\n");

      break;
  }

  fprintf(f, "void %s_register_free_callback(void (*cb)(%s *st))\n", tn, tn);
  fprintf(f, "{\n");
  fprintf(f, "  %s_free_cb = cb;\n", tn);
  fprintf(f, "}\n");
  fprintf(f, "\n");

exit:
  if (tn) free(tn);

  return;
}

static void emit_source_register_member_set_function(FILE *f,
                                                     csplat_project *p,
                                                     csplat_struct *st,
                                                     csplat_member *m)
{
  char *tn = NULL;
  csplat_options *opts;
  char *ptr_str = NULL;
  char *arr_str = NULL;
  char num_str[25];
  int i;

  if (!f || !p || !st || !m) goto exit;

  tn = type_name(p, st);
  if (!tn) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  memset(num_str, 0, 25);

  switch (csplat_options_get_annotation_type(opts))
  {
    case csplat_annotation_type_doxygen:

      fprintf(f, "  /**\n");
      fprintf(f,
              "   *  @brief registers callback for @a %s_set_%s() function\n",
              tn,
              m->name);
      fprintf(f, "   *\n");
      fprintf(f,
              "   *  callback function provides user enhancements"
              " for setting the value of %s in @a %s\n",
              m->name,
              tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  @param cb - callback function pointer\n");
      fprintf(f, "   *\n");
      fprintf(f, "   *  @par Returns\n");
      fprintf(f, "   *    Nothing.\n");
      fprintf(f, "   */\n");
      fprintf(f, "\n");

      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
    default:

      fprintf(f, "  /*\n");
      fprintf(f,
              "   *  registers callback for %s_set_%s() function\n",
              tn,
              m->name);
      fprintf(f, "   *\n");
      fprintf(f,
              "   *  callback function provides user enhancements"
              " for setting the value of %s in %s\n",
              m->name,
              tn);
      fprintf(f, "   *  Parameters\n");
      fprintf(f, "   *    cb - callback function pointer\n");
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
      arr_str = csplat_strapp(arr_str, "[");
      sprintf(num_str, "%d", m->arrays->array[i]->size);
      arr_str = csplat_strapp(arr_str, num_str);
      arr_str = csplat_strapp(arr_str, "]");
    }
  }

  if (m->n_pointers)
  {
    for (i = 0; i < m->n_pointers; i++)
      ptr_str = csplat_strapp(ptr_str, "*");
  }

  if (m->source == csplat_source_type_project)
  {
    fprintf(f,
            "void %s_register_set_%s_callback"
            "(void (*cb)(%s *st, %s_%s %s%s))\n",
            tn,
            m->name,
            tn,
            csplat_options_get_proj_name(opts),
            m->type_name,
            ptr_str ? ptr_str : "",
            m->name);
    fprintf(f, "{\n");
    fprintf(f, "  %s_set_%s_cb = cb;\n", tn, m->name);
    fprintf(f, "}\n");
    fprintf(f, "\n");
  }
  else
  {
    if (m->arrays && m->arrays->n)
    {
      if (arr_str)
      {
        fprintf(f,
                "void %s_register_set_%s_callback"
                "(void (*cb)(%s *st, %s %s(*%s)%s))\n",
                tn,
                m->name,
                tn,
                m->type_name,
                ptr_str ? ptr_str : "",
                m->name,
                arr_str);
        fprintf(f, "{\n");
        fprintf(f, "  %s_set_%s_cb = cb;\n", tn, m->name);
        fprintf(f, "}\n");
        fprintf(f, "\n");
      }
      else
      {
        fprintf(f,
                "void %s_register_set_%s_callback"
                "(void (*cb)(%s *st, %s *%s))\n",
                tn,
                m->name,
                tn,
                m->type_name,
                m->name);
        fprintf(f, "{\n");
        fprintf(f, "  %s_set_%s_cb = cb;\n", tn, m->name);
        fprintf(f, "}\n");
        fprintf(f, "\n");
      }
    }
    else
    {
      fprintf(f,
              "void %s_register_set_%s_callback"
              "(void (*cb)(%s *st, %s %s%s))\n",
              tn,
              m->name,
              tn,
              m->type_name,
              ptr_str ? ptr_str : "",
              m->name);
      fprintf(f, "{\n");
      fprintf(f, "  %s_set_%s_cb = cb;\n", tn, m->name);
      fprintf(f, "}\n");
      fprintf(f, "\n");
    }
  }

exit:
  if (tn) free(tn);
  if (ptr_str) free(ptr_str);

  return;
}

static char *make_file_name(csplat_project *p, csplat_struct *st, file_type ft)
{
  char *file_name = NULL;
  csplat_options *opts;

  if (!p || !st) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  file_name = csplat_strapp(file_name, csplat_options_get_proj_name(opts));
  file_name = csplat_strapp(file_name, "-");
  file_name = csplat_strapp(file_name, st->name);
  switch (ft)
  {
    case file_type_header: file_name = csplat_strapp(file_name, ".h"); break;
    case file_type_source: file_name = csplat_strapp(file_name, ".c"); break;
  }

exit:
  return file_name;
}

static bool has_stdbool(csplat_struct *st)
{
  bool has_one = false;
  csplat_members *ms;
  csplat_member *m;
  int i;

  if (!st) goto exit;

  ms = st->members;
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

static bool has_stdint(csplat_struct *st)
{
  bool has_one = false;
  csplat_members *ms;
  csplat_member *m;
  int i;

  if (!st) goto exit;

  ms = st->members;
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

