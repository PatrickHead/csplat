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
 *  @file gen-avl.c
 *
 *  @brief generate API functions providing AVL tree code
 */

#include "config.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "strapp.h"
#include "license.h"
#include "copyright.h"
#include "header.h"

#include "gen-avl.h"

  /**
   *  @brief identifies type of file to generate
   */

typedef enum
{
  file_type_header,  /**<  header file generation  */
  file_type_source   /**<  source file generation  */
} file_type;

  /*
   * module specific function prototypes
   */

static bool emit_header(csplat_project *p, csplat_declaration *d);
static bool emit_header_annotation(FILE *f,
                                   csplat_project *p,
                                   csplat_declaration *d);
static bool emit_header_includes(FILE *f,
                                 csplat_project *p,
                                 csplat_declaration *d);
static bool emit_header_typedefs(FILE *f,
                                 csplat_project *p,
                                 csplat_declaration *d);
static void emit_header_avl_struct_typedef_annotation(FILE *f,
                                                      csplat_project *p,
                                                      csplat_declaration *d);
static void emit_header_avl_node_struct_typedef_annotation(FILE *f,
                                                         csplat_project *p,
                                                         csplat_declaration *d);
static void emit_header_avl_action_typedef_annotation(FILE *f,
                                                      csplat_project *p,
                                                      csplat_declaration *d);
static bool emit_header_avl_struct(FILE *f,
                                   csplat_project *p,
                                   csplat_declaration *d);
static void emit_header_avl_struct_annotation(FILE *f,
                                              csplat_project *p,
                                              csplat_declaration *d);
static bool emit_header_avl_node_struct(FILE *f,
                                        csplat_project *p,
                                        csplat_declaration *d);
static void emit_header_avl_node_struct_annotation(FILE *f,
                                                   csplat_project *p,
                                                   csplat_declaration *d);
static bool emit_header_avl_function_prototypes(FILE *f,
                                                csplat_project *p,
                                                csplat_declaration *d);
static bool emit_source(csplat_project *p, csplat_declaration *d);
static bool emit_source_annotation(FILE *f,
                                   csplat_project *p,
                                   csplat_declaration *d);
static bool emit_source_includes(FILE *f,
                                 csplat_project *p,
                                 csplat_declaration *d);
static bool emit_source_avl_new_function(FILE *f,
                                         csplat_project *p,
                                         csplat_declaration *d);
static void emit_source_avl_new_annotation(FILE *f,
                                           csplat_project *p,
                                           csplat_declaration *d);
static bool emit_source_avl_dup_function(FILE *f,
                                         csplat_project *p,
                                         csplat_declaration *d);
static void emit_source_avl_dup_annotation(FILE *f,
                                           csplat_project *p,
                                           csplat_declaration *d);
static bool emit_source_avl_free_function(FILE *f,
                                          csplat_project *p,
                                          csplat_declaration *d);
static void emit_source_avl_free_annotation(FILE *f,
                                            csplat_project *p,
                                            csplat_declaration *d);
static bool emit_source_avl_insert_function(FILE *f,
                                            csplat_project *p,
                                            csplat_declaration *d);
static void emit_source_avl_insert_annotation(FILE *f,
                                              csplat_project *p,
                                              csplat_declaration *d);
static bool emit_source_avl_delete_function(FILE *f,
                                            csplat_project *p,
                                            csplat_declaration *d);
static void emit_source_avl_delete_annotation(FILE *f,
                                              csplat_project *p,
                                              csplat_declaration *d);
static bool emit_source_avl_find_function(FILE *f,
                                          csplat_project *p,
                                          csplat_declaration *d);
static void emit_source_avl_find_annotation(FILE *f,
                                            csplat_project *p,
                                            csplat_declaration *d);
static bool emit_source_avl_walk_function(FILE *f,
                                          csplat_project *p,
                                          csplat_declaration *d);
static void emit_source_avl_walk_annotation(FILE *f,
                                            csplat_project *p,
                                            csplat_declaration *d);
static bool emit_source_avl_new_node_function(FILE *f,
                                              csplat_project *p,
                                              csplat_declaration *d);
static void emit_source_avl_new_node_annotation(FILE *f,
                                                csplat_project *p,
                                                csplat_declaration *d);
static bool emit_source_avl_dup_node_function(FILE *f,
                                              csplat_project *p,
                                              csplat_declaration *d);
static void emit_source_avl_dup_node_annotation(FILE *f,
                                                csplat_project *p,
                                                csplat_declaration *d);
static bool emit_source_avl_free_node_function(FILE *f,
                                               csplat_project *p,
                                               csplat_declaration *d);
static void emit_source_avl_free_node_annotation(FILE *f,
                                                csplat_project *p,
                                                csplat_declaration *d);
static bool emit_source_avl_cmp_node_function(FILE *f,
                                              csplat_project *p,
                                              csplat_declaration *d);
static void emit_source_avl_cmp_node_annotation(FILE *f,
                                                csplat_project *p,
                                                csplat_declaration *d);
static char *make_file_name(csplat_project *p,
                            csplat_declaration *d,
                            file_type ft);

  /**
   *  @brief generates API functions to manage an AVL tree for @p decl
   *
   *  @param proj - pointer to @a csplat_project struct
   *  @param decl - pointer to @a csplat_declaration struct
   *
   *  @return true if errors, false on success
   */

bool csplat_generate_avl(csplat_project *proj, csplat_declaration *decl)
{
  bool err = true;

    /*
     * sanity check arguments
     */

  if (!proj || !decl) goto exit;

    /*
     * check for declaration type, we only support 'struct' for AVL
     */

  switch (decl->type)
  {
    case csplat_declaration_type_struct:
      break;

    case csplat_declaration_type_enum:
    case csplat_declaration_type_union:
    default:
      err = false;
      goto exit;
  }

  err = emit_header(proj, decl);
  if (err) goto exit;

  err = emit_source(proj, decl);
  if (err) goto exit;

exit:
  return err;
}

