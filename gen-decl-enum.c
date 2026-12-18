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
 *  @file gen-decl-enum.c
 *
 *  @brief generate API functions for an enum declaration
 */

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
#include "gen-decl-enum.h"

  /**
   *  @brief identifies type of file to generate
   */

typedef enum
{
  file_type_header,  /**<  header file generation  */
  file_type_source   /**<  source file generation  */
} file_type;

  /*
   *  module specific function prototyes
   */

static char *header_name(csplat_project *p, csplat_enum *en);
static char *type_name(csplat_project *p, csplat_enum *en);

static void header(csplat_project *p, csplat_enum *en);
static void source(csplat_project *p, csplat_enum *en);

static void emit_header_annotation(FILE *f, csplat_project *p, csplat_enum *en);
static void emit_header_includes(FILE *f, csplat_project *p, csplat_enum *en);
static void emit_header_prototypes(FILE *f, csplat_project *p, csplat_enum *en);
static void emit_header_typedef(FILE *f, csplat_project *p, csplat_enum *en);
static void emit_header_enum(FILE *f, csplat_project *p, csplat_enum *en);
static void emit_header_enumerations(FILE *f, csplat_project *p, csplat_enum *en);
static void emit_header_enumeration(FILE *f,
                                    csplat_project *p,
                                    csplat_enum *en,
                                    csplat_enumeration *m,
                                    bool more);

static void emit_source_annotation(FILE *f, csplat_project *p, csplat_enum *en);
static void emit_source_includes(FILE *f, csplat_project *p, csplat_enum *en);
static void emit_source_functions(FILE *f, csplat_project *p, csplat_enum *en);
static void emit_source_to_string_function(FILE *f,
                                           csplat_project *p,
                                           csplat_enum *en);
static void emit_source_from_string_function(FILE *f,
                                             csplat_project *p,
                                             csplat_enum *en);

static char *make_file_name(csplat_project *p, csplat_enum *en, file_type ft);

  /**
   *  @brief  generates API functions to manage an instance of @p en
   *
   *  @param proj - pointer to @a cspl_project struct
   *  @param st - pointer to @a cspl_enum struct
   *
   *  @return true on error, false on success
   */

bool csplat_generate_declaration_enum(csplat_project *proj, csplat_enum *en)
{
  bool errors = true;

  if (!proj || !en) goto exit;

  header(proj, en);
  source(proj, en);

exit:
  return errors;
}

  /*
   *  module specific functions
   */

static char *header_name(csplat_project *p, csplat_enum *en)
{
  char *hn = NULL;
  csplat_options *opts;
  char *s;

  if (!p || !en) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  hn = csplat_strapp(hn, csplat_options_get_proj_name(opts));
  hn = csplat_strapp(hn, "_");
  hn = csplat_strapp(hn, en->name);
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

static char *type_name(csplat_project *p, csplat_enum *en)
{
  csplat_options *opts;
  char *tn = NULL;

  if (!p || !en) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  tn = csplat_strapp(tn, csplat_options_get_proj_name(opts));
  tn = csplat_strapp(tn, "_");
  tn = csplat_strapp(tn, en->name);
  tn = csplat_strapp(tn, "_type");

exit:
  return tn;
}

static void header(csplat_project *p, csplat_enum *en)
{
  char *out_name = NULL;
  char *tmp;
  csplat_options *opts;
  FILE *outf = NULL;
  char *hn = NULL;

  if (!p || !en) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  tmp = make_file_name(p, en, file_type_header);
  if (!tmp) goto exit;

  out_name = csplat_strapp(out_name, csplat_options_get_output_dir(opts));
  out_name = csplat_strapp(out_name, "/");
  out_name = csplat_strapp(out_name, tmp);
  free(tmp);

  outf = fopen(out_name, "wb");
  if (!outf) goto exit;

  hn = header_name(p, en);

  csplat_copyright_emit(outf, csplat_options_get_copyright(opts));

  csplat_license_emit(outf, csplat_options_get_license_type(opts));

  emit_header_annotation(outf, p, en);

  csplat_header_emit_guard_start(outf, hn);

  emit_header_includes(outf, p, en);

  csplat_header_emit_cpp_compat_start(outf, p);

  emit_header_typedef(outf, p, en);

  emit_header_enum(outf, p, en);

  emit_header_prototypes(outf, p, en);

  csplat_header_emit_cpp_compat_end(outf, p);

  csplat_header_emit_guard_end(outf, hn);

exit:
  if (out_name) free(out_name);
  if (hn) free(hn);
  if (outf) fclose(outf);

  return;
}

static void source(csplat_project *p, csplat_enum *en)
{
  char *out_name = NULL;
  char *tmp;
  csplat_options *opts;
  FILE *outf = NULL;
  char *hn = NULL;

  if (!p || !en) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  tmp = make_file_name(p, en, file_type_source);
  if (!tmp) goto exit;

  out_name = csplat_strapp(out_name, csplat_options_get_output_dir(opts));
  out_name = csplat_strapp(out_name, "/");
  out_name = csplat_strapp(out_name, tmp);
  free(tmp);

  outf = fopen(out_name, "wb");
  if (!outf) goto exit;

  csplat_copyright_emit(outf, csplat_options_get_copyright(opts));

  csplat_license_emit(outf, csplat_options_get_license_type(opts));

  emit_source_annotation(outf, p, en);

  emit_source_includes(outf, p, en);

  emit_source_functions(outf, p, en);

exit:
  if (out_name) free(out_name);
  if (hn) free(hn);
  if (outf) fclose(outf);

  return;
}

static void emit_header_annotation(FILE *f, csplat_project *p, csplat_enum *en)
{
  csplat_options *opts;
  char *file_name = NULL;

  if (!f || !p || !en) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  file_name = make_file_name(p, en, file_type_source);

  switch (csplat_options_get_annotation_type(opts))
  {
    case csplat_annotation_type_doxygen:
      if (!file_name) break;

      fprintf(f, "/**\n");
      fprintf(f, " *  @file %s\n", file_name);
      fprintf(f, " *\n");
      fprintf(f, " *  @brief module providing enum <i>%s_%s_type</i> and "
                 "functions to convert\n"
                 " *  enumerations to and from a string.\n",
                 csplat_options_get_proj_name(opts),
                 en->name);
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
      fprintf(f, " *  module providing enum <i>%s_%s_type</i> and functions to "
                 "convert enumerations\n"
                 " *  to and from a string.\n",
                 csplat_options_get_proj_name(opts),
                 en->name);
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

  /*
   *  for enum headers, then includes are simply the non-project includes
   */

static void emit_header_includes(FILE *f, csplat_project *p, csplat_enum *en)
{
  csplat_includes *incls;
  csplat_include *incl;
  bool did_one = false;
  int i;

  if (!f || !p || !en) goto exit;

  incls = p->includes;
  if (!incls) goto exit;

  for (i = 0; i < incls->n; i++)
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

exit:
  return;
}

static void emit_header_prototypes(FILE *f, csplat_project *p, csplat_enum *en)
{
  csplat_options *opts;
  char *tn;

  if (!f || !p || !en) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  tn = type_name(p, en);
  if (!tn) goto exit;
  
  fprintf(f, "  /*\n");

  fprintf(f, "   *  Utility functions for enum %s\n", tn);

  fprintf(f, "   */\n");

  fprintf(f, "\n");

  fprintf(f, "const char *%s_to_string(%s type);\n", tn, tn);
  fprintf(f, "%s %s_from_string(const char *e_name);\n", tn, tn);

  fprintf(f, "\n");

exit:
  return;
}

static void emit_header_typedef(FILE *f, csplat_project *p, csplat_enum *en)
{
  csplat_options *opts;
  char *tn = NULL;

  if (!f || !p || !en) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  tn = type_name(p, en);
  if (!tn) goto exit;
  
  switch (csplat_options_get_annotation_type(opts))
  {
    case csplat_annotation_type_doxygen:

      fprintf(f, "  /**\n");
      fprintf(f, "   *  typedef enum %s %s\n", tn, tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  @brief create type for enum @a %s\n", tn);
      fprintf(f, "   */\n");
      fprintf(f, "\n");

      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
    default:

      fprintf(f, "  /*\n");
      fprintf(f, "   *  create type for enum %s\n", tn);
      fprintf(f, "   */\n");
      fprintf(f, "\n");

      break;
  }

  fprintf(f, "typedef enum %s %s;\n", tn, tn);

  fputc('\n', f);

exit:
  if (tn) free(tn);

  return;
}

static void emit_header_enum(FILE *f, csplat_project *p, csplat_enum *en)
{
  csplat_options *opts;
  char *tn = NULL;
  int i;

  if (!f || !p || !en) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  tn = type_name(p, en);
  if (!tn) goto exit;
  
  if (en->comment)
  {
    switch (csplat_options_get_annotation_type(opts))
    {
      case csplat_annotation_type_doxygen:
        fprintf(f, "  /**\n");
        fprintf(f, "   *  @enum %s\n", tn);
        fprintf(f, "   *\n");
        fprintf(f, "   *  @brief %s\n", en->comment->line[0]);
        if (en->comment->n_lines > 1) fprintf(f, "   *\n");
        for (i = 1; i < en->comment->n_lines; i++)
          fprintf(f, "   *  %s\n", en->comment->line[i]);
        fprintf(f, "   */\n");
        fprintf(f, "\n");
        break;

      case csplat_annotation_type_none: break;

      case csplat_annotation_type_plain:
      default:
        fprintf(f, "  /*\n");
        fprintf(f, "   *  enum %s\n", tn);
        fprintf(f, "   *\n");
        for (i = 1; i < en->comment->n_lines; i++)
          fprintf(f, "   *  %s\n", en->comment->line[i]);
        fprintf(f, "   */\n");
        fprintf(f, "\n");
        break;
    }
  }

  fprintf(f, "enum %s\n", tn);
  fprintf(f, "{\n");

  emit_header_enumerations(f, p, en);

  fprintf(f, "};\n");

  fputc('\n', f);

exit:
  if (tn) free(tn);

  return;
}

static void emit_header_enumerations(FILE *f, csplat_project *p, csplat_enum *en)
{
  int i;
  csplat_enumerations *es;
  csplat_enumeration *e;

  if (!f || !p || !en) goto exit;

  es = en->enumerations;
  if (!es) goto exit;

  for (i = 0; i < es->n; i++)
  {
    e = es->enumeration[i];
    emit_header_enumeration(f, p, en, e, i < (es->n - 1));
    fprintf(f, "\n");
  }

exit:
  return;
}

static void emit_header_enumeration(FILE *f,
                                    csplat_project *p,
                                    csplat_enum *en,
                                    csplat_enumeration *m,
                                    bool more)
{
  char *tn;
  csplat_options *opts;
  int en_len;
  char *comment = NULL;

  if (!f || !p || !en || !m) goto exit;

  tn = type_name(p, en);
  if (!tn) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  fprintf(f, "  %s_%s", tn, m->name);
  if (m->value > -1) fprintf(f, " = %d", m->value);

  if (more) fprintf(f, ",");

  en_len = strlen(tn) + strlen(m->name) + 4;

  if (m->comment)
  {
    switch (csplat_options_get_annotation_type(opts))
    {
      case csplat_annotation_type_doxygen:
        comment = format_comment_lines(m->comment,
                                       en_len,
                                       csplat_annotation_type_doxygen);
        fprintf(f, comment);
        break;

      case csplat_annotation_type_none: break;

      case csplat_annotation_type_plain:
      default:
        comment = format_comment_lines(m->comment,
                                       en_len,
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

static void emit_source_annotation(FILE *f, csplat_project *p, csplat_enum *en)
{
  csplat_options *opts;
  char *file_name = NULL;

  if (!f || !p || !en) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  file_name = make_file_name(p, en, file_type_source);

  switch (csplat_options_get_annotation_type(opts))
  {
    case csplat_annotation_type_doxygen:
      if (!file_name) break;

      fprintf(f, "/**\n");
      fprintf(f, " *  @file %s\n", file_name);
      fprintf(f, " *\n");
      fprintf(f, " *  @brief module providing enum <i>%s_%s_type</i> and "
                 "functions to convert\n"
                 " *  enumerations to and from a string.\n",
                 csplat_options_get_proj_name(opts),
                 en->name);
      fprintf(f, " *\n");
      fprintf(f, " *  This file was generated by csplat %s\n", VERSION);
      fprintf(f, " */\n");
      fprintf(f, "\n");
      break;

    case csplat_annotation_type_plain:
    case csplat_annotation_type_none:
    default:
      fprintf(f, "/*\n");
      fprintf(f, " *  %s\n", file_name);
      fprintf(f, " *\n");
      fprintf(f, " *  module providing enum <i>%s_%s_type</i> and functions to "
                 "convert enumerations\n"
                 " *  to and from a string.\n",
                 csplat_options_get_proj_name(opts),
                 en->name);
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

static void emit_source_includes(FILE *f, csplat_project *p, csplat_enum *en)
{
  csplat_includes *incls;
  csplat_include *incl;
  char *hn = NULL;
  int i;

  if (!f || !p || !en) goto exit;

  incls = p->includes;
  if (!incls) goto exit;

  hn = make_file_name(p, en, file_type_header);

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

    /* enum specific include */
  fprintf(f, "#include \"%s\"\n", hn);

  if (i) fprintf(f, "\n");

exit:
  if (hn) free(hn);

  return;
}

static void emit_source_functions(FILE *f, csplat_project *p, csplat_enum *en)
{
  if (!f || !p || !en) goto exit;

  emit_source_to_string_function(f, p, en);
  emit_source_from_string_function(f, p, en);

exit:

  return;
}

static void emit_source_to_string_function(FILE *f,
                                           csplat_project *p,
                                           csplat_enum *en)
{
  char *tn = NULL;
  csplat_enumerations *es;
  csplat_enumeration *e;
  csplat_options *opts = NULL;
  int i;

  if (!f || !p || !en) goto exit;

  tn = type_name(p, en);
  if (!tn) goto exit;

  opts = p->options;
  if (!opts) goto exit;

    /*
     *  emit function annotation, if any
     */

  switch (csplat_options_get_annotation_type(opts))
  {
    case csplat_annotation_type_doxygen:

      fprintf(f, "  /**\n");
      fprintf(f, "   *  @fn const char *%s_to_string(%s type)\n", tn, tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  @brief returns stringized name of @p type\n");
      fprintf(f, "   *\n");
      fprintf(f, "   *  @param type - @a %s\n", tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  @return stringized name of @p type\n");
      fprintf(f, "   */\n");
      fprintf(f, "\n");

      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
    default:

      fprintf(f, "  /*\n");
      fprintf(f, "   *  const char *%s_to_string(%s type)\n", tn, tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  returns stringized name of @p type\n");
      fprintf(f, "   *\n");
      fprintf(f, "   *  parameters:\n");
      fprintf(f, "   *    type - %s\n", tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  returns:\n");
      fprintf(f, "   *    stringized name of %s\n", tn);
      fprintf(f, "   */\n");
      fprintf(f, "\n");

      break;
  }

    /*
     *  emit function code
     */

  fprintf(f, "const char *%s_to_string(%s type)\n", tn, tn);
  fprintf(f, "{\n");
  fprintf(f, "  char *e_name = \"[UNKNOWN]\";\n");
  fprintf(f, "\n");
  fprintf(f, "  switch(type)\n");
  fprintf(f, "  {\n");
  es = en->enumerations;
  for (i = 0; es && i < es->n; i++)
  {
    e = es->enumeration[i];
    fprintf(f,
            "    case %s_%s: e_name = \"%s\"; break;\n",
            tn,
            e->name,
            e->name);
  }
  fprintf(f, "    default: break;\n");
  fprintf(f, "  }\n");
  fprintf(f, "\n");
  fprintf(f, "  return e_name;\n");
  fprintf(f, "}\n");
  fprintf(f, "\n");

exit:
  if (tn) free(tn);

  return;
}

static void emit_source_from_string_function(FILE *f,
                                             csplat_project *p,
                                             csplat_enum *en)
{
  char *tn = NULL;
  csplat_enumerations *es;
  csplat_enumeration *e;
  csplat_options *opts = NULL;
  int i;

  if (!f || !p || !en) goto exit;

  tn = type_name(p, en);
  if (!tn) goto exit;

  opts = p->options;
  if (!opts) goto exit;

    /*
     *  emit function annotation, if any
     */

  switch (csplat_options_get_annotation_type(opts))
  {
    case csplat_annotation_type_doxygen:

      fprintf(f, "  /**\n");
      fprintf(f, "   *  @fn %s %s_from_string(const char *s)\n", tn, tn);
      fprintf(f, "   *\n");
      fprintf(f,
              "   *  @brief returns @a %s from stringized name of @p s\n",
              tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  @param s - stringized name of @a %s\n", tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  @return @a %s\n", tn);
      fprintf(f, "   */\n");
      fprintf(f, "\n");

      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
    default:

      fprintf(f, "  /**\n");
      fprintf(f, "   *  %s %s_from_string(const char *s)\n", tn, tn);
      fprintf(f, "   *\n");
      fprintf(f,
              "   *  returns %s from stringized name of s\n",
              tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  parameters:\n");
      fprintf(f, "   *    s - stringized name of %s\n", tn);
      fprintf(f, "   *\n");
      fprintf(f, "   *  returns:\n");
      fprintf(f, "   *    %s\n", tn);
      fprintf(f, "   */\n");
      fprintf(f, "\n");

      break;
  }

    /*
     *  emit function code
     */

  fprintf(f, "%s %s_from_string(const char *s)\n", tn, tn);
  fprintf(f, "{\n");
  fprintf(f, "  %s type = 0;\n", tn);
  fprintf(f, "\n");
  fprintf(f, "  if (!s) goto exit;\n");
  fprintf(f, "\n");
  es = en->enumerations;
  for (i = 0; es && i < es->n; i++)
  {
    e = es->enumeration[i];
    fprintf(f,
            "  %sif (!strcasecmp(s, \"%s\")) type = %s_%s;\n",
            i ? "else " : "",
            e->name,
            tn,
            e->name);
  }
  fprintf(f, "\n");
  fprintf(f, "exit:\n");
  fprintf(f, "  return type;\n");
  fprintf(f, "}\n");
  fprintf(f, "\n");

exit:
  if (tn) free(tn);

  return;
}

static char *make_file_name(csplat_project *p, csplat_enum *en, file_type ft)
{
  char *file_name = NULL;
  csplat_options *opts;

  if (!p || !en) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  file_name = csplat_strapp(file_name, csplat_options_get_proj_name(opts));
  file_name = csplat_strapp(file_name, "-");
  file_name = csplat_strapp(file_name, en->name);
  switch (ft)
  {
    case file_type_header: file_name = csplat_strapp(file_name, ".h"); break;
    case file_type_source: file_name = csplat_strapp(file_name, ".c"); break;
  }

exit:
  return file_name;
}