static bool emit_header(csplat_project *p, csplat_declaration *d)
{
  FILE *f = NULL;
  char *file_name = NULL;
  char *file_pathname = NULL;
  char *guard_name = NULL;
  char *s;
  bool err = true;

  if (!p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  file_name = make_file_name(p, d, file_type_header);

  file_pathname = strapp(file_pathname,
                         csplat_options_get_output_dir(p->options));
  file_pathname = strapp(file_pathname, "/");
  file_pathname = strapp(file_pathname, file_name);

  guard_name = make_file_name(p, d, file_type_header);
  s = guard_name;
  while (s && *s)
  {
    if (*s == '-') *s = '_';
    else if (*s == '.') *s = '_';
    *s = toupper(*s);
    ++s;
  }

  f = fopen(file_pathname, "w");
  if (!f) goto exit;

  csplat_copyright_emit(f, csplat_options_get_copyright(p->options));

  csplat_license_emit(f, csplat_options_get_license_type(p->options));

  err = emit_header_annotation(f, p, d);
  if (err) goto exit;

  csplat_header_emit_guard_start(f, guard_name);

  csplat_header_emit_cpp_compat_start(f, p);

  err = emit_header_includes(f, p, d);
  if (err) goto exit;

  err = emit_header_typedefs(f, p, d);
  if (err) goto exit;

  err = emit_header_avl_struct(f, p, d);
  if (err) goto exit;

  err = emit_header_avl_node_struct(f, p, d);
  if (err) goto exit;

  err = emit_header_avl_function_prototypes(f, p, d);
  if (err) goto exit;

  csplat_header_emit_cpp_compat_end(f, p);

  csplat_header_emit_guard_end(f, guard_name);

exit:
  if (file_name) free(file_name);
  if (file_pathname) free(file_pathname);
  if (guard_name) free(guard_name);
  if (f) fclose(f);

  return err;
}

static bool emit_header_annotation(FILE *f,
                                   csplat_project *p,
                                   csplat_declaration *d)
{
  bool err = true;
  char *file_name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  err = false;

  file_name = make_file_name(p, d, file_type_header);

  switch (csplat_options_get_annotation_type(p->options))
  {
    case csplat_annotation_type_doxygen:

      if (!file_name) break;

      fputs("/**\n", f);
      fprintf(f, " *  @file %s\n", file_name);
      fputs(" *\n", f);
      fprintf(f, " *  @brief module providing struct <i>%s_%s_avl</i>,\n",
                 csplat_options_get_proj_name(p->options),
                 d->st->name);
      fprintf(f, " *         <i>%s_%s_avl_node</i> and supporting functions\n",
                 csplat_options_get_proj_name(p->options),
                 d->st->name);
      fputs(" *\n", f);
      fprintf(f, " *  This file was generated by csplat %s\n", VERSION);
      fputs(" */\n", f);
      fputc('\n', f);

      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
    default:

      fputs("/*\n", f);
      fprintf(f, " *  %s\n", file_name);
      fputs(" *\n", f);
      fprintf(f, " *  module providing struct <i>%s_%s</i> and "
                 "supporting functions\n",
                 csplat_options_get_proj_name(p->options),
                 d->st->name);
      fputs(" *\n", f);
      fprintf(f, " *  This file was generated by csplat %s\n", VERSION);
      fputs(" */\n", f);
      fputc('\n', f);

      break;
  }

  err = false;
  
exit:
  if (file_name) free(file_name);

  return err;
}

static bool emit_header_includes(FILE *f,
                                 csplat_project *p,
                                 csplat_declaration *d)
{
  bool err = true;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  fputs("#include <avl.h>\n", f);
  fputc('\n', f);

  err = false;

exit:
  return err;
}

static bool emit_header_typedefs(FILE *f,
                                 csplat_project *p,
                                 csplat_declaration *d)
{
  bool err = true;
  char *avl_name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  err = false;

  avl_name = strapp(avl_name, csplat_options_get_proj_name(p->options));
  avl_name = strapp(avl_name, "_");
  avl_name = strapp(avl_name, d->st->name);
  avl_name = strapp(avl_name, "_avl");

  emit_header_avl_struct_typedef_annotation(f, p, d);

  fprintf(f, "typedef struct %s %s;\n", avl_name, avl_name);
  fputc('\n', f);

  emit_header_avl_node_struct_typedef_annotation(f, p, d);

  fprintf(f, "typedef struct %s_node %s_node;\n", avl_name, avl_name);
  fputc('\n', f);

  emit_header_avl_action_typedef_annotation(f, p, d);

  fprintf(f, "typedef int (*%s_action)(%s_node *n);\n", avl_name, avl_name);
  fputc('\n', f);

exit:
  if (avl_name) free(avl_name);

  return err;
}

static void emit_header_avl_struct_typedef_annotation(FILE *f,
                                                      csplat_project *p,
                                                      csplat_declaration *d)
{
  char *avl_name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  avl_name = strapp(avl_name, csplat_options_get_proj_name(p->options));
  avl_name = strapp(avl_name, "_");
  avl_name = strapp(avl_name, d->st->name);
  avl_name = strapp(avl_name, "_avl");

  switch (csplat_options_get_annotation_type(p->options))
  {
    case csplat_annotation_type_doxygen:
      fputs("  /**\n", f);
      fprintf(f, "   *  @brief creates type for %s struct\n", avl_name);
      fputs("   */\n", f);
      fputc('\n', f);
      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
    default:
      fputs("  /*\n", f);
      fprintf(f, "   *  creates type for %s struct\n", avl_name);
      fputs("   */\n", f);
      fputc('\n', f);
      break;
  }

exit:
  if (avl_name) free(avl_name);

  return;
}

static void emit_header_avl_node_struct_typedef_annotation(FILE *f,
                                                         csplat_project *p,
                                                         csplat_declaration *d)
{
  char *avl_name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  avl_name = strapp(avl_name, csplat_options_get_proj_name(p->options));
  avl_name = strapp(avl_name, "_");
  avl_name = strapp(avl_name, d->st->name);
  avl_name = strapp(avl_name, "_avl");

  switch (csplat_options_get_annotation_type(p->options))
  {
    case csplat_annotation_type_doxygen:
      fputs("  /**\n", f);
      fprintf(f, "   *  @brief creates type for %s_node struct\n", avl_name);
      fputs("   */\n", f);
      fputc('\n', f);
      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
    default:
      fputs("  /*\n", f);
      fprintf(f, "   *  creates type for %s_node struct\n", avl_name);
      fputs("   */\n", f);
      fputc('\n', f);
      break;
  }

exit:
  if (avl_name) free(avl_name);

  return;
}

static void emit_header_avl_action_typedef_annotation(FILE *f,
                                                      csplat_project *p,
                                                      csplat_declaration *d)
{
  char *avl_name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  avl_name = strapp(avl_name, csplat_options_get_proj_name(p->options));
  avl_name = strapp(avl_name, "_");
  avl_name = strapp(avl_name, d->st->name);
  avl_name = strapp(avl_name, "_avl");

  switch (csplat_options_get_annotation_type(p->options))
  {
    case csplat_annotation_type_doxygen:
      fputs("  /**\n", f);
      fprintf(f,
              "   *  @brief creates type for function prototype used as action "
              "in calls to\n");
      fprintf(f,
              "   *         @a %s_walk()\n",
              avl_name);
      fputs("   */\n", f);
      fputc('\n', f);
      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
    default:
      fputs("  /*\n", f);
      fprintf(f,
              "   *  creates type for function prototype used as action "
              "in calls to\n");
      fprintf(f, "   *         %s_walk()\n", avl_name);
      fputs("   */\n", f);
      fputc('\n', f);
      break;
  }

exit:
  if (avl_name) free(avl_name);

  return;
}

static bool emit_header_avl_struct(FILE *f,
                                   csplat_project *p,
                                   csplat_declaration *d)
{
  bool err = true;
  char *avl_name = NULL;
  int is_doxygen = 0;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  avl_name = strapp(avl_name, csplat_options_get_proj_name(p->options));
  avl_name = strapp(avl_name, "_");
  avl_name = strapp(avl_name, d->st->name);
  avl_name = strapp(avl_name, "_avl");

  if (csplat_options_get_annotation_type(p->options) ==
        csplat_annotation_type_doxygen)
    is_doxygen = 1;

  emit_header_avl_struct_annotation(f, p, d);

  fprintf(f, "struct %s\n", avl_name);
  fputs("{\n", f);
  fprintf(f,
          "  avl *_avl;  /*%s  underlying avl  */\n",
          is_doxygen ? "*<" : "");
  fputs("};\n", f);
  fputc('\n', f);

  err = false;

exit:
  if (avl_name) free(avl_name);

  return err;
}

static void emit_header_avl_struct_annotation(FILE *f,
                                              csplat_project *p,
                                              csplat_declaration *d)
{
  char *name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  name = strapp(name, csplat_options_get_proj_name(p->options));
  name = strapp(name, "_");
  name = strapp(name, d->st->name);

  switch (csplat_options_get_annotation_type(p->options))
  {
    case csplat_annotation_type_doxygen:
      fputs("  /**\n", f);

      fprintf(f,
              "   *  @brief struct used to manage an avl tree of "
              "@a %s structs\n",
              name);

      fputs("   */\n", f);

      fputc('\n', f);
      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
    default:
      fputs("  /*\n", f);

      fprintf(f,
              "   *  struct used to manage an avl tree of %s structs\n",
              name);

      fputs(" */\n", f);

      fputc('\n', f);
      break;
  }

exit:
  if (name) free(name);

  return;
}

static bool emit_header_avl_node_struct(FILE *f,
                                        csplat_project *p,
                                        csplat_declaration *d)
{
  bool err = true;
  char *name = NULL;
  char *avl_name = NULL;
  char *field = NULL;
  int is_doxygen = 0;
  int len = 0;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  name = strapp(name, csplat_options_get_proj_name(p->options));
  name = strapp(name, "_");
  name = strapp(name, d->st->name);

  avl_name = strapp(avl_name, name);
  avl_name = strapp(avl_name, "_avl_node");

  len = strlen(avl_name) + 12;
  field = malloc(len + 1);
  if (!field) goto exit;
  memset(field, 0, len + 1);

  if (csplat_options_get_annotation_type(p->options) ==
        csplat_annotation_type_doxygen)
    is_doxygen = 1;

  emit_header_avl_node_struct_annotation(f, p, d);

  fprintf(f, "struct %s\n", avl_name);
  fputs("{\n", f);
  sprintf(field, "%s *previous;", avl_name);
  fprintf(f,
          "  %-*.*s  /*%s  previous node  */\n",
          len,
          len,
          field,
          is_doxygen ? "*<" : "");
  sprintf(field, "%s *next;", avl_name);
  fprintf(f,
          "  %-*.*s  /*%s  next node      */\n",
          len,
          len,
          field,
          is_doxygen ? "*<" : "");
  sprintf(field, "%s *data;", name);
  fprintf(f,
          "  %-*.*s  /*%s  %s data  */\n",
          len,
          len,
          field,
          is_doxygen ? "*<" : "",
          name);
  fputs("};\n", f);
  fputc('\n', f);

  err = false;

exit:
  if (name) free(name);
  if (avl_name) free(avl_name);
  if (field) free(field);

  return err;
}

static void emit_header_avl_node_struct_annotation(FILE *f,
                                                   csplat_project *p,
                                                   csplat_declaration *d)
{
  char *name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  name = strapp(name, csplat_options_get_proj_name(p->options));
  name = strapp(name, "_");
  name = strapp(name, d->st->name);

  switch (csplat_options_get_annotation_type(p->options))
  {
    case csplat_annotation_type_doxygen:
      fputs("  /**\n", f);
      fprintf(f,
              "   *  @brief node struct used by avl tree of @a %s structs\n",
              name);
      fputs("   */\n", f);
      fputc('\n', f);
      fputc('\n', f);
      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
    default:
      fputs("  /*\n", f);
      fprintf(f,
              "   *  node struct used by avl tree of %s structs\n",
              name);
      fputs("   */\n", f);
      fputc('\n', f);
      break;
  }

exit:
  return;
}

static bool emit_header_avl_function_prototypes(FILE *f,
                                                csplat_project *p,
                                                csplat_declaration *d)
{
  char *name = NULL;
  char *avl_name = NULL;
  bool err = true;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  name = strapp(name, csplat_options_get_proj_name(p->options));
  name = strapp(name, "_");
  name = strapp(name, d->st->name);

  avl_name = strapp(avl_name, name);
  avl_name = strapp(avl_name, "_avl");

  fputs("  /*\n", f);
  fprintf(f, "   *  Utility functions for struct %s\n", avl_name);
  fputs("   */\n", f);
  fputc('\n', f);

    /* new, dup, and free */

  fprintf(f, "%s *%s_new(void);\n", avl_name, avl_name);
  fprintf(f,
          "%s *%s_dup(%s *instance);\n",
          avl_name,
          avl_name,
          avl_name);
  fprintf(f,
          "void %s_free(%s *instance);\n",
          avl_name,
          avl_name);

    /* insert and delete a node */

  fprintf(f,
          "void %s_insert(%s *instance, %s *item);\n",
          avl_name,
          avl_name,
          name);
  fprintf(f,
          "void %s_delete(%s *instance, %s *target);\n",
          avl_name,
          avl_name,
          name);

    /* avl user functions */
    /*   find and walk */

  fprintf(f,
          "%s *%s_find(%s *instance, %s *needle);\n",
          name,
          avl_name,
          avl_name,
          name);
  fprintf(f,
          "void %s_walk(%s *instance, avl_order order, %s_action action);\n",
          avl_name,
          avl_name,
          avl_name);

    /* avl helper functions */
    /*   new, dup, free, cmp */

  fprintf(f,
          "%s_node *%s_new_node_func(void);\n",
          avl_name,
          avl_name);
  fprintf(f,
          "%s_node *%s_dup_node_func(%s_node *node);\n",
          avl_name,
          avl_name,
          avl_name);
  fprintf(f,
          "void %s_free_node_func(%s_node *node);\n",
          avl_name,
          avl_name);
  fprintf(f,
          "int %s_cmp_node_func(%s_node *a, %s_node *b);\n",
          avl_name,
          avl_name,
          avl_name);

  fputc('\n', f);

  err = false;

exit:
  if (name) free(name);
  if (avl_name) free(avl_name);

  return err;
}

static bool emit_source(csplat_project *p, csplat_declaration *d)
{
  FILE *f = NULL;
  char *file_name = NULL;
  char *file_pathname = NULL;
  char *name = NULL;
  char *avl_name = NULL;
  bool err = true;

  if (!p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  file_name = make_file_name(p, d, file_type_source);

  file_pathname = strapp(file_pathname,
                         csplat_options_get_output_dir(p->options));
  file_pathname = strapp(file_pathname, "/");
  file_pathname = strapp(file_pathname, file_name);

  name = strapp(name, csplat_options_get_proj_name(p->options));
  name = strapp(name, "_");
  name = strapp(name, d->st->name);

  avl_name = strapp(avl_name, name);
  avl_name = strapp(avl_name, "_avl");

  f = fopen(file_pathname, "w");
  if (!f) goto exit;

  csplat_copyright_emit(f, csplat_options_get_copyright(p->options));

  csplat_license_emit(f, csplat_options_get_license_type(p->options));

  err = emit_source_annotation(f, p, d);
  if (err) goto exit;

  err = emit_source_includes(f, p, d);
  if (err) goto exit;

  fputs("  /*\n", f);
  fprintf(f, "   *  Utility functions for struct %s\n", avl_name);
  fputs("   */\n", f);
  fputc('\n', f);

  err = emit_source_avl_new_function(f, p, d);
  if (err) goto exit;

  err = emit_source_avl_dup_function(f, p, d);
  if (err) goto exit;

  err = emit_source_avl_free_function(f, p, d);
  if (err) goto exit;

  err = emit_source_avl_insert_function(f, p, d);
  if (err) goto exit;

  err = emit_source_avl_delete_function(f, p, d);
  if (err) goto exit;

  err = emit_source_avl_find_function(f, p, d);
  if (err) goto exit;

  err = emit_source_avl_walk_function(f, p, d);
  if (err) goto exit;

  err = emit_source_avl_new_node_function(f, p, d);
  if (err) goto exit;

  err = emit_source_avl_dup_node_function(f, p, d);
  if (err) goto exit;

  err = emit_source_avl_free_node_function(f, p, d);
  if (err) goto exit;

  err = emit_source_avl_cmp_node_function(f, p, d);
  if (err) goto exit;

exit:
  if (file_name) free(file_name);
  if (file_pathname) free(file_pathname);
  if (name) free(name);
  if (avl_name) free(avl_name);
  if (f) fclose(f);

  return err;
}

static bool emit_source_annotation(FILE *f,
                                   csplat_project *p,
                                   csplat_declaration *d)
{
  bool err = true;
  char *file_name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  err = false;

  file_name = make_file_name(p, d, file_type_source);

  switch (csplat_options_get_annotation_type(p->options))
  {
    case csplat_annotation_type_doxygen:

      if (!file_name) break;

      fputs("/**\n", f);
      fprintf(f, " *  @file %s\n", file_name);
      fputs(" *\n", f);
      fprintf(f, " *  @brief module providing struct <i>%s_%s_avl</i>,\n",
                 csplat_options_get_proj_name(p->options),
                 d->st->name);
      fprintf(f, " *         <i>%s_%s_avl_node</i> and supporting functions\n",
                 csplat_options_get_proj_name(p->options),
                 d->st->name);
      fputs(" *\n", f);
      fprintf(f, " *  This file was generated by csplat %s\n", VERSION);
      fputs(" */\n", f);
      fputc('\n', f);

      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
    default:

      fputs("/*\n", f);
      fprintf(f, " *  %s\n", file_name);
      fputs(" *\n", f);
      fprintf(f, " *  module providing struct <i>%s_%s</i> and "
                 "supporting functions\n",
                 csplat_options_get_proj_name(p->options),
                 d->st->name);
      fputs(" *\n", f);
      fprintf(f, " *  This file was generated by csplat %s\n", VERSION);
      fputs(" */\n", f);
      fputc('\n', f);

      break;
  }

  err = false;
  
exit:
  if (file_name) free(file_name);

  return err;
}

static bool emit_source_includes(FILE *f,
                                 csplat_project *p,
                                 csplat_declaration *d)
{
  bool err = true;
  char *include_name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  include_name = make_file_name(p, d, file_type_header);

  fputs("#include <stdlib.h>\n", f);
  fputs("#include <stdio.h>\n", f);
  fputs("#include <string.h>\n", f);
  fputc('\n', f);

  fprintf(f, "#include \"%s\"\n", include_name);
  fputc('\n', f);

  err = false;

exit:
  if (include_name) free(include_name);

  return err;
}

static bool emit_source_avl_new_function(FILE *f,
                                         csplat_project *p,
                                         csplat_declaration *d)
{
  bool err = true;
  char *name = NULL;
  char *avl_name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  name = strapp(name, csplat_options_get_proj_name(p->options));
  name = strapp(name, "_");
  name = strapp(name, d->st->name);

  avl_name = strapp(avl_name, name);
  avl_name = strapp(avl_name, "_avl");

  emit_source_avl_new_annotation(f, p, d);

  fprintf(f, "%s *%s_new(void)\n", avl_name, avl_name);
  fputs("{\n", f);
  fprintf(f, "  %s *instance = NULL;\n", avl_name);
  fputs("  avl *tree = NULL;\n", f);
  fputc('\n', f);
  fprintf(f, "  instance = malloc(sizeof(%s));\n", avl_name);
  fputs("  if (instance)\n", f);
  fputs("  {\n", f);
  fprintf(f, "    memset(instance, 0, sizeof(%s));\n", avl_name);
  fputs("    tree = instance->_avl = avl_new();\n", f);
  fputs("    if (tree)\n", f);
  fputs("    {\n", f);
  fprintf(f,
          "      avl_set_new(tree, (avl_new_node)%s_new_node_func);\n",
          avl_name);
  fprintf(f,
          "      avl_set_dup(tree, (avl_dup_node)%s_dup_node_func);\n",
          avl_name);
  fprintf(f,
          "      avl_set_free(tree, (avl_free_node)%s_free_node_func);\n",
          avl_name);
  fprintf(f,
          "      avl_set_cmp(tree, (avl_cmp_node)%s_cmp_node_func);\n",
          avl_name);
  fputs("    }\n", f);
  fputs("  }\n", f);
  fputc('\n', f);
  fputs("  return instance;\n", f);
  fputs("}\n", f);
  fputc('\n', f);

  err = false;

exit:
  if (name) free(name);
  if (avl_name) free(avl_name);

  return err;
}

static void emit_source_avl_new_annotation(FILE *f,
                                           csplat_project *p,
                                           csplat_declaration *d)
{
  char *name = NULL;
  char *avl_name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  name = strapp(name, csplat_options_get_proj_name(p->options));
  name = strapp(name, "_");
  name = strapp(name, d->st->name);

  avl_name = strapp(avl_name, name);
  avl_name = strapp(avl_name, "_avl");

  switch (csplat_options_get_annotation_type(p->options))
  {
    case csplat_annotation_type_doxygen:
      fputs("  /**\n", f);
      fprintf(f, "   *  @brief creates a new @a %s_avl struct\n", name);
      fputs("   *\n", f);
      fputs("   *  @par Parameters\n", f);
      fputs("   *    None.\n", f);
      fputs("   *\n", f);
      fprintf(f,
          "   *  @return pointer to new @a %s_avl on success, "
          "NULL on failure\n",
          name);
      fputs("   */\n", f);
      fputc('\n', f);
      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
    default:
      fputs("  /*\n", f);
      fprintf(f,
              "   *  creates a new %s_avl struct\n",
              name);
      fputs("   *\n", f);
      fputs("   *  Parameters\n", f);
      fputs("   *    None.\n", f);
      fputs("   *\n", f);
      fputs("   *  Returns\n", f);
      fprintf(f,
              "   *    pointer to new %s_avl on success, NULL on failure\n",
              name);
      fputs("   */\n", f);
      fputc('\n', f);
      break;
  }

exit:
  if (name) free(name);
  if (avl_name) free(avl_name);

  return;
}

static bool emit_source_avl_dup_function(FILE *f,
                                         csplat_project *p,
                                         csplat_declaration *d)
{
  bool err = true;
  char *name = NULL;
  char *avl_name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  name = strapp(name, csplat_options_get_proj_name(p->options));
  name = strapp(name, "_");
  name = strapp(name, d->st->name);

  avl_name = strapp(avl_name, name);
  avl_name = strapp(avl_name, "_avl");

  emit_source_avl_dup_annotation(f, p, d);

  fprintf(f, "%s *%s_dup(%s *instance)\n",
                   avl_name,
                   avl_name,
                   avl_name);
  fputs("{\n", f);
  fprintf(f, "  %s *new_instance = NULL;\n", avl_name);
  fputc('\n', f);
  fputs("  if (!instance) goto exit;\n", f);
  fputc('\n', f);
  fprintf(f, "  new_instance = malloc(sizeof(%s));\n", avl_name);
  fputs("  if (!new_instance) goto exit;\n", f);
  fputc('\n', f);
  fprintf(f, "  memcpy(new_instance, instance, sizeof(%s));\n", avl_name);
  fputs("  new_instance->_avl = avl_dup(instance->_avl);\n", f);
  fputc('\n', f);
  fputs("exit:\n", f);
  fputs("  return new_instance;\n", f);
  fputs("}\n", f);
  fputc('\n', f);

  err = false;

exit:
  if (name) free(name);
  if (avl_name) free(avl_name);

  return err;
}

static void emit_source_avl_dup_annotation(FILE *f,
                                           csplat_project *p,
                                           csplat_declaration *d)
{
  char *name = NULL;
  char *avl_name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  name = strapp(name, csplat_options_get_proj_name(p->options));
  name = strapp(name, "_");
  name = strapp(name, d->st->name);

  avl_name = strapp(avl_name, name);
  avl_name = strapp(avl_name, "_avl");

  switch (csplat_options_get_annotation_type(p->options))
  {
    case csplat_annotation_type_doxygen:
      fputs("  /**\n", f);
      fprintf(f,
              "   *  @brief creates a deep copy of @a %s struct\n",
              avl_name);
      fputs("   *\n", f);
      fprintf(f, "   *  @param instance - pointer to %s struct\n", avl_name);
      fputs("   *\n", f);
      fprintf(f,
          "   *  @return pointer to new @a %s on success, "
          "NULL on failure\n",
          avl_name);
      fputs("   */\n", f);
      fputc('\n', f);
      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
    default:
      fputs("  /*\n", f);
      fputs("   *\n", f);
      fprintf(f, "   *  creates a deep copy of %s struct\n", avl_name);
      fputs("   *\n", f);
      fputs("   *  Parameters\n", f);
      fprintf(f, "   *    instance - pointer to %s struct\n", avl_name);
      fputs("   *\n", f);
      fputs("   *  Returns\n", f);
      fprintf(f,
              "   *    pointer to new %s on success, NULL on failure\n",
              avl_name);
      fputs("   */\n", f);
      fputc('\n', f);
      break;
  }

exit:
  if (name) free(name);
  if (avl_name) free(avl_name);

  return;
}

static bool emit_source_avl_free_function(FILE *f,
                                          csplat_project *p,
                                          csplat_declaration *d)
{
  bool err = true;
  char *name = NULL;
  char *avl_name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  name = strapp(name, csplat_options_get_proj_name(p->options));
  name = strapp(name, "_");
  name = strapp(name, d->st->name);

  avl_name = strapp(avl_name, name);
  avl_name = strapp(avl_name, "_avl");

  emit_source_avl_free_annotation(f, p, d);

  fprintf(f,
          "void %s_free(%s *instance)\n",
           avl_name,
           avl_name);
  fputs("{\n", f);
  fputs("  if (!instance) goto exit;\n", f);
  fputc('\n', f);
  fputs("  if (instance->_avl) avl_free(instance->_avl);\n", f);
  fputs("  free(instance);\n", f);
  fputc('\n', f);
  fputs("exit:\n", f);
  fputs("}\n", f);
  fputc('\n', f);

  err = false;

exit:
  if (name) free(name);
  if (avl_name) free(avl_name);

  return err;
}

static void emit_source_avl_free_annotation(FILE *f,
                                            csplat_project *p,
                                            csplat_declaration *d)
{
  char *name = NULL;
  char *avl_name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  name = strapp(name, csplat_options_get_proj_name(p->options));
  name = strapp(name, "_");
  name = strapp(name, d->st->name);

  avl_name = strapp(avl_name, name);
  avl_name = strapp(avl_name, "_avl");

  switch (csplat_options_get_annotation_type(p->options))
  {
    case csplat_annotation_type_doxygen:
      fputs("  /**\n", f);
      fputs("   *  @brief frees all memory allocated to @p instance\n", f);
      fputs("   *\n", f);
      fprintf(f,
              "   *  @param instance - pointer to @a %s struct\n",
              avl_name);
      fputs("   *\n", f);
      fputs("   *  Returns\n", f);
      fputs("   *    Nothing.\n", f);
      fputs("   */\n", f);
      fputc('\n', f);
      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
    default:
      fputs("  /*\n", f);
      fprintf(f, "   *  void %s_free(%s *instance)\n", avl_name, avl_name);
      fputs("   *\n", f);
      fputs("   *  frees all memory allocated to instance\n", f);
      fputs("   *\n", f);
      fputs("   *  Parameters\n", f);
      fprintf(f, "   *    instance - pointer to %s struct\n", avl_name);
      fputs("   *\n", f);
      fputs("   *  Returns\n", f);
      fputs("   *    Nothing.\n", f);
      fputs("   */\n", f);
      fputc('\n', f);
      break;
  }

exit:
  if (name) free(name);
  if (avl_name) free(avl_name);

  return;
}

static bool emit_source_avl_insert_function(FILE *f,
                                            csplat_project *p,
                                            csplat_declaration *d)
{
  bool err = true;
  char *name = NULL;
  char *avl_name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  name = strapp(name, csplat_options_get_proj_name(p->options));
  name = strapp(name, "_");
  name = strapp(name, d->st->name);

  avl_name = strapp(avl_name, name);
  avl_name = strapp(avl_name, "_avl");

  emit_source_avl_insert_annotation(f, p, d);

  fprintf(f, "void %s_insert(%s *instance, %s *item)\n",
                   avl_name,
                   avl_name,
                   name);
  fputs("{\n", f);
  fputs("  if (!instance || !instance->_avl || !item) return err;\n", f);
  fputc('\n', f);
  fputs("  avl_insert(instance->_avl, (void *)item);\n", f);
  fputs("}\n", f);
  fputc('\n', f);

  err = false;

exit:
  if (name) free(name);
  if (avl_name) free(avl_name);

  return err;
}

static void emit_source_avl_insert_annotation(FILE *f,
                                              csplat_project *p,
                                              csplat_declaration *d)
{
  char *name = NULL;
  char *avl_name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  name = strapp(name, csplat_options_get_proj_name(p->options));
  name = strapp(name, "_");
  name = strapp(name, d->st->name);

  avl_name = strapp(avl_name, name);
  avl_name = strapp(avl_name, "_avl");

  switch (csplat_options_get_annotation_type(p->options))
  {
    case csplat_annotation_type_doxygen:
      fputs("  /**\n", f);
      fputs("   *  @brief inserts @p item into @p instance avl\n", f);
      fputs("   *\n", f);
      fprintf(f,
              "   *  @param instance - pointer to @a %s struct\n",
              avl_name);
      fprintf(f, "   *  @param item - pointer to @a %s struct\n", avl_name);
      fputs("   *\n", f);
      fputs("   *  @par Returns\n", f);
      fputs("   *       Nothing.\n", f);
      fputs("   */\n", f);
      fputc('\n', f);
      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
    default:
      fputs("  /*\n", f);
      fputs("   *  adds item to instance avl\n", f);
      fputs("   *\n", f);
      fputs("   *  Parameters\n", f);
      fprintf(f, "   *    instance - pointer to %s struct\n", avl_name);
      fprintf(f, "   *    item - pointer to %s struct\n", avl_name);
      fputs("   *\n", f);
      fputs("   *  Returns\n", f);
      fputs("   *    Nothing.\n", f);
      fputs("   */\n", f);
      fputc('\n', f);
      break;
  }

exit:
  if (name) free(name);
  if (avl_name) free(avl_name);

  return;
}

static bool emit_source_avl_delete_function(FILE *f,
                                            csplat_project *p,
                                            csplat_declaration *d)
{
  bool err = true;
  char *name = NULL;
  char *avl_name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  name = strapp(name, csplat_options_get_proj_name(p->options));
  name = strapp(name, "_");
  name = strapp(name, d->st->name);

  avl_name = strapp(avl_name, name);
  avl_name = strapp(avl_name, "_avl");

  emit_source_avl_delete_annotation(f, p, d);

  fprintf(f, "void %s_delete(%s *instance, %s *target)\n",
                   avl_name,
                   avl_name,
                   name);
  fputs("{\n", f);
  fputs("  void *found = NULL;\n", f);
  fputc('\n', f);
  fputs("  if (!instance || !instance->_avl || !target) return err;\n", f);
  fputc('\n', f);
  fprintf(f,
          "  found = avl_find(instance->_avl, (void *)target);\n");
  fputs("  if (found) avl_delete(instance->_avl, found);\n", f);
  fputs("}\n", f);
  fputc('\n', f);

  err = false;

exit:
  if (name) free(name);
  if (avl_name) free(avl_name);

  return err;
}

static void emit_source_avl_delete_annotation(FILE *f,
                                              csplat_project *p,
                                              csplat_declaration *d)
{
  char *name = NULL;
  char *avl_name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  name = strapp(name, csplat_options_get_proj_name(p->options));
  name = strapp(name, "_");
  name = strapp(name, d->st->name);

  avl_name = strapp(avl_name, name);
  avl_name = strapp(avl_name, "_avl");

  switch (csplat_options_get_annotation_type(p->options))
  {
    case csplat_annotation_type_doxygen:
      fputs("  /**\n", f);
      fputs("   *  @brief deletes @p target from @p instance avl tree\n", f);
      fputs("   *\n", f);
      fprintf(f,
              "   *  @param instance - pointer to @a %s struct\n",
              avl_name);
      fprintf(f, "   *  @param target - pointer to @a %s struct\n", avl_name);
      fputs("   *\n", f);
      fputs("   *  @par Returns\n", f);
      fputs("   *  Nothing.\n", f);
      fputs("   */\n", f);
      fputc('\n', f);
      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
    default:
      fputs("  /*\n", f);
      fputs("   *  removes target from instance avl\n", f);
      fputs("   *\n", f);
      fputs("   *  Parameters\n", f);
      fprintf(f, "   *    instance - pointer to %s struct\n", avl_name);
      fprintf(f, "   *  target - pointer to %s struct\n", avl_name);
      fputs("   *\n", f);
      fputs("   *  Returns\n", f);
      fputs("   *    Nothing.\n", f);
      fputs("   */\n", f);
      fputc('\n', f);
      break;
  }

exit:
  if (name) free(name);
  if (avl_name) free(avl_name);

  return;
}

static bool emit_source_avl_find_function(FILE *f,
                                          csplat_project *p,
                                          csplat_declaration *d)
{
  bool err = true;
  char *name = NULL;
  char *avl_name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  name = strapp(name, csplat_options_get_proj_name(p->options));
  name = strapp(name, "_");
  name = strapp(name, d->st->name);

  avl_name = strapp(avl_name, name);
  avl_name = strapp(avl_name, "_avl");

  emit_source_avl_find_annotation(f, p, d);

  fprintf(f, "%s *%s_find(%s *instance, %s *needle)\n",
                   name, 
                   avl_name,
                   avl_name,
                   name);
  fputs("{\n", f);
  fputs("  avl_node *found = NULL;\n", f);
  fputc('\n', f);
  fputs("  if (!instance || !instance->_avl || !needle) goto exit;\n", f);
  fputc('\n', f);
  fputs("  found = avl_find(instance->_avl, (avl_node *)needle);\n", f);
  fputc('\n', f);
  fputs("exit:\n", f);
  fprintf(f, "  return (%s *)&((%s_node *)found)->data;\n", name, avl_name);
  fputs("}\n", f);
  fputc('\n', f);

  err = false;

exit:
  if (name) free(name);
  if (avl_name) free(avl_name);

  return err;
}

static void emit_source_avl_find_annotation(FILE *f,
                                            csplat_project *p,
                                            csplat_declaration *d)
{
  char *name = NULL;
  char *avl_name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  name = strapp(name, csplat_options_get_proj_name(p->options));
  name = strapp(name, "_");
  name = strapp(name, d->st->name);

  avl_name = strapp(avl_name, name);
  avl_name = strapp(avl_name, "_avl");

  switch (csplat_options_get_annotation_type(p->options))
  {
    case csplat_annotation_type_doxygen:
      fputs("  /**\n", f);
      fprintf(f,
              "   *  @brief finds node that matches @p needle"
              " in @p instance\n");
      fputs("   *\n", f);
      fprintf(f,
              "   *  @param instance - pointer to @a %s struct\n",
              avl_name);
      fprintf(f,
              "   *  @param needle - pointer to @a %s struct to look for\n",
              avl_name);
      fputs("   *\n", f);
      fprintf(f,
              "   *  @return pointer to @a %s on success, NULL on failure\n",
              avl_name);
      fputs("   */\n", f);
      fputc('\n', f);
      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
    default:
      fputs("  /*\n", f);
      fputs("   *  finds node that matches @p needle in @p instance\n", f);
      fputs("   *\n", f);
      fputs("   *  Parameters\n", f);
      fprintf(f, "   *    instance - pointer to %s struct\n", avl_name);
      fprintf(f, "   *    needle - pointer to %s struct to find\n", avl_name);
      fputs("   *\n", f);
      fputs("   *  Returns\n", f);
      fprintf(f,
              "   *    pointer to %s on success, NULL on failure\n",
              avl_name);
      fputs("   */\n", f);
      fputc('\n', f);
      break;
  }

exit:
  if (name) free(name);
  if (avl_name) free(avl_name);

  return;
}

static bool emit_source_avl_walk_function(FILE *f,
                                          csplat_project *p,
                                          csplat_declaration *d)
{
  bool err = true;
  char *name = NULL;
  char *avl_name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  name = strapp(name, csplat_options_get_proj_name(p->options));
  name = strapp(name, "_");
  name = strapp(name, d->st->name);

  avl_name = strapp(avl_name, name);
  avl_name = strapp(avl_name, "_avl");

  emit_source_avl_walk_annotation(f, p, d);

  fprintf(f, "void %s_walk(%s *instance,\n", avl_name, avl_name);
  fputs("          avl_order order,\n", f);
  fprintf(f, "          %s_action action)\n", avl_name);
  fputs("{\n", f);
  fputs("  if (!instance || !instance->_avl || !action) return err;\n", f);
  fputc('\n', f);
  fputs("  avl_walk(instance->_avl, order, (avl_action)action);\n", f);
  fputs("}\n", f);
  fputc('\n', f);

  err = false;

exit:
  if (name) free(name);
  if (avl_name) free(avl_name);

  return err;
}

static void emit_source_avl_walk_annotation(FILE *f,
                                            csplat_project *p,
                                            csplat_declaration *d)
{
  char *name = NULL;
  char *avl_name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  name = strapp(name, csplat_options_get_proj_name(p->options));
  name = strapp(name, "_");
  name = strapp(name, d->st->name);

  avl_name = strapp(avl_name, name);
  avl_name = strapp(avl_name, "_avl");

  switch (csplat_options_get_annotation_type(p->options))
  {
    case csplat_annotation_type_doxygen:
      fputs("  /**\n", f);
      fprintf(f,
              "   *  @brief walks through all items in @p instance calling "
              "   @p action\n");
      fputs("   *         for each node encountered\n", f);
      fputs("   *\n", f);
      fprintf(f,
              "   *  @param instance - pointer to @a %s struct\n",
              avl_name);
      fputs("   *  @param order - @a avl_order to user for tree walk\n", f);
      fputs("   *  @param action - function to call for each node\n", f);
      fputs("   *\n", f);
      fputs("   *  @par Returns\n", f);
      fputs("   *       Nothing.\n", f);
      fputs("   */\n", f);
      fputc('\n', f);
      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
    default:
      fputs("  /*\n", f);
      fprintf(f, "   *  void %s_walk(%s *instance)\n", avl_name, avl_name);
      fputs("   *\n", f);
      fprintf(f, "   *  returns tail item in %s\n", avl_name);
      fputs("   *\n", f);
      fputs("   *  Parameters\n", f);
      fprintf(f, "   *    instance - pointer to %s struct\n", avl_name);
      fputs("   *\n", f);
      fputs("   *  Returns\n", f);
      fprintf(f,
              "   *    pointer to %s on success, NULL on failure\n",
              avl_name);
      fputs("   */\n", f);
      fputc('\n', f);
      break;
  }

exit:
  if (name) free(name);
  if (avl_name) free(avl_name);

  return;
}

static bool emit_source_avl_new_node_function(FILE *f,
                                              csplat_project *p,
                                              csplat_declaration *d)
{
  bool err = true;
  char *name = NULL;
  char *avl_name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  name = strapp(name, csplat_options_get_proj_name(p->options));
  name = strapp(name, "_");
  name = strapp(name, d->st->name);

  avl_name = strapp(avl_name, name);
  avl_name = strapp(avl_name, "_avl");

  emit_source_avl_new_node_annotation(f, p, d);

  fprintf(f, "%s_node *%s_new_node_func(void)\n", avl_name, avl_name);
  fputs("{\n", f);
  fprintf(f, "  %s_node *new_node = NULL;\n", avl_name);
  fputc('\n', f);
  fprintf(f, "  new_node = malloc(sizeof(%s_node));\n", avl_name);
  fputs("  if (!new_node) goto exit;\n", f);
  fputc('\n', f);
  fprintf(f, "  memset(new_node, 0, sizeof(%s_node));\n", avl_name);
  fputc('\n', f);
  fputs("exit:\n", f);
  fputs("  return new_node;\n", f);
  fputs("}\n", f);
  fputc('\n', f);

  err = false;

exit:
  if (name) free(name);
  if (avl_name) free(avl_name);

  return err;
}

static void emit_source_avl_new_node_annotation(FILE *f,
                                                csplat_project *p,
                                                csplat_declaration *d)
{
  char *name = NULL;
  char *avl_name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  name = strapp(name, csplat_options_get_proj_name(p->options));
  name = strapp(name, "_");
  name = strapp(name, d->st->name);

  avl_name = strapp(avl_name, name);
  avl_name = strapp(avl_name, "_avl");

  switch (csplat_options_get_annotation_type(p->options))
  {
    case csplat_annotation_type_doxygen:
      fputs("  /**\n", f);
      fprintf(f,
              "   *  @brief avl helper function, creates @a %s_node\n",
              avl_name);
      fputs("   *\n", f);
      fputs("   *  @par Parameters\n", f);
      fputs("   *    None.\n", f);
      fputs("   *\n", f);
      fprintf(f,
              "   *  @return pointer to @a %s_node on success, "
              "  NULL on failure\n",
              avl_name);
      fputs("   */\n", f);
      fputc('\n', f);
      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
    default:
      fputs("  /*\n", f);
      fprintf(f, "   *  avl helper function, creates @a %s_node\n", avl_name);
      fputs("   *\n", f);
      fputs("   *  Parameters\n", f);
      fputs("   *    None.\n", f);
      fputs("   *\n", f);
      fputs("   *  Returns\n", f);
      fprintf(f,
              "   *    pointer to %s_node on success, NULL on failure\n",
              avl_name);
      fputs("   */\n", f);
      fputc('\n', f);
      break;
  }

exit:
  if (name) free(name);
  if (avl_name) free(avl_name);

  return;
}

static bool emit_source_avl_dup_node_function(FILE *f,
                                              csplat_project *p,
                                              csplat_declaration *d)
{
  bool err = true;
  char *name = NULL;
  char *avl_name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  name = strapp(name, csplat_options_get_proj_name(p->options));
  name = strapp(name, "_");
  name = strapp(name, d->st->name);

  avl_name = strapp(avl_name, name);
  avl_name = strapp(avl_name, "_avl");

  emit_source_avl_dup_node_annotation(f, p, d);

  fprintf(f,
          "%s_node *%s_dup_node_func(%s_node *node)\n",
          avl_name,
          avl_name,
          avl_name);
  fputs("{\n", f);
  fprintf(f, "  %s_node *new_node = NULL;\n", avl_name);
  fprintf(f, "  %s *item = NULL;\n", name);
  fputc('\n', f);
  fputs("  if (!node) goto exit;\n", f);
  fputc('\n', f);
  fprintf(f, "  new_node = %s_new_node_func();\n", avl_name);
  fputs("  if (!new_node) goto exit;\n", f);
  fputc('\n', f);
  fprintf(f, "  item = %s_dup((%s *)&node->data);\n", name, name);
  fputs("  if (!item) goto exit;\n", f);
  fputc('\n', f);
  fprintf(f, "  memcpy(&new_node->data, item, sizeof(%s));\n", name);
  fputc('\n', f);
  fputs("exit:\n", f);
  fprintf(f, "  if (item) %s_free(item);\n", name);
  fputc('\n', f);
  fputs("  return new_node;\n", f);
  fputs("}\n", f);
  fputc('\n', f);

  err = false;

exit:
  if (name) free(name);
  if (avl_name) free(avl_name);

  return err;
}

static void emit_source_avl_dup_node_annotation(FILE *f,
                                                csplat_project *p,
                                                csplat_declaration *d)
{
  char *name = NULL;
  char *avl_name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  name = strapp(name, csplat_options_get_proj_name(p->options));
  name = strapp(name, "_");
  name = strapp(name, d->st->name);

  avl_name = strapp(avl_name, name);
  avl_name = strapp(avl_name, "_avl");

  switch (csplat_options_get_annotation_type(p->options))
  {
    case csplat_annotation_type_doxygen:
      fputs("  /**\n", f);
      fputs("   *  @brief avl helper function, copies @p node\n", f);
      fputs("   *\n", f);
      fprintf(f,
              "   *  @param node - pointer to @a %s_node struct\n",
              avl_name);
      fputs("   *\n", f);
      fprintf(f,
              "   *  @return pointer to @a %s_node on success, "
              "  NULL on failure\n",
              avl_name);
      fputs("   */\n", f);
      fputc('\n', f);
      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
    default:
      fputs("  /*\n", f);
      fprintf(f,
              "   *  avl_node *%s_dup_node_func(avl_node *node)\n",
              avl_name);
      fputs("   *\n", f);
      fputs("   *  avl helper function, copies an node\n", f);
      fputs("   *\n", f);
      fputs("   *  Parameters\n", f);
      fputs("   *  node - pointer to avl_node struct\n", f);
      fputs("   *\n", f);
      fputs("   *  Returns\n", f);
      fputs("   *    pointer to avl_node on success, NULL on failure\n", f);
      fputs("   */\n", f);
      fputc('\n', f);
      break;
  }

exit:
  if (name) free(name);
  if (avl_name) free(avl_name);

  return;
}

static bool emit_source_avl_free_node_function(FILE *f,
                                               csplat_project *p,
                                               csplat_declaration *d)
{
  bool err = true;
  char *name = NULL;
  char *avl_name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  name = strapp(name, csplat_options_get_proj_name(p->options));
  name = strapp(name, "_");
  name = strapp(name, d->st->name);

  avl_name = strapp(avl_name, name);
  avl_name = strapp(avl_name, "_avl");

  emit_source_avl_free_node_annotation(f, p, d);

  fprintf(f, "void %s_free_node_func(%s_node *node)\n", avl_name, avl_name);
  fputs("{\n", f);
  fputs("  if (!node) goto exit;\n", f);
  fputc('\n', f);
  fprintf(f,
          "#warning Add any %s specific free() code needed here, then remove "
          "this warning\n",
          name);
  fputc('\n', f);
  fputs("  free(node);\n", f);
  fputc('\n', f);
  fputs("exit:\n", f);
  fputs("}\n", f);
  fputc('\n', f);

  err = false;

exit:
  if (name) free(name);
  if (avl_name) free(avl_name);

  return err;
}

static void emit_source_avl_free_node_annotation(FILE *f,
                                                 csplat_project *p,
                                                 csplat_declaration *d)
{
  char *name = NULL;
  char *avl_name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  name = strapp(name, csplat_options_get_proj_name(p->options));
  name = strapp(name, "_");
  name = strapp(name, d->st->name);

  avl_name = strapp(avl_name, name);
  avl_name = strapp(avl_name, "_avl");

  switch (csplat_options_get_annotation_type(p->options))
  {
    case csplat_annotation_type_doxygen:
      fputs("  /**\n", f);
      fputs("   *  @brief avl helper function, frees @p node\n", f);
      fputs("   *\n", f);
      fprintf(f,
              "   *  @param node - pointer to @a %s_node struct\n",
              avl_name);
      fputs("   *\n", f);
      fputs("   *  @par Returns\n", f);
      fputs("   *    Nothing.\n", f);
      fputs("   */\n", f);
      fputc('\n', f);
      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
    default:
      fputs("  /*\n", f);
      fputs("   *  avl helper function, frees node\n", f);
      fputs("   *\n", f);
      fputs("   *  Parameters\n", f);
      fprintf(f, "   *  node - pointer to %s_node struct\n", avl_name);
      fputs("   *\n", f);
      fputs("   *  Returns\n", f);
      fputs("   *    Nothing.\n", f);
      fputs("   */\n", f);
      fputc('\n', f);
      break;
  }

exit:
  if (name) free(name);
  if (avl_name) free(avl_name);

  return;
}

static bool emit_source_avl_cmp_node_function(FILE *f,
                                              csplat_project *p,
                                              csplat_declaration *d)
{
  bool err = true;
  char *name = NULL;
  char *avl_name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  name = strapp(name, csplat_options_get_proj_name(p->options));
  name = strapp(name, "_");
  name = strapp(name, d->st->name);

  avl_name = strapp(avl_name, name);
  avl_name = strapp(avl_name, "_avl");

  emit_source_avl_cmp_node_annotation(f, p, d);

  fprintf(f,
          "int %s_cmp_node_func(%s_node *a, %s_node *b)\n",
          avl_name,
          avl_name,
          avl_name);
  fputs("{\n", f);
  fputs("  int rv = 0;\n", f);
  fputc('\n', f);
  fputs("  if (!a || !b) return 0;\n", f);
  fputc('\n', f);
  fprintf(f,
          "#warning Add or change any %s specific comparison code needed "
          "here, then remove this warning\n",
          name);
  fputc('\n', f);
  fprintf(f, "  rv = memcmp(&a->data, &b->data, sizeof(%s));\n", name);
  fputs("  if (rv < 0) return -1;\n", f);
  fputs("  if (rv > 0) return 1;\n", f);
  fputs("  return 0;\n", f);
  fputs("}\n", f);
  fputc('\n', f);

  err = false;

exit:
  if (name) free(name);
  if (avl_name) free(avl_name);

  return err;
}

static void emit_source_avl_cmp_node_annotation(FILE *f,
                                                csplat_project *p,
                                                csplat_declaration *d)
{
  char *name = NULL;
  char *avl_name = NULL;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  name = strapp(name, csplat_options_get_proj_name(p->options));
  name = strapp(name, "_");
  name = strapp(name, d->st->name);

  avl_name = strapp(avl_name, name);
  avl_name = strapp(avl_name, "_avl");

  switch (csplat_options_get_annotation_type(p->options))
  {
    case csplat_annotation_type_doxygen:
      fputs("  /**\n", f);
      fputs("   *  @brief avl helper function, compares @p a to @p b\n", f);
      fputs("   *\n", f);
      fprintf(f, "   *  @param a - pointer to @a %s_node struct\n", avl_name);
      fprintf(f, "   *  @param b - pointer to @a %s_node struct\n", avl_name);
      fputs("   *\n", f);
      fputs("   *  @return -1 if a<b, 0 if a==b, 1 if a>b\n", f);
      fputs("   */\n", f);
      fputc('\n', f);
      break;

    case csplat_annotation_type_none: break;

    case csplat_annotation_type_plain:
    default:
      fputs("  /*\n", f);
      fputs("   *  avl helper function, compares a to b\n", f);
      fputs("   *\n", f);
      fputs("   *  Parameters\n", f);
      fprintf(f, "   *  a - pointer to %s_node struct\n", avl_name);
      fprintf(f, "   *  b - pointer to %s_node struct\n", avl_name);
      fputs("   *\n", f);
      fputs("   *  Returns\n", f);
      fputs("   *    -1 if a<b, 0 if a==b, 1 if a>b\n", f);
      fputs("   */\n", f);
      fputc('\n', f);
      break;
  }

exit:
  if (name) free(name);
  if (avl_name) free(avl_name);

  return;
}

static char *make_file_name(csplat_project *p,
                            csplat_declaration *d,
                            file_type ft)
{
  char *file_name = NULL;
  csplat_options *opts;

  if (!p || !d || !d->st) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  file_name = strapp(file_name, csplat_options_get_proj_name(opts));
  file_name = strapp(file_name, "-");
  file_name = strapp(file_name, d->st->name);
  file_name = strapp(file_name, "-avl");

  switch (ft)
  {
    case file_type_header: file_name = strapp(file_name, ".h"); break;
    case file_type_source: file_name = strapp(file_name, ".c"); break;
  }

exit:
  return file_name;
}

