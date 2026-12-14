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

/** @file FILENAME.h
 *
 *  @brief DESCRIPTION
 */

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "strapp.h"
#include "copyright.h"
#include "license.h"

#include "gen-tests.h"

#define N_SPACES 2

static void indent(FILE *f, int n);
static void tests(csplat_project *p, csplat_declaration *d);
static char *make_file_name(csplat_project *p, csplat_declaration *d);;
static void emit_annotation(FILE *f, csplat_project *p, csplat_declaration *d);
static void emit_includes(FILE *f, csplat_project *p, csplat_declaration *d);
static void emit_prototypes(FILE *f, csplat_project *p, csplat_declaration *d);
static void emit_globals(FILE *f, csplat_project *p, csplat_declaration *d);
static void emit_code(FILE *f, csplat_project *p, csplat_declaration *d);
static void emit_ut_to_string(FILE *f, csplat_project *p, csplat_declaration *d);
static void emit_ut_from_string(FILE *f, csplat_project *p, csplat_declaration *d);
static void emit_ut_union_new(FILE *f, csplat_project *p, csplat_declaration *d);
static void emit_ut_union_free(FILE *f, csplat_project *p, csplat_declaration *d);
static void emit_ut_union_getters_and_setters(FILE *f,
                                              csplat_project *p,
                                              csplat_declaration *d);
static void emit_ut_union_getter(FILE *f,
                                 csplat_project *p,
                                 csplat_declaration *d,
                                 csplat_member *m);
static void emit_ut_union_setter(FILE *f,
                                 csplat_project *p,
                                 csplat_declaration *d,
                                 csplat_member *m);
static void emit_ut_struct_new(FILE *f, csplat_project *p, csplat_declaration *d);
static void emit_ut_struct_dup(FILE *f, csplat_project *p, csplat_declaration *d);
static void emit_ut_struct_free(FILE *f, csplat_project *p, csplat_declaration *d);
static void emit_ut_struct_getters_and_setters(FILE *f,
                                               csplat_project *p,
                                               csplat_declaration *d);
static void emit_ut_struct_getter(FILE *f,
                                  csplat_project *p,
                                  csplat_declaration *d,
                                  csplat_member *m);
static void emit_ut_struct_setter(FILE *f,
                                  csplat_project *p,
                                  csplat_declaration *d,
                                  csplat_member *m);
static void emit_ut_struct_callbacks(FILE *f,
                                     csplat_project *p,
                                     csplat_declaration *d);
static void emit_ut_struct_callback_new(FILE *f,
                                        csplat_project *p,
                                        csplat_declaration *d);
static void emit_ut_struct_callback_dup(FILE *f,
                                        csplat_project *p,
                                        csplat_declaration *d);
static void emit_ut_struct_callback_free(FILE *f,
                                         csplat_project *p,
                                         csplat_declaration *d);
static void emit_ut_struct_callback_set_members(FILE *f,
                                         csplat_project *p,
                                         csplat_declaration *d);
static void emit_ut_struct_callback_set_member(FILE *f,
                                               csplat_project *p,
                                               csplat_declaration *d,
                                               csplat_member *m);

bool csplat_generate_tests(csplat_project *proj)
{
  bool errors = true;
  int i;
  csplat_declarations *ds;
  csplat_declaration *d;

  ds = proj->declarations;
  if (!ds) goto exit;

  for (i = 0; i < ds->n; i++)
  {
    d = ds->declaration[i];
    if (!d) continue;
    tests(proj, d);
  }

  errors = false;

exit:
  return errors;
}

static void indent(FILE *f, int n)
{
  int i;

  if (!f) return;

  for (i = 0; i < n * N_SPACES; i++) fputc(' ', f);
}

static void tests(csplat_project *p, csplat_declaration *d)
{
  char *out_name = NULL;
  char *tmp;
  csplat_options *opts;
  FILE *outf = NULL;

  if (!p || !d) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  tmp = make_file_name(p, d);
  if (!tmp) goto exit;

  out_name = csplat_strapp(out_name, csplat_options_get_output_dir(opts));
  out_name = csplat_strapp(out_name, "/");
  out_name = csplat_strapp(out_name, tmp);
  free(tmp);

  outf = fopen(out_name, "wb");
  if (!outf) goto exit;

  csplat_copyright_emit(outf, csplat_options_get_copyright(opts));
  csplat_license_emit(outf, csplat_options_get_license_type(opts));
  emit_annotation(outf, p, d);
  emit_includes(outf, p, d);
  emit_prototypes(outf, p, d);
  emit_globals(outf, p, d);
  emit_code(outf, p, d);

exit:
  if (out_name) free(out_name);
  if (outf) fclose(outf);

  return;
}

static char *make_file_name(csplat_project *p, csplat_declaration *d)
{
  char *file_name = NULL;
  csplat_options *opts;

  if (!p || !d) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  file_name = csplat_strapp(file_name, "ut-");
  file_name = csplat_strapp(file_name, csplat_options_get_proj_name(opts));
  file_name = csplat_strapp(file_name, "-");
  file_name = csplat_strapp(file_name, csplat_declaration_get_name(d));
  file_name = csplat_strapp(file_name, ".c");

exit:
  return file_name;
}

static void emit_annotation(FILE *f, csplat_project *p, csplat_declaration *d)
{
  char *fn = NULL;
  csplat_options *opts;

  if (!f || !p || !d) goto exit;

  fn = make_file_name(p, d);
  if (!fn) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  fputs("  /**\n", f);
  fprintf(f, "   *  @file %s\n", fn);
  fputs("   *\n", f);
  fprintf(f,
          "   *  unit test for %s_%s %s\n",
          csplat_options_get_proj_name(opts),
          csplat_declaration_get_name(d),
          csplat_declaration_type_to_string(d->type));
  fputs("   *\n", f);
  fputs("   */\n", f);
  fputc('\n', f);

exit:
  if (fn) free(fn);

  return;
}

static void emit_includes(FILE *f, csplat_project *p, csplat_declaration *d)
{
  csplat_options *opts;

  if (!f || !p || !d) goto exit;

  opts = p->options;
  if (!opts) goto exit;

    /*
     *  includes we always need
     */

  fputs("#include <stdbool.h>\n", f);
  fputs("#include <stdint.h>\n", f);
  fputs("#include <stdlib.h>\n", f);
  fputs("#include <stdio.h>\n", f);
  fputs("#include <string.h>\n", f);
  fputs("#include <getopt.h>\n", f);
  fputc('\n', f);

    /*
     *  declaration type header
     */

  fprintf(f,
          "#include \"%s-%s.h\"\n",
          csplat_options_get_proj_name(opts),
          csplat_declaration_get_name(d));
  fputc('\n', f);

exit:
  return;
}

static void emit_prototypes(FILE *f, csplat_project *p, csplat_declaration *d)
{
  csplat_options *opts;
  csplat_members *ms;
  csplat_member *m;
  int i;

  if (!f || !p || !d) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  switch (d->type)
  {
    case csplat_declaration_type_enum:
      fputs("bool ut_to_string(void);\n", f);
      fputs("bool ut_from_string(void);\n", f);
      break;

    case csplat_declaration_type_union:
      fputs("bool ut_new(void);\n", f);
      fputs("bool ut_free(void);\n", f);
      fputs("bool ut_getters_and_setters(void);\n", f);
      ms = d->un->members;
      if (!ms) break;
      for (i = 0; i < ms->n; i++)
      {
        m = ms->member[i];
        if (!m) continue;
        fprintf(f, "bool ut_get_%s(void);\n", m->name);
        fprintf(f, "bool ut_set_%s(void);\n", m->name);
      }
      break;

    case csplat_declaration_type_struct:
      fputs("bool ut_new(void);\n", f);
      fputs("bool ut_dup(void);\n", f);
      fputs("bool ut_free(void);\n", f);
      fputs("bool ut_getters_and_setters(void);\n", f);
      ms = d->un->members;
      if (!ms) break;
      for (i = 0; i < ms->n; i++)
      {
        m = ms->member[i];
        if (!m) continue;
        fprintf(f, "bool ut_get_%s(void);\n", m->name);
        fprintf(f, "bool ut_set_%s(void);\n", m->name);
      }
      fputs("bool ut_callbacks(void);\n", f);
      fputs("bool ut_new_callback(void);\n", f);
      fputs("bool ut_dup_callback(void);\n", f);
      fputs("bool ut_free_callback(void);\n", f);
      for (i = 0; i < ms->n; i++)
      {
        m = ms->member[i];
        if (!m) continue;
        fprintf(f, "bool ut_set_%s_callback(void);\n", m->name);
      }
      break;

  }
  fputc('\n', f);

exit:
  return;
}

static void emit_globals(FILE *f, csplat_project *p, csplat_declaration *d)
{
  if (!f || !p || !d) goto exit;

  fputs("bool verbose = false;\n", f);
  fputc('\n', f);

exit:
  return;
}

static void emit_code(FILE *f, csplat_project *p, csplat_declaration *d)
{
  csplat_options *opts = NULL;
  char *aggregate_type = "[UNKNOWN]";
  char *name = NULL;

  if (!f || !p || !d) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  switch (d->type)
  {
    case csplat_declaration_type_enum:
      name = d->en->name;
      aggregate_type = "enum";
      break;

    case csplat_declaration_type_union:
      name = d->un->name;
      aggregate_type = "union";
      break;

    case csplat_declaration_type_struct:
      name = d->st->name;
      aggregate_type = "struct";
      break;
  }

  if (!name) goto exit;

  fputs("int main(int argc, char **argv)\n", f);
  fputs("{\n", f);

  fputs("  bool err = false;\n", f);
  fputs("  int c;\n", f);
  fputc('\n', f);

  fputs("  while ((c = getopt(argc, argv, \"v\")) != EOF)\n", f);
  fputs("  {\n", f);
  fputs("    switch (c)\n", f);
  fputs("    {\n", f);
  fputs("      case 'v': verbose = true; break;\n", f);
  fputs("      default: break;\n", f);
  fputs("    }\n", f);
  fputs("  }\n", f);
  fputc('\n', f);

  fprintf(f,
          "  printf(\"unit test for %s %s_%s ...\");\n",
          aggregate_type,
          csplat_options_get_proj_name(opts),
          name);
  fprintf(f, "  if (verbose) fputs(\"\\n\\n\", stdout);\n");
  fputc('\n', f);
          
  switch (d->type)
  {
    case csplat_declaration_type_enum:
      fputs("  err = ut_to_string();\n", f);
      fputs("  err |= ut_from_string();\n", f);
      break;

    case csplat_declaration_type_union:
      fputs("  err = ut_new();\n", f);
      fputs("  err |= ut_free();\n", f);
      fputs("  err |= ut_getters_and_setters();\n", f);
      break;

    case csplat_declaration_type_struct:
      fputs("  err = ut_new();\n", f);
      fputs("  err |= ut_dup();\n", f);
      fputs("  err |= ut_free();\n", f);
      fputs("  err |= ut_getters_and_setters();\n", f);
      fputs("  err |= ut_callbacks();\n", f);
      break;

  }
  fputc('\n', f);

  fprintf(f,
          "  if (verbose) printf(\"\\n%s_%s\");\n",
          csplat_options_get_proj_name(opts),
          name);
  fprintf(f, "  printf(\" %%s\\n\", err ? \"FAILED\" : \"PASSED\");\n");
  fputc('\n', f);

  fputs("exit:\n", f);
  fputs(" return err;\n", f);
  fputs("}\n", f);
  fputc('\n', f);

  switch (d->type)
  {
    case csplat_declaration_type_enum:
      emit_ut_to_string(f, p, d);
      emit_ut_from_string(f, p, d);
      break;

    case csplat_declaration_type_union:
      emit_ut_union_new(f, p, d);
      emit_ut_union_free(f, p, d);
      emit_ut_union_getters_and_setters(f, p, d);
      break;

    case csplat_declaration_type_struct:
      emit_ut_struct_new(f, p, d);
      emit_ut_struct_dup(f, p, d);
      emit_ut_struct_free(f, p, d);
      emit_ut_struct_getters_and_setters(f, p, d);
      emit_ut_struct_callbacks(f, p, d);
      break;
  }

exit:
  return;
}

static void emit_ut_to_string(FILE *f, csplat_project *p, csplat_declaration *d)
{
  csplat_options *opts = NULL;
  csplat_enum *en = NULL;
  csplat_enumerations *es = NULL;
  csplat_enumeration *e = NULL;
  int i;

  if (!f || !p || !d) goto exit;

  if (d->type != csplat_declaration_type_enum) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  en = d->en;
  if (!en) goto exit;

  es = en->enumerations;
  if (!es) goto exit;

  fputs("bool ut_to_string(void)\n", f);
  fputs("{\n", f);
  fprintf(f, "  bool err = false;\n");
  fprintf(f, "  const char *value;\n");
  fputc('\n', f);

  for (i = 0; i < es->n; i++)
  {
    e = es->enumeration[i];
    if (!e) continue;

    fprintf(f,
            "  if (verbose) printf("
            "\"testing %s_%s_type_to_string(%s_%s_type_%s) ... \");\n",
            csplat_options_get_proj_name(opts),
            en->name,
            csplat_options_get_proj_name(opts),
            en->name,
            e->name);

    fprintf(f,
            "  value = %s_%s_type_to_string(%s_%s_type_%s);\n",
            csplat_options_get_proj_name(opts),
            en->name,
            csplat_options_get_proj_name(opts),
            en->name,
            e->name);

    fprintf(f,
            "  err |= strcmp(value, \"%s\") ? true : false;\n",
            e->name);

    fprintf(f,
            "  if (verbose) printf(\"%%s\\n\", "
            "!strcmp(value, \"%s\") ? \"PASSED\" : \"FAILED\");\n",
            e->name);

    if (i < (es->n - 1)) fprintf(f, "\n");
  }

  fputs("  return err;\n", f);
  fputs("}\n", f);
  fputc('\n', f);

exit:
  return;
}

static void emit_ut_from_string(FILE *f, csplat_project *p, csplat_declaration *d)
{
  csplat_options *opts = NULL;
  csplat_enum *en = NULL;
  csplat_enumerations *es = NULL;
  csplat_enumeration *e = NULL;
  int i;

  if (!f || !p || !d) goto exit;

  if (d->type != csplat_declaration_type_enum) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  en = d->en;
  if (!en) goto exit;

  es = en->enumerations;
  if (!es) goto exit;

  fputs("bool ut_from_string(void)\n", f);
  fputs("{\n", f);
  fprintf(f, "  bool err = false;\n");
  fprintf(f,
          "  %s_%s_type value;\n",
          csplat_options_get_proj_name(opts),
          en->name);
  fputc('\n', f);

  for (i = 0; i < es->n; i++)
  {
    e = es->enumeration[i];
    if (!e) continue;

    fprintf(f,
            "  if (verbose) printf("
            "\"testing %s_%s_type_from_string(\\\"%s\\\") ... \");\n",
            csplat_options_get_proj_name(opts),
            en->name,
            e->name);

    fprintf(f,
            "  value = %s_%s_type_from_string(\"%s\");\n",
            csplat_options_get_proj_name(opts),
            en->name,
            e->name);

    fprintf(f,
            "  err |= value != %s_%s_type_%s ? true : false;\n",
            csplat_options_get_proj_name(opts),
            en->name,
            e->name);

    fprintf(f,
            "  if (verbose) printf(\"%%s\\n\", "
            "value == %s_%s_type_%s ? "
            "\"PASSED\" : \"FAILED\");\n",
            csplat_options_get_proj_name(opts),
            en->name,
            e->name);

    if (i < (es->n - 1)) fprintf(f, "\n");
  }

  fputs("  return err;\n", f);
  fputs("}\n", f);
  fputc('\n', f);

exit:
  return;
}

static void emit_ut_union_new(FILE *f, csplat_project *p, csplat_declaration *d)
{
  csplat_options *opts = NULL;
  csplat_union *un = NULL;
  csplat_members *ms = NULL;

  if (!f || !p || !d) goto exit;

  if (d->type != csplat_declaration_type_union) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  un = d->un;
  if (!un) goto exit;

  ms = un->members;
  if (!ms) goto exit;

  fputs("bool ut_new(void)\n", f);
  fputs("{\n", f);
  fprintf(f, "  bool err = false;\n");
  fprintf(f,
          "  %s_%s *un;\n",
          csplat_options_get_proj_name(opts),
          un->name);
  fputc('\n', f);

  fprintf(f,
          "  if (verbose) printf("
          "\"testing %s_%s_new() ... \");\n",
          csplat_options_get_proj_name(opts),
          un->name);

  fprintf(f,
          "  un = %s_%s_new();\n",
          csplat_options_get_proj_name(opts),
          un->name);

  fprintf(f, "  if (!un) err = true;\n");

  fprintf(f,
          "  if (verbose) printf(\"%%s\\n\", un ? \"PASSED\" : \"FAILED\");\n");

  fprintf(f,
          "  if (un) %s_%s_free(un);\n",
          csplat_options_get_proj_name(opts),
          un->name);

  fputc('\n', f);
  fputs("  return err;\n", f);
  fputs("}\n", f);
  fputc('\n', f);

exit:
  return;
}

static void emit_ut_union_free(FILE *f, csplat_project *p, csplat_declaration *d)
{
  csplat_options *opts = NULL;
  csplat_union *un = NULL;
  csplat_members *ms = NULL;

  if (!f || !p || !d) goto exit;

  if (d->type != csplat_declaration_type_union) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  un = d->un;
  if (!un) goto exit;

  ms = un->members;
  if (!ms) goto exit;

  fputs("bool ut_free(void)\n", f);
  fputs("{\n", f);
  fprintf(f, "  bool err = false;\n");
  fprintf(f,
          "  %s_%s *un;\n",
          csplat_options_get_proj_name(opts),
          un->name);
  fputc('\n', f);

  fprintf(f,
          "  if (verbose) printf("
          "\"testing %s_%s_free() ... \");\n",
          csplat_options_get_proj_name(opts),
          un->name);

  fprintf(f,
          "  un = %s_%s_new();\n",
          csplat_options_get_proj_name(opts),
          un->name);

  fprintf(f, "  if (!un) err = true;\n");

  fprintf(f,
          "  if (un) %s_%s_free(un);\n",
          csplat_options_get_proj_name(opts),
          un->name);

  fprintf(f, "  if (verbose) printf(\"PASSED\\n\");\n");

  fputc('\n', f);
  fputs("  return err;\n", f);
  fputs("}\n", f);
  fputc('\n', f);

exit:
  return;
}

static void emit_ut_union_getters_and_setters(FILE *f,
                                              csplat_project *p,
                                              csplat_declaration *d)
{
  csplat_members *ms = NULL;
  csplat_member *m = NULL;
  int i;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_union) goto exit;

  ms = d->un->members;
  if (!ms) goto exit;

  fprintf(f, "bool ut_getters_and_setters(void)\n");
  fputs("{\n", f);
  fputs("  bool err = false;\n", f);
  fputc('\n', f);

  for (i = 0; i < ms->n; i++)
  {
    m = ms->member[i];
    if (!m) continue;
    fprintf(f, "  err |= ut_get_%s();\n", m->name);
    fprintf(f, "  err |= ut_set_%s();\n", m->name);
  }

  fputc('\n', f);
  fputs("  return err;\n", f);
  fputs("}\n", f);
  fputc('\n', f);

  for (i = 0; i < ms->n; i++)
  {
    m = ms->member[i];
    if (!m) continue;
    emit_ut_union_getter(f, p, d, m);
    emit_ut_union_setter(f, p, d, m);
  }

exit:
  return;
}

static void emit_ut_union_getter(FILE *f,
                                 csplat_project *p,
                                 csplat_declaration *d,
                                 csplat_member *m)
{
  csplat_options *opts;
  char *proj_name;
  char *ptr_str = NULL;
  char *arr_str = NULL;
  char *arr_str2 = NULL;
  char *arr_ptr_str = NULL;
  char num_str[25];
  char *idx_var_str = NULL;
  int ndnt = 0;
  int i;

  if (!f || !p || !d || !m) goto exit;
  if (d->type != csplat_declaration_type_union) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  proj_name = csplat_options_get_proj_name(opts);
  if (!proj_name) goto exit;

  memset(num_str, 0, 25);

  fprintf(f, "bool ut_get_%s(void)\n", m->name);
  fputs("{\n", f);
  fputs("  bool err = true;\n", f);
  fprintf(f, "  %s_%s un;\n", proj_name, d->un->name);
  if (m->n_pointers == 1)
  {
    if (m->source == csplat_source_type_primitive)
    {
      if (!strcmp(m->type_name, "char"))
        fprintf(f, "  char *t_str = NULL;\n");
      else
        fprintf(f, "  %s *val = NULL;\n", m->type_name);
    }
    else if (m->source == csplat_source_type_project)
    {
      fprintf(f, "  %s_%s test_item;\n", proj_name, m->type_name);
      fprintf(f, "  %s_%s *thing = NULL;\n", proj_name, m->type_name);
    }
  }
  else if (!m->n_pointers &&
           !m->arrays &&
           (m->source == csplat_source_type_primitive))
    fprintf(f, "  %s val = (%s)0;\n", m->type_name, m->type_name);
  else if (!m->n_pointers &&
           !m->arrays &&
           (m->source == csplat_source_type_project))
  {
    fprintf(f, "  %s_%s test;\n", proj_name, m->type_name);
    fprintf(f, "  %s_%s thing;\n", proj_name, m->type_name);
  }
  else if (m->n_pointers)
  {
    for (i = 0; i < m->n_pointers; i++) ptr_str = csplat_strapp(ptr_str, "*");

    if (m->arrays && m->arrays->n)
    {
      for (i = 0; i < m->arrays->n; i++)
      {
        arr_str = csplat_strapp(arr_str, "[");
        sprintf(num_str, "%d", m->arrays->array[i]->size);
        arr_str = csplat_strapp(arr_str, num_str);
        arr_str = csplat_strapp(arr_str, "]");
        if (i)  /* subscripts for array pointer declarations */
        {
          arr_str2 = csplat_strapp(arr_str2, "[");
          sprintf(num_str, "%d", m->arrays->array[i]->size);
          arr_str2 = csplat_strapp(arr_str2, num_str);
          arr_str2 = csplat_strapp(arr_str2, "]");
        }
        //arr_ptr_str = csplat_strapp(arr_ptr_str, "*");
      }
    }

    if (m->arrays && m->arrays->n)
    {
      if (arr_str2)
      {
        fprintf(f,
                "  %s %s(*val)%s = NULL;\n",
                m->type_name,
                ptr_str ? ptr_str : "",
                arr_str2 ? arr_str2 : "");
      }
      else
      {
        fprintf(f,
                "  %s %s*val = NULL;\n",
                m->type_name,
                ptr_str ? ptr_str : "");
      }
    }
    else
    {
      if (m->source == csplat_source_type_project)
      {
        fprintf(f,
                "  %s_%s %sval = NULL;\n",
                csplat_options_get_proj_name(opts),
                m->type_name,
                ptr_str ? ptr_str : "");
      }
      else
      {
        fprintf(f,
                "  %s %sval = NULL;\n",
                m->type_name,
                ptr_str ? ptr_str : "");
      }
    }
  }
  else if (m->arrays && m->arrays->n)
  {
    for (i = 0; i < m->arrays->n; i++)
    {
      arr_str = csplat_strapp(arr_str, "[");
      sprintf(num_str, "%d", m->arrays->array[i]->size);
      arr_str = csplat_strapp(arr_str, num_str);
      arr_str = csplat_strapp(arr_str, "]");
      if (i)  /* subscripts for array pointer declarations */
      {
        arr_str2 = csplat_strapp(arr_str2, "[");
        sprintf(num_str, "%d", m->arrays->array[i]->size);
        arr_str2 = csplat_strapp(arr_str2, num_str);
        arr_str2 = csplat_strapp(arr_str2, "]");
      }
      //arr_ptr_str = csplat_strapp(arr_ptr_str, "*");
    }

    fprintf(f, "  %s val%s;\n", m->type_name, arr_str ? arr_str : "");

    fprintf(f,
            "  %s (*val_ptr)%s = NULL;\n",
            m->type_name,
            arr_str2 ? arr_str2 : "");

    fprintf(f, "  uint8_t *test_buf = NULL;\n");

    for (i = 0; i < m->arrays->n; i++)
    {
      if (i) idx_var_str = csplat_strapp(idx_var_str, ", ");
      idx_var_str = csplat_strapp(idx_var_str, "i");
      sprintf(num_str, "%d", i + 1);
      idx_var_str = csplat_strapp(idx_var_str, num_str);
    }
    fprintf(f, "  uint8_t %s;\n", idx_var_str);
  }

  fputc('\n', f);

  fprintf(f, "  memset(&un, 0, sizeof(%s_%s));\n", proj_name, d->un->name);

  fputc('\n', f);

  fprintf(f,
          "  if (verbose) printf("
          "\"testing %s_%s_get_%s() ... \");\n",
          proj_name,
          d->un->name,
          m->name);
  fputc('\n', f);

    /*
     *  actual test code for each type fingerprint
     */

  if (m->n_pointers) /* pointer(s) to type */
  {
    if (m->n_pointers == 1)  /* single level pointer, do something useful */
    {
      if (m->source == csplat_source_type_primitive)
      {
        if (!strcmp(m->type_name, "char"))
        {
          fprintf(f, "  un.%s = \"test\";\n", m->name);
          fprintf(f, "  t_str = %s_%s_get_%s(&un);\n",
                  proj_name,
                  d->un->name,
                  m->name);
          fprintf(f, "  if (!strcmp(t_str, \"test\")) err = false;\n");
        }
        else
        {
          fprintf(f, "  un.%s = (%s *)1;\n", m->name, m->type_name);
          fprintf(f,
                  "  un.%s = (%s *)1;\n",
                  m->name,
                  m->type_name);
          fprintf(f,
                  "  val = %s_%s_get_%s(&un);\n",
                  proj_name,
                  d->un->name,
                  m->name);
          fprintf(f, "  if (val == (%s *)1) err = false;\n", m->type_name);
        }
      }
      else if (m->source == csplat_source_type_project)
      {
        fprintf(f,
                "  un.%s = %s_%s_new();\n",
                m->name,
                proj_name,
                m->type_name);
                
        fprintf(f,
                "  memset(&test_item, 1, sizeof(%s_%s));\n",
                proj_name,
                m->type_name);

        fprintf(f,
                "  memcpy(un.%s, &test_item, sizeof(%s_%s));\n",
                m->name,
                proj_name,
                m->type_name);

        fprintf(f,
                "  thing = %s_%s_get_%s(&un);\n",
                proj_name,
                d->un->name,
                m->name);

        fprintf(f,
                "  if (!memcmp(thing, &test_item, sizeof(%s_%s)))\n",
                proj_name,
                m->type_name);

        fprintf(f, "    err = false;\n");
      }
      else
      {
        fprintf(f, "if (verbose)\n");
        fprintf(f,
                "    fprintf(stderr, \"%s_%s.%s is pointer to external type "
                "that can not be tested\\n\");\n",
                proj_name,
                d->un->name,
                m->name);
        fprintf(f, "  err = false;\n");
      }
    }
    else /* multi-level pointer */
    {
      if (m->source == csplat_source_type_project)
      {
        fprintf(f,
                "  un.%s = (%s_%s%s%s%s)1;\n",
                m->name,
                csplat_options_get_proj_name(opts),
                m->type_name,
                ptr_str || arr_str ? " " : "",
                ptr_str ? ptr_str : "",
                arr_str ? arr_str : "");
      }
      else
      {
        fprintf(f,
                "  un.%s = (%s%s%s%s)1;\n",
                m->name,
                m->type_name,
                ptr_str || arr_str ? " " : "",
                ptr_str ? ptr_str : "",
                arr_str ? arr_str : "");
      }
      fprintf(f,
              "  val = %s_%s_get_%s(&un);\n",
              proj_name,
              d->un->name,
              m->name);
      if (m->source == csplat_source_type_project)
      {
        fprintf(f,
                "  if (val == (%s_%s%s%s%s)1) err = false;\n",
                csplat_options_get_proj_name(opts),
                m->type_name,
                ptr_str || arr_str ? " " : "",
                ptr_str ? ptr_str : "",
                arr_str ? arr_str : "");
      }
      else
      {
        fprintf(f,
                "  if (val == (%s%s%s%s)1) err = false;\n",
                m->type_name,
                ptr_str || arr_str ? " " : "",
                ptr_str ? ptr_str : "",
                arr_str ? arr_str : "");
      }
    }
  }
  else if (m->arrays && m->arrays->n) /* array type*/
  {
    ndnt = 1;

    indent(f, ndnt);
    fprintf(f,
            "test_buf = malloc(sizeof(%s));\n",
            m->type_name);
    for (i = 0; i < m->arrays->n; i++)
    {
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

    if (arr_str) free(arr_str);
    if (arr_str2) free(arr_str2);

    arr_str = NULL;
    arr_str2 = NULL;
    for (i = 0; i < m->arrays->n; i++)
    {
      arr_str = csplat_strapp(arr_str, "[i");
      sprintf(num_str, "%d", i + 1);
      arr_str = csplat_strapp(arr_str, num_str);
      arr_str = csplat_strapp(arr_str, "]");
      if (i)
      {
        arr_str2 = csplat_strapp(arr_str2, "[i");
        sprintf(num_str, "%d", i + 1);
        arr_str2 = csplat_strapp(arr_str2, num_str);
        arr_str2 = csplat_strapp(arr_str2, "]");
      }
    }

    indent(f, ndnt);
    fprintf(f,
            "memset(test_buf, (uint8_t)i%d, sizeof(%s));\n",
            i,
            m->type_name);

    indent(f, ndnt);
    fprintf(f,
            "memcpy(&un.%s%s, test_buf, sizeof(%s));\n",
            m->name,
            arr_str ? arr_str : "",
            m->type_name);

    indent(f, ndnt);
    fprintf(f,
            "val_ptr = %s_%s_get_%s(&un);\n",
            proj_name,
            d->un->name,
            m->name);

    indent(f, ndnt);
    fprintf(f,
            "if (memcmp(&val_ptr%s, &un.%s%s, sizeof(%s)))\n",
            arr_str ? arr_str : "",
            m->name,
            arr_str ? arr_str : "",
            m->type_name);

    ++ndnt;

    indent(f, ndnt);
    fprintf(f, "goto error;\n");

    if (arr_str) free(arr_str);
    arr_str = NULL;

    --ndnt;
    --ndnt;

    for (i = 0; i < m->arrays->n; i++)
    {
      indent(f, ndnt);
      fprintf(f, "}\n");
      --ndnt;
    }
    ++ndnt;

    indent(f, ndnt);
    fprintf(f, "err = false;\n");

    fputc('\n', f);
    fprintf(f, "error:\n");

    indent(f, ndnt);
    fprintf(f, "free(test_buf);\n");
  }
  else /* concrete type */
  {
    switch (m->source)
    {
      case csplat_source_type_primitive:
        fprintf(f,
                "  un.%s = (%s)1;\n",
                m->name,
                m->type_name);
        fprintf(f,
                "  val = %s_%s_get_%s(&un);\n",
                proj_name,
                d->un->name,
                m->name);
        fprintf(f, "  if (val == (%s)1) err = false;\n", m->type_name);
        break;

      case csplat_source_type_project:
        fprintf(f,
                "  memset(&test, 1, sizeof(%s_%s));\n",
                proj_name,
                m->type_name);
        fprintf(f,
                "  memset(&un.%s, 1, sizeof(%s_%s));\n",
                m->name,
                proj_name,
                m->type_name);
        fprintf(f,
                "  thing = %s_%s_get_%s(&un);\n",
                proj_name,
                d->un->name,
                m->name);
        fprintf(f,
                "  if (!memcmp(&test, &thing, sizeof(%s_%s)))",
                proj_name,
                m->type_name);
        fprintf(f, " err = false;\n");
        break;

      case csplat_source_type_external:
        fprintf(f, "if (verbose)\n");
        fprintf(f,
                "    fprintf(stderr, \"%s_%s.%s is external type that "
                "can not be tested\\n\");\n",
                proj_name,
                d->un->name,
                m->name);
        fprintf(f, "  err = false;\n");
        break;

      default:
        fprintf(f, "  fprintf(stderr, \"UNKNOWN TYPE\\n\");\n");
        break;
    }
  }

  fputc('\n', f);

  fprintf(f,
          "  if (verbose) "
          "printf(\"%%s\\n\", err ? \"FAILED\" : \"PASSED\");\n");

  fputc('\n', f);
  fputs("  return err;\n", f);
  fputs("}\n", f);
  fputc('\n', f);

exit:
  if (ptr_str) free(ptr_str);
  if (arr_str) free(arr_str);
  if (arr_str2) free(arr_str2);
  if (arr_ptr_str) free(arr_ptr_str);
  if (idx_var_str) free(idx_var_str);

  return;
}

static void emit_ut_union_setter(FILE *f,
                                 csplat_project *p,
                                 csplat_declaration *d,
                                 csplat_member *m)
{
  csplat_options *opts;
  char *proj_name;
  char *ptr_str = NULL;
  char *arr_str = NULL;
  char *arr_str2 = NULL;
  char num_str[25];
  char *idx_var_str = NULL;
  int ndnt = 0;
  int i;

  if (!f || !p || !d || !m) goto exit;
  if (d->type != csplat_declaration_type_union) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  proj_name = csplat_options_get_proj_name(opts);
  if (!proj_name) goto exit;

  memset(num_str, 0, 25);

  fprintf(f, "bool ut_set_%s(void)\n", m->name);
  fputs("{\n", f);
  fputs("  bool err = true;\n", f);
  fprintf(f, "  %s_%s un;\n", proj_name, d->un->name);

  if (m->n_pointers == 1)
  {
    if (m->source == csplat_source_type_primitive)
    {
      if (strcmp(m->type_name, "char"))
        fprintf(f, "  %s *val = NULL;\n", m->type_name);
    }
  }
  else if (!m->n_pointers &&
           !m->arrays &&
           (m->source == csplat_source_type_project))
  {
    fprintf(f, "  %s_%s test;\n", proj_name, m->type_name);
  }
  else if (m->n_pointers)
  {
    for (i = 0; i < m->n_pointers; i++) ptr_str = csplat_strapp(ptr_str, "*");

    if (m->arrays && m->arrays->n)
    {
      for (i = 0; i < m->arrays->n; i++)
      {
        arr_str = csplat_strapp(arr_str, "[");
        sprintf(num_str, "%d", m->arrays->array[i]->size);
        arr_str = csplat_strapp(arr_str, num_str);
        arr_str = csplat_strapp(arr_str, "]");
        if (i)
        {
          arr_str2 = csplat_strapp(arr_str2, "[");
          sprintf(num_str, "%d", m->arrays->array[i]->size);
          arr_str2 = csplat_strapp(arr_str2, num_str);
          arr_str2 = csplat_strapp(arr_str2, "]");
        }
      }
    }

    if (m->arrays && m->arrays->n)
    {
      fprintf(f,
              "  %s %sval%s = NULL;\n",
              m->type_name,
              ptr_str ? ptr_str : "",
              arr_str ? arr_str : "");
    }
    else
    {
      if (m->source == csplat_source_type_project)
      {
        fprintf(f,
                "  %s_%s %sval = NULL;\n",
                csplat_options_get_proj_name(opts),
                m->type_name,
                ptr_str ? ptr_str : "");
      }
      else
      {
        fprintf(f,
                "  %s %sval = NULL;\n",
                m->type_name,
                ptr_str ? ptr_str : "");
      }
    }
  }
  else if (m->arrays && m->arrays->n)
  {
    for (i = 0; i < m->arrays->n; i++)
    {
      arr_str = csplat_strapp(arr_str, "[");
      sprintf(num_str, "%d", m->arrays->array[i]->size);
      arr_str = csplat_strapp(arr_str, num_str);
      arr_str = csplat_strapp(arr_str, "]");
      if (i)
      {
        arr_str2 = csplat_strapp(arr_str2, "[");
        sprintf(num_str, "%d", m->arrays->array[i]->size);
        arr_str2 = csplat_strapp(arr_str2, num_str);
        arr_str2 = csplat_strapp(arr_str2, "]");
      }
    }

    fprintf(f, "  %s val%s;\n", m->type_name, arr_str ? arr_str : "");

    fprintf(f,
            "  %s (*val_ptr)%s = NULL;\n",
            m->type_name,
            arr_str2 ? arr_str2 : "");

    fprintf(f, "  uint8_t *test_buf = NULL;\n");

    for (i = 0; i < m->arrays->n; i++)
    {
      if (i) idx_var_str = csplat_strapp(idx_var_str, ", ");
      idx_var_str = csplat_strapp(idx_var_str, "i");
      sprintf(num_str, "%d", i + 1);
      idx_var_str = csplat_strapp(idx_var_str, num_str);
    }
    fprintf(f, "  uint8_t %s;\n", idx_var_str);
  }

  fputc('\n', f);

  fprintf(f, "  memset(&un, 0, sizeof(%s_%s));\n", proj_name, d->un->name);

  fputc('\n', f);

  fprintf(f,
          "  if (verbose) printf(\"testing %s_%s_set_%s() ... \");\n",
          proj_name,
          d->un->name,
          m->name);
  fputc('\n', f);

  if (m->n_pointers) /* pointer(s) to type */
  {
    if (m->n_pointers == 1)  /* single level pointer, do something useful */
    {
      if (m->source == csplat_source_type_primitive)
      {
        if (!strcmp(m->type_name, "char"))
        {
          fprintf(f, "  %s_%s_set_%s(&un, \"test\");\n",
                  proj_name,
                  d->un->name,
                  m->name);
          fprintf(f,
                  "  if (!strcmp(un.%s, \"test\")) err = false;\n",
                  m->name);
        }
        else
        {
          fprintf(f,
                  "  %s_%s_set_%s(&un, (%s *)1);\n",
                  proj_name,
                  d->un->name,
                  m->name,
                  m->type_name);
          fprintf(f,
                  "  if (un.%s == (%s *)1) err = false;\n",
                  m->name,
                  m->type_name);
        }
      }
      else if (m->source == csplat_source_type_project)
      {
        fprintf(f,
                "  %s_%s_set_%s(&un, (%s_%s *)1);\n",
                proj_name,
                d->un->name,
                m->name,
                proj_name,
                m->type_name);

        fprintf(f,
                "  if (un.%s == (%s_%s *)1)\n",
                m->name,
                proj_name,
                m->type_name);

        fprintf(f, "    err = false;\n");
      }
      else
      {
        fprintf(f, "if (verbose)\n");
        fprintf(f,
                "    fprintf(stderr, \"%s_%s.%s is pointer to external type "
                "that can not be tested\\n\");\n",
                proj_name,
                d->un->name,
                m->name);
        fprintf(f, "  err = false;\n");
      }
    }
    else /* multi-level pointer */
    {
      if (m->source == csplat_source_type_project)
      {
        fprintf(f,
                "  %s_%s_set_%s(&un, (%s_%s%s%s%s)1);\n",
                proj_name,
                d->un->name,
                m->name,
                proj_name,
                m->type_name,
                ptr_str || arr_str ? " " : "",
                ptr_str ? ptr_str : "",
                arr_str ? arr_str : "");
        fprintf(f,
                "  if (un.%s == (%s_%s%s%s%s)1) err = false;\n",
                m->name,
                proj_name,
                m->type_name,
                ptr_str || arr_str ? " " : "",
                ptr_str ? ptr_str : "",
                arr_str ? arr_str : "");
      }
      else
      {
        fprintf(f,
                "  %s_%s_set_%s(&un, (%s%s%s%s)1);\n",
                proj_name,
                d->un->name,
                m->name,
                m->type_name,
                ptr_str || arr_str ? " " : "",
                ptr_str ? ptr_str : "",
                arr_str ? arr_str : "");
        fprintf(f,
                "  if (un.%s == (%s%s%s%s)1) err = false;\n",
                m->name,
                m->type_name,
                ptr_str || arr_str ? " " : "",
                ptr_str ? ptr_str : "",
                arr_str ? arr_str : "");
      }
    }
  }
  else if (m->arrays && m->arrays->n) /* array type*/
  {
    ndnt = 1;

    indent(f, ndnt);
    fprintf(f,
            "test_buf = malloc(sizeof(uint8_t) * sizeof(%s));\n",
            m->type_name);

    fputc('\n', f);

    for (i = 0; i < m->arrays->n; i++)
    {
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

    if (arr_str) free(arr_str);

    arr_str = NULL;
    for (i = 0; i < m->arrays->n; i++)
    {
      arr_str = csplat_strapp(arr_str, "[i");
      sprintf(num_str, "%d", i + 1);
      arr_str = csplat_strapp(arr_str, num_str);
      arr_str = csplat_strapp(arr_str, "]");
    }

    indent(f, ndnt);
    fprintf(f,
            "memset(&val%s, (uint8_t)i%d, sizeof(uint8_t) * sizeof(%s));\n",
            arr_str,
            i,
            m->type_name);

    if (arr_str) free(arr_str);
    arr_str = NULL;

    --ndnt;

    for (i = 0; i < m->arrays->n; i++)
    {
      indent(f, ndnt);
      fprintf(f, "}\n");
      --ndnt;
    }
    ++ndnt;

    indent(f, ndnt);
    fprintf(f, "%s_%s_set_%s(&un, val);\n",
            proj_name,
            d->un->name,
            m->name);

    for (i = 0; i < m->arrays->n; i++)
    {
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

    if (arr_str) free(arr_str);

    arr_str = NULL;
    for (i = 0; i < m->arrays->n; i++)
    {
      arr_str = csplat_strapp(arr_str, "[i");
      sprintf(num_str, "%d", i + 1);
      arr_str = csplat_strapp(arr_str, num_str);
      arr_str = csplat_strapp(arr_str, "]");
    }

    indent(f, ndnt);
    fprintf(f,
            "memset(test_buf, (uint8_t)i%d, sizeof(uint8_t) * sizeof(%s));\n",
            i,
            m->type_name);

    indent(f, ndnt);
    fprintf(f,
            "if (memcmp(&un.%s%s, test_buf, sizeof(uint8_t) * sizeof(%s)))\n",
            m->name,
            arr_str,
            m->type_name);

    if (arr_str) free(arr_str);
    arr_str = NULL;

    ++ndnt;
    indent(f, ndnt);
    fprintf(f, "goto error;\n");
    --ndnt;

    --ndnt;

    for (i = 0; i < m->arrays->n; i++)
    {
      indent(f, ndnt);
      fprintf(f, "}\n");
      --ndnt;
    }
    ++ndnt;

    fputc('\n', f);

    indent(f, ndnt);
    fprintf(f, "err = false;\n");

    fputc('\n', f);
    fprintf(f, "error:\n");

    indent(f, ndnt);
    fprintf(f, "free(test_buf);\n");
  }
  else /* concrete type */
  {
    switch (m->source)
    {
      case csplat_source_type_primitive:
        fprintf(f,
                "  %s_%s_set_%s(&un, (%s)1);\n",
                proj_name,
                d->un->name,
                m->name,
                m->type_name);
        fprintf(f,
                "  if (un.%s == (%s)1) err = false;\n",
                m->name,
                m->type_name);
        break;

      case csplat_source_type_project:
        fprintf(f,
                "  memset(&test, 1, sizeof(%s_%s));\n",
                proj_name,
                m->type_name);
        fprintf(f,
                "  %s_%s_set_%s(&un, test);\n",
                proj_name,
                d->un->name,
                m->name);
        fprintf(f,
                "  if (!memcmp(&un.%s, &test, sizeof(%s_%s)))",
                m->name,
                proj_name,
                m->type_name);
        fprintf(f, " err = false;\n");
        break;

      case csplat_source_type_external:
        fprintf(f, "if (verbose)\n");
        fprintf(f,
                "    fprintf(stderr, \"%s_%s.%s is external type that "
                "can not be tested\\n\");\n",
                proj_name,
                d->un->name,
                m->name);
        fprintf(f, "  err = false;\n");
        break;

      default:
        fprintf(f, "  fprintf(stderr, \"UNKNOWN TYPE\\n\");\n");
        break;
    }
  }

  fputc('\n', f);

  fprintf(f,
          "  if (verbose) "
          "printf(\"%%s\\n\", err ? \"FAILED\" : \"PASSED\");\n");

  fputc('\n', f);
  fputs("  return err;\n", f);
  fputs("}\n", f);
  fputc('\n', f);

exit:
  if (ptr_str) free(ptr_str);
  if (arr_str) free(arr_str);
  if (idx_var_str) free(idx_var_str);

  return;
}

static void emit_ut_struct_new(FILE *f, csplat_project *p, csplat_declaration *d)
{
  csplat_options *opts = NULL;
  csplat_struct *st = NULL;
  csplat_members *ms = NULL;

  if (!f || !p || !d) goto exit;

  if (d->type != csplat_declaration_type_struct) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  st = d->st;
  if (!st) goto exit;

  ms = st->members;
  if (!ms) goto exit;

  fputs("bool ut_new(void)\n", f);
  fputs("{\n", f);
  fprintf(f, "  bool err = false;\n");
  fprintf(f,
          "  %s_%s *st;\n",
          csplat_options_get_proj_name(opts),
          st->name);
  fputc('\n', f);

  fprintf(f,
          "  if (verbose) printf("
          "\"testing %s_%s_new() ... \");\n",
          csplat_options_get_proj_name(opts),
          st->name);

  fprintf(f,
          "  st = %s_%s_new();\n",
          csplat_options_get_proj_name(opts),
          st->name);

  fprintf(f, "  if (!st) err = true;\n");

  fprintf(f,
          "  if (verbose) printf(\"%%s\\n\", st ? \"PASSED\" : \"FAILED\");\n");

  fprintf(f,
          "  if (st) %s_%s_free(st);\n",
          csplat_options_get_proj_name(opts),
          st->name);

  fputc('\n', f);
  fputs("  return err;\n", f);
  fputs("}\n", f);
  fputc('\n', f);

exit:
  return;
}

static void emit_ut_struct_dup(FILE *f, csplat_project *p, csplat_declaration *d)
{
  csplat_options *opts = NULL;
  csplat_struct *st = NULL;
  csplat_members *ms = NULL;

  if (!f || !p || !d) goto exit;

  if (d->type != csplat_declaration_type_struct) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  st = d->st;
  if (!st) goto exit;

  ms = st->members;
  if (!ms) goto exit;

  fputs("bool ut_dup(void)\n", f);
  fputs("{\n", f);
  fprintf(f, "  bool err = false;\n");
  fprintf(f,
          "  %s_%s ost;\n",
          csplat_options_get_proj_name(opts),
          st->name);
  fprintf(f,
          "  %s_%s *dst;\n",
          csplat_options_get_proj_name(opts),
          st->name);
  fputc('\n', f);

  fprintf(f,
          "  if (verbose) printf("
          "\"testing %s_%s_dup() ... \");\n",
          csplat_options_get_proj_name(opts),
          st->name);

  fprintf(f,
          "  memset(&ost, 0, sizeof(%s_%s));\n",
          csplat_options_get_proj_name(opts),
          st->name);

  fprintf(f,
          "  dst = %s_%s_dup(&ost);\n",
          csplat_options_get_proj_name(opts),
          st->name);

  fprintf(f, "  if (!dst) err = true;\n");

  fprintf(f,
          "  else if (memcmp(dst, &ost, sizeof(%s_%s))) err = true;\n",
          csplat_options_get_proj_name(opts),
          st->name);

  fprintf(f,
          "  if (verbose) printf(\"%%s\\n\", !err ? \"PASSED\" : \"FAILED\");\n");

  fprintf(f,
          "  if (dst) %s_%s_free(dst);\n",
          csplat_options_get_proj_name(opts),
          st->name);

  fputc('\n', f);
  fputs("  return err;\n", f);
  fputs("}\n", f);
  fputc('\n', f);

exit:
  return;
}

static void emit_ut_struct_free(FILE *f, csplat_project *p, csplat_declaration *d)
{
  csplat_options *opts = NULL;
  csplat_struct *st = NULL;
  csplat_members *ms = NULL;

  if (!f || !p || !d) goto exit;

  if (d->type != csplat_declaration_type_struct) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  st = d->st;
  if (!st) goto exit;

  ms = st->members;
  if (!ms) goto exit;

  fputs("bool ut_free(void)\n", f);
  fputs("{\n", f);
  fprintf(f, "  bool err = false;\n");
  fprintf(f,
          "  %s_%s *st;\n",
          csplat_options_get_proj_name(opts),
          st->name);
  fputc('\n', f);

  fprintf(f,
          "  if (verbose) printf(\"testing %s_%s_free() ... \");\n",
          csplat_options_get_proj_name(opts),
          st->name);

  fprintf(f,
          "  st = %s_%s_new();\n",
          csplat_options_get_proj_name(opts),
          st->name);

  fprintf(f, "  if (!st) err = true;\n");

  fprintf(f,
          "  if (st) %s_%s_free(st);\n",
          csplat_options_get_proj_name(opts),
          st->name);

  fprintf(f, "  if (verbose) printf(\"PASSED\\n\");\n");

  fputc('\n', f);
  fputs("  return err;\n", f);
  fputs("}\n", f);
  fputc('\n', f);

exit:
  return;
}

static void emit_ut_struct_getters_and_setters(FILE *f,
                                               csplat_project *p,
                                               csplat_declaration *d)
{
  csplat_members *ms = NULL;
  csplat_member *m = NULL;
  int i;

  if (!f || !p || !d) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;

  ms = d->un->members;
  if (!ms) goto exit;

  fprintf(f, "bool ut_getters_and_setters(void)\n");
  fputs("{\n", f);
  fputs("  bool err = false;\n", f);
  fputc('\n', f);

  for (i = 0; i < ms->n; i++)
  {
    m = ms->member[i];
    if (!m) continue;
    fprintf(f, "  err |= ut_get_%s();\n", m->name);
    fprintf(f, "  err |= ut_set_%s();\n", m->name);
  }

  fputc('\n', f);
  fputs("  return err;\n", f);
  fputs("}\n", f);
  fputc('\n', f);

  for (i = 0; i < ms->n; i++)
  {
    m = ms->member[i];
    if (!m) continue;
    emit_ut_struct_getter(f, p, d, m);
    emit_ut_struct_setter(f, p, d, m);
  }

exit:
  return;
}

static void emit_ut_struct_getter(FILE *f,
                                  csplat_project *p,
                                  csplat_declaration *d,
                                  csplat_member *m)
{
  csplat_options *opts;
  char *proj_name;
  char *ptr_str = NULL;
  char *arr_str = NULL;
  char *arr_str2 = NULL;
  char *arr_ptr_str = NULL;
  char num_str[25];
  char *idx_var_str = NULL;
  int ndnt = 0;
  int i;

  if (!f || !p || !d || !m) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  proj_name = csplat_options_get_proj_name(opts);
  if (!proj_name) goto exit;

  memset(num_str, 0, 25);

  fprintf(f, "bool ut_get_%s(void)\n", m->name);
  fputs("{\n", f);
  fputs("  bool err = true;\n", f);
  fprintf(f, "  %s_%s st;\n", proj_name, d->st->name);
  if (m->n_pointers == 1)
  {
    if (m->source == csplat_source_type_primitive)
    {
      if (!strcmp(m->type_name, "char"))
        fprintf(f, "  char *t_str = NULL;\n");
      else
        fprintf(f, "  %s *val = NULL;\n", m->type_name);
    }
    else if (m->source == csplat_source_type_project)
    {
      fprintf(f, "  %s_%s test_item;\n", proj_name, m->type_name);
      fprintf(f, "  %s_%s *thing = NULL;\n", proj_name, m->type_name);
    }
  }
  else if (!m->n_pointers &&
           !m->arrays &&
           (m->source == csplat_source_type_primitive))
    fprintf(f, "  %s val = (%s)0;\n", m->type_name, m->type_name);
  else if (!m->n_pointers &&
           !m->arrays &&
           (m->source == csplat_source_type_project))
  {
    fprintf(f, "  %s_%s test;\n", proj_name, m->type_name);
    fprintf(f, "  %s_%s thing;\n", proj_name, m->type_name);
  }
  else if (m->n_pointers)
  {
    for (i = 0; i < m->n_pointers; i++) ptr_str = csplat_strapp(ptr_str, "*");

    if (m->arrays && m->arrays->n)
    {
      for (i = 0; i < m->arrays->n; i++)
      {
        arr_str = csplat_strapp(arr_str, "[");
        sprintf(num_str, "%d", m->arrays->array[i]->size);
        arr_str = csplat_strapp(arr_str, num_str);
        arr_str = csplat_strapp(arr_str, "]");
        if (i)  /* subscripts for array pointer declarations */
        {
          arr_str2 = csplat_strapp(arr_str2, "[");
          sprintf(num_str, "%d", m->arrays->array[i]->size);
          arr_str2 = csplat_strapp(arr_str2, num_str);
          arr_str2 = csplat_strapp(arr_str2, "]");
        }
      }
    }

    if (m->arrays && m->arrays->n)
    {
      if (arr_str2)
      {
        fprintf(f,
                "  %s %s(*val)%s = NULL;\n",
                m->type_name,
                ptr_str ? ptr_str : "",
                arr_str2 ? arr_str2 : "");
      }
      else
      {
        fprintf(f,
                "  %s %s*val = NULL;\n",
                m->type_name,
                ptr_str ? ptr_str : "");
      }
    }
    else
    {
      if (m->source == csplat_source_type_project)
      {
        fprintf(f,
                "  %s_%s %sval = NULL;\n",
                csplat_options_get_proj_name(opts),
                m->type_name,
                ptr_str ? ptr_str : "");
      }
      else
      {
        fprintf(f,
                "  %s %sval = NULL;\n",
                m->type_name,
                ptr_str ? ptr_str : "");
      }
    }
  }
  else if (m->arrays && m->arrays->n)
  {
    for (i = 0; i < m->arrays->n; i++)
    {
      arr_str = csplat_strapp(arr_str, "[");
      sprintf(num_str, "%d", m->arrays->array[i]->size);
      arr_str = csplat_strapp(arr_str, num_str);
      arr_str = csplat_strapp(arr_str, "]");
      if (i)  /* subscripts for array pointer declarations */
      {
        arr_str2 = csplat_strapp(arr_str2, "[");
        sprintf(num_str, "%d", m->arrays->array[i]->size);
        arr_str2 = csplat_strapp(arr_str2, num_str);
        arr_str2 = csplat_strapp(arr_str2, "]");
      }
      //arr_ptr_str = csplat_strapp(arr_ptr_str, "*");
    }

    fprintf(f, "  %s val%s;\n", m->type_name, arr_str ? arr_str : "");

    fprintf(f,
            "  %s (*val_ptr)%s = NULL;\n",
            m->type_name,
            arr_str2 ? arr_str2 : "");

    fprintf(f, "  uint8_t *test_buf = NULL;\n");

    for (i = 0; i < m->arrays->n; i++)
    {
      if (i) idx_var_str = csplat_strapp(idx_var_str, ", ");
      idx_var_str = csplat_strapp(idx_var_str, "i");
      sprintf(num_str, "%d", i + 1);
      idx_var_str = csplat_strapp(idx_var_str, num_str);
    }
    fprintf(f, "  uint8_t %s;\n", idx_var_str);
  }

  fputc('\n', f);

  fprintf(f, "  memset(&st, 0, sizeof(%s_%s));\n", proj_name, d->st->name);

  fputc('\n', f);

  fprintf(f,
          "  if (verbose) printf("
          "\"testing %s_%s_get_%s() ... \");\n",
          proj_name,
          d->st->name,
          m->name);
  fputc('\n', f);

    /*
     *  actual test code for each type fingerprint
     */

  if (m->n_pointers) /* pointer(s) to type */
  {
    if (m->n_pointers == 1)  /* single level pointer, do something useful */
    {
      if (m->source == csplat_source_type_primitive)
      {
        if (!strcmp(m->type_name, "char"))
        {
          fprintf(f, "  st.%s = \"test\";\n", m->name);
          fprintf(f, "  t_str = %s_%s_get_%s(&st);\n",
                  proj_name,
                  d->st->name,
                  m->name);
          fprintf(f, "  if (!strcmp(t_str, \"test\")) err = false;\n");
        }
        else
        {
          fprintf(f, "  st.%s = (%s *)1;\n", m->name, m->type_name);
          fprintf(f,
                  "  st.%s = (%s *)1;\n",
                  m->name,
                  m->type_name);
          fprintf(f,
                  "  val = %s_%s_get_%s(&st);\n",
                  proj_name,
                  d->st->name,
                  m->name);
          fprintf(f, "  if (val == (%s *)1) err = false;\n", m->type_name);
        }
      }
      else if (m->source == csplat_source_type_project)
      {
        fprintf(f,
                "  st.%s = %s_%s_new();\n",
                m->name,
                proj_name,
                m->type_name);
                
        fprintf(f,
                "  memset(&test_item, 1, sizeof(%s_%s));\n",
                proj_name,
                m->type_name);

        fprintf(f,
                "  memcpy(st.%s, &test_item, sizeof(%s_%s));\n",
                m->name,
                proj_name,
                m->type_name);

        fprintf(f,
                "  thing = %s_%s_get_%s(&st);\n",
                proj_name,
                d->st->name,
                m->name);

        fprintf(f,
                "  if (!memcmp(thing, &test_item, sizeof(%s_%s)))\n",
                proj_name,
                m->type_name);

        fprintf(f, "    err = false;\n");
      }
      else
      {
        fprintf(f, "if (verbose)\n");
        fprintf(f,
                "    fprintf(stderr, \"%s_%s.%s is pointer to external type "
                "that can not be tested\\n\");\n",
                proj_name,
                d->st->name,
                m->name);
        fprintf(f, "  err = false;\n");
      }
    }
    else /* multi-level pointer */
    {
      if (m->source == csplat_source_type_project)
      {
        fprintf(f,
                "  st.%s = (%s_%s%s%s%s)1;\n",
                m->name,
                csplat_options_get_proj_name(opts),
                m->type_name,
                ptr_str || arr_str ? " " : "",
                ptr_str ? ptr_str : "",
                arr_str ? arr_str : "");
      }
      else
      {
        fprintf(f,
                "  st.%s = (%s%s%s%s)1;\n",
                m->name,
                m->type_name,
                ptr_str || arr_str ? " " : "",
                ptr_str ? ptr_str : "",
                arr_str ? arr_str : "");
      }
      fprintf(f,
              "  val = %s_%s_get_%s(&st);\n",
              proj_name,
              d->st->name,
              m->name);
      if (m->source == csplat_source_type_project)
      {
        fprintf(f,
                "  if (val == (%s_%s%s%s%s)1) err = false;\n",
                csplat_options_get_proj_name(opts),
                m->type_name,
                ptr_str || arr_str ? " " : "",
                ptr_str ? ptr_str : "",
                arr_str ? arr_str : "");
      }
      else
      {
        fprintf(f,
                "  if (val == (%s%s%s%s)1) err = false;\n",
                m->type_name,
                ptr_str || arr_str ? " " : "",
                ptr_str ? ptr_str : "",
                arr_str ? arr_str : "");
      }
    }
  }
  else if (m->arrays && m->arrays->n) /* array type*/
  {
    ndnt = 1;

    indent(f, ndnt);
    fprintf(f,
            "test_buf = malloc(sizeof(%s));\n",
            m->type_name);
    for (i = 0; i < m->arrays->n; i++)
    {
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

    if (arr_str) free(arr_str);
    if (arr_str2) free(arr_str2);

    arr_str = NULL;
    arr_str2 = NULL;
    for (i = 0; i < m->arrays->n; i++)
    {
      arr_str = csplat_strapp(arr_str, "[i");
      sprintf(num_str, "%d", i + 1);
      arr_str = csplat_strapp(arr_str, num_str);
      arr_str = csplat_strapp(arr_str, "]");
      if (i)
      {
        arr_str2 = csplat_strapp(arr_str2, "[i");
        sprintf(num_str, "%d", i + 1);
        arr_str2 = csplat_strapp(arr_str2, num_str);
        arr_str2 = csplat_strapp(arr_str2, "]");
      }
    }

    indent(f, ndnt);
    fprintf(f,
            "memset(test_buf, (uint8_t)i%d, sizeof(%s));\n",
            i,
            m->type_name);

    indent(f, ndnt);
    fprintf(f,
            "memcpy(&st.%s%s, test_buf, sizeof(%s));\n",
            m->name,
            arr_str ? arr_str : "",
            m->type_name);

    indent(f, ndnt);
    fprintf(f,
            "val_ptr = %s_%s_get_%s(&st);\n",
            proj_name,
            d->st->name,
            m->name);

    indent(f, ndnt);
    fprintf(f,
            "if (memcmp(&val_ptr%s, &st.%s%s, sizeof(%s)))\n",
            arr_str ? arr_str : "",
            m->name,
            arr_str ? arr_str : "",
            m->type_name);

    ++ndnt;

    indent(f, ndnt);
    fprintf(f, "goto error;\n");

    if (arr_str) free(arr_str);
    arr_str = NULL;

    --ndnt;
    --ndnt;

    for (i = 0; i < m->arrays->n; i++)
    {
      indent(f, ndnt);
      fprintf(f, "}\n");
      --ndnt;
    }
    ++ndnt;

    indent(f, ndnt);
    fprintf(f, "err = false;\n");

    fputc('\n', f);
    fprintf(f, "error:\n");

    indent(f, ndnt);
    fprintf(f, "free(test_buf);\n");
  }
  else /* concrete type */
  {
    switch (m->source)
    {
      case csplat_source_type_primitive:
        fprintf(f,
                "  st.%s = (%s)1;\n",
                m->name,
                m->type_name);
        fprintf(f,
                "  val = %s_%s_get_%s(&st);\n",
                proj_name,
                d->st->name,
                m->name);
        fprintf(f, "  if (val == (%s)1) err = false;\n", m->type_name);
        break;

      case csplat_source_type_project:
        fprintf(f,
                "  memset(&test, 1, sizeof(%s_%s));\n",
                proj_name,
                m->type_name);
        fprintf(f,
                "  memset(&st.%s, 1, sizeof(%s_%s));\n",
                m->name,
                proj_name,
                m->type_name);
        fprintf(f,
                "  thing = %s_%s_get_%s(&st);\n",
                proj_name,
                d->st->name,
                m->name);
        fprintf(f,
                "  if (!memcmp(&test, &thing, sizeof(%s_%s)))",
                proj_name,
                m->type_name);
        fprintf(f, " err = false;\n");
        break;

      case csplat_source_type_external:
        fprintf(f, "if (verbose)\n");
        fprintf(f,
                "    fprintf(stderr, \"%s_%s.%s is external type that "
                "can not be tested\\n\");\n",
                proj_name,
                d->st->name,
                m->name);
        fprintf(f, "  err = false;\n");
        break;

      default:
        fprintf(f, "  fprintf(stderr, \"UNKNOWN TYPE\\n\");\n");
        break;
    }
  }

  fputc('\n', f);

  fprintf(f,
          "  if (verbose) "
          "printf(\"%%s\\n\", err ? \"FAILED\" : \"PASSED\");\n");

  fputc('\n', f);
  fputs("  return err;\n", f);
  fputs("}\n", f);
  fputc('\n', f);

exit:
  if (ptr_str) free(ptr_str);
  if (arr_str) free(arr_str);
  if (arr_str2) free(arr_str2);
  if (arr_ptr_str) free(arr_ptr_str);
  if (idx_var_str) free(idx_var_str);

  return;
}

static void emit_ut_struct_setter(FILE *f,
                                  csplat_project *p,
                                  csplat_declaration *d,
                                  csplat_member *m)
{
  csplat_options *opts;
  char *proj_name;
  char *ptr_str = NULL;
  char *arr_str = NULL;
  char *arr_str2 = NULL;
  char num_str[25];
  char *idx_var_str = NULL;
  int ndnt = 0;
  int i;

  if (!f || !p || !d || !m) goto exit;
  if (d->type != csplat_declaration_type_struct) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  proj_name = csplat_options_get_proj_name(opts);
  if (!proj_name) goto exit;

  memset(num_str, 0, 25);

  fprintf(f, "bool ut_set_%s(void)\n", m->name);
  fputs("{\n", f);
  fputs("  bool err = true;\n", f);
  fprintf(f, "  %s_%s st;\n", proj_name, d->st->name);

  if (m->n_pointers == 1)
  {
    if (m->source == csplat_source_type_primitive)
    {
      if (strcmp(m->type_name, "char"))
        fprintf(f, "  %s *val = NULL;\n", m->type_name);
    }
  }
  else if (!m->n_pointers &&
           !m->arrays &&
           (m->source == csplat_source_type_project))
  {
    fprintf(f, "  %s_%s test;\n", proj_name, m->type_name);
  }
  else if (m->n_pointers)
  {
    for (i = 0; i < m->n_pointers; i++) ptr_str = csplat_strapp(ptr_str, "*");

    if (m->arrays && m->arrays->n)
    {
      for (i = 0; i < m->arrays->n; i++)
      {
        arr_str = csplat_strapp(arr_str, "[");
        sprintf(num_str, "%d", m->arrays->array[i]->size);
        arr_str = csplat_strapp(arr_str, num_str);
        arr_str = csplat_strapp(arr_str, "]");
        if (i)
        {
          arr_str2 = csplat_strapp(arr_str2, "[");
          sprintf(num_str, "%d", m->arrays->array[i]->size);
          arr_str2 = csplat_strapp(arr_str2, num_str);
          arr_str2 = csplat_strapp(arr_str2, "]");
        }
      }
    }

    if (m->arrays && m->arrays->n)
    {
      fprintf(f,
              "  %s %sval%s = NULL;\n",
              m->type_name,
              ptr_str ? ptr_str : "",
              arr_str ? arr_str : "");
    }
    else
    {
      if (m->source == csplat_source_type_project)
      {
        fprintf(f,
                "  %s_%s %sval = NULL;\n",
                csplat_options_get_proj_name(opts),
                m->type_name,
                ptr_str ? ptr_str : "");
      }
      else
      {
        fprintf(f,
                "  %s %sval = NULL;\n",
                m->type_name,
                ptr_str ? ptr_str : "");
      }
    }
  }
  else if (m->arrays && m->arrays->n)
  {
    for (i = 0; i < m->arrays->n; i++)
    {
      arr_str = csplat_strapp(arr_str, "[");
      sprintf(num_str, "%d", m->arrays->array[i]->size);
      arr_str = csplat_strapp(arr_str, num_str);
      arr_str = csplat_strapp(arr_str, "]");
      if (i)
      {
        arr_str2 = csplat_strapp(arr_str2, "[");
        sprintf(num_str, "%d", m->arrays->array[i]->size);
        arr_str2 = csplat_strapp(arr_str2, num_str);
        arr_str2 = csplat_strapp(arr_str2, "]");
      }
    }

    fprintf(f, "  %s val%s;\n", m->type_name, arr_str ? arr_str : "");

    fprintf(f,
            "  %s (*val_ptr)%s = NULL;\n",
            m->type_name,
            arr_str2 ? arr_str2 : "");

    fprintf(f, "  uint8_t *test_buf = NULL;\n");

    for (i = 0; i < m->arrays->n; i++)
    {
      if (i) idx_var_str = csplat_strapp(idx_var_str, ", ");
      idx_var_str = csplat_strapp(idx_var_str, "i");
      sprintf(num_str, "%d", i + 1);
      idx_var_str = csplat_strapp(idx_var_str, num_str);
    }
    fprintf(f, "  uint8_t %s;\n", idx_var_str);
  }

  fputc('\n', f);

  fprintf(f, "  memset(&st, 0, sizeof(%s_%s));\n", proj_name, d->st->name);

  fputc('\n', f);

  fprintf(f,
          "  if (verbose) printf(\"testing %s_%s_set_%s() ... \");\n",
          proj_name,
          d->st->name,
          m->name);
  fputc('\n', f);

  if (m->n_pointers) /* pointer(s) to type */
  {
    if (m->n_pointers == 1)  /* single level pointer, do something useful */
    {
      if (m->source == csplat_source_type_primitive)
      {
        if (!strcmp(m->type_name, "char"))
        {
          fprintf(f, "  %s_%s_set_%s(&st, \"test\");\n",
                  proj_name,
                  d->st->name,
                  m->name);
          fprintf(f,
                  "  if (!strcmp(st.%s, \"test\")) err = false;\n",
                  m->name);
        }
        else
        {
          fprintf(f,
                  "  %s_%s_set_%s(&st, (%s *)1);\n",
                  proj_name,
                  d->st->name,
                  m->name,
                  m->type_name);
          fprintf(f,
                  "  if (st.%s == (%s *)1) err = false;\n",
                  m->name,
                  m->type_name);
        }
      }
      else if (m->source == csplat_source_type_project)
      {
        fprintf(f,
                "  %s_%s_set_%s(&st, (%s_%s *)0);\n",
                proj_name,
                d->st->name,
                m->name,
                proj_name,
                m->type_name);

        fprintf(f,
                "  if (st.%s == (%s_%s *)0)\n",
                m->name,
                proj_name,
                m->type_name);

        fprintf(f, "    err = false;\n");
      }
      else
      {
        fprintf(f, "if (verbose)\n");
        fprintf(f,
                "    fprintf(stderr, \"%s_%s.%s is pointer to external type "
                "that can not be tested\\n\");\n",
                proj_name,
                d->st->name,
                m->name);
        fprintf(f, "  err = false;\n");
      }
    }
    else /* multi-level pointer */
    {
      if (m->source == csplat_source_type_project)
      {
        fprintf(f,
                "  %s_%s_set_%s(&st, (%s_%s%s%s%s)1);\n",
                proj_name,
                d->st->name,
                m->name,
                proj_name,
                m->type_name,
                ptr_str || arr_str ? " " : "",
                ptr_str ? ptr_str : "",
                arr_str ? arr_str : "");
        fprintf(f,
                "  if (st.%s == (%s_%s%s%s%s)1) err = false;\n",
                m->name,
                proj_name,
                m->type_name,
                ptr_str || arr_str ? " " : "",
                ptr_str ? ptr_str : "",
                arr_str ? arr_str : "");
      }
      else
      {
        fprintf(f,
                "  %s_%s_set_%s(&st, (%s%s%s%s)1);\n",
                proj_name,
                d->st->name,
                m->name,
                m->type_name,
                ptr_str || arr_str ? " " : "",
                ptr_str ? ptr_str : "",
                arr_str ? arr_str : "");
        fprintf(f,
                "  if (st.%s == (%s%s%s%s)1) err = false;\n",
                m->name,
                m->type_name,
                ptr_str || arr_str ? " " : "",
                ptr_str ? ptr_str : "",
                arr_str ? arr_str : "");
      }
    }
  }
  else if (m->arrays && m->arrays->n) /* array type*/
  {
    ndnt = 1;

    indent(f, ndnt);
    fprintf(f,
            "test_buf = malloc(sizeof(uint8_t) * sizeof(%s));\n",
            m->type_name);

    fputc('\n', f);

    for (i = 0; i < m->arrays->n; i++)
    {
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

    if (arr_str) free(arr_str);

    arr_str = NULL;
    for (i = 0; i < m->arrays->n; i++)
    {
      arr_str = csplat_strapp(arr_str, "[i");
      sprintf(num_str, "%d", i + 1);
      arr_str = csplat_strapp(arr_str, num_str);
      arr_str = csplat_strapp(arr_str, "]");
    }

    indent(f, ndnt);
    fprintf(f,
            "memset(&val%s, (uint8_t)i%d, sizeof(uint8_t) * sizeof(%s));\n",
            arr_str,
            i,
            m->type_name);

    if (arr_str) free(arr_str);
    arr_str = NULL;

    --ndnt;

    for (i = 0; i < m->arrays->n; i++)
    {
      indent(f, ndnt);
      fprintf(f, "}\n");
      --ndnt;
    }
    ++ndnt;

    indent(f, ndnt);
    fprintf(f, "%s_%s_set_%s(&st, val);\n",
            proj_name,
            d->st->name,
            m->name);

    for (i = 0; i < m->arrays->n; i++)
    {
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

    if (arr_str) free(arr_str);

    arr_str = NULL;
    for (i = 0; i < m->arrays->n; i++)
    {
      arr_str = csplat_strapp(arr_str, "[i");
      sprintf(num_str, "%d", i + 1);
      arr_str = csplat_strapp(arr_str, num_str);
      arr_str = csplat_strapp(arr_str, "]");
    }

    indent(f, ndnt);
    fprintf(f,
            "memset(test_buf, (uint8_t)i%d, sizeof(uint8_t) * sizeof(%s));\n",
            i,
            m->type_name);

    indent(f, ndnt);
    fprintf(f,
            "if (memcmp(&st.%s%s, test_buf, sizeof(uint8_t) * sizeof(%s)))\n",
            m->name,
            arr_str,
            m->type_name);

    if (arr_str) free(arr_str);
    arr_str = NULL;

    ++ndnt;
    indent(f, ndnt);
    fprintf(f, "goto error;\n");
    --ndnt;

    --ndnt;

    for (i = 0; i < m->arrays->n; i++)
    {
      indent(f, ndnt);
      fprintf(f, "}\n");
      --ndnt;
    }
    ++ndnt;

    fputc('\n', f);

    indent(f, ndnt);
    fprintf(f, "err = false;\n");

    fputc('\n', f);
    fprintf(f, "error:\n");

    indent(f, ndnt);
    fprintf(f, "free(test_buf);\n");
  }
  else /* concrete type */
  {
    switch (m->source)
    {
      case csplat_source_type_primitive:
        fprintf(f,
                "  %s_%s_set_%s(&st, (%s)1);\n",
                proj_name,
                d->st->name,
                m->name,
                m->type_name);
        fprintf(f,
                "  if (st.%s == (%s)1) err = false;\n",
                m->name,
                m->type_name);
        break;

      case csplat_source_type_project:
        fprintf(f,
                "  memset(&test, 1, sizeof(%s_%s));\n",
                proj_name,
                m->type_name);
        fprintf(f,
                "  %s_%s_set_%s(&st, test);\n",
                proj_name,
                d->st->name,
                m->name);
        fprintf(f,
                "  if (!memcmp(&st.%s, &test, sizeof(%s_%s)))",
                m->name,
                proj_name,
                m->type_name);
        fprintf(f, " err = false;\n");
        break;

      case csplat_source_type_external:
        fprintf(f, "if (verbose)\n");
        fprintf(f,
                "    fprintf(stderr, \"%s_%s.%s is external type that "
                "can not be tested\\n\");\n",
                proj_name,
                d->st->name,
                m->name);
        fprintf(f, "  err = false;\n");
        break;

      default:
        fprintf(f, "  fprintf(stderr, \"UNKNOWN TYPE\\n\");\n");
        break;
    }
  }

  fputc('\n', f);

  fprintf(f,
          "  if (verbose) "
          "printf(\"%%s\\n\", err ? \"FAILED\" : \"PASSED\");\n");

  fputc('\n', f);
  fputs("  return err;\n", f);
  fputs("}\n", f);
  fputc('\n', f);

exit:
  if (ptr_str) free(ptr_str);
  if (arr_str) free(arr_str);
  if (idx_var_str) free(idx_var_str);

  return;
}

static void emit_ut_struct_callbacks(FILE *f,
                                     csplat_project *p,
                                     csplat_declaration *d)
{
  csplat_members *ms;
  csplat_member *m;
  int i;

  if (!f || !p || !d) goto exit;

  if (d->type != csplat_declaration_type_struct) goto exit;
  if (!d->st) goto exit;

  ms = d->st->members;
  if (!ms) goto exit;

    /*
     * emit ut_callbacks
     */

  fprintf(f, "bool ut_callbacks(void)\n");
  fputs("{\n", f);
  fputs("  bool err = false;\n", f);
  fputc('\n', f);
  fputs("  err |= ut_new_callback();\n", f);
  fputs("  err |= ut_dup_callback();\n", f);
  fputs("  err |= ut_free_callback();\n", f);
  for (i = 0; i < ms->n; i++)
  {
    m = ms->member[i];
    if (!m) continue;
    fprintf(f, "  err |= ut_set_%s_callback();\n", m->name);
  }
  fputc('\n', f);
  fputs("  return err;\n", f);
  fputs("}\n", f);
  fputc('\n', f);

    /*
     * emit basic ut_callbacks
     */

  emit_ut_struct_callback_new(f, p, d);
  emit_ut_struct_callback_dup(f, p, d);
  emit_ut_struct_callback_free(f, p, d);

    /*
     * emit member ut_callbacks
     */

  emit_ut_struct_callback_set_members(f, p, d);

exit:
  return;
}

static void emit_ut_struct_callback_new(FILE *f,
                                        csplat_project *p,
                                        csplat_declaration *d)
{
  csplat_options *opts;
  csplat_struct *st;

  if (!f || !p || !d) goto exit;

  if (d->type != csplat_declaration_type_struct) goto exit;

  st = d->st;
  if (!st) goto exit;

  opts = p->options;
  if (!opts) goto exit;

    /*
     *  emit callback function status variable
     */

  fprintf(f, "bool new_callback_called = false;\n");
  fputc('\n', f);

    /*
     *  emit callback function
     */

  fprintf(f,
          "void new_callback_func(%s_%s *st)\n",
          csplat_options_get_proj_name(opts),
          st->name);
  fputs("{\n", f);
  fprintf(f, "  new_callback_called = true;\n");
  fputs("}\n", f);
  fputc('\n', f);

    /*
     *  emit callback test function
     */

  fprintf(f, "bool ut_new_callback(void)\n");
  fputs("{\n", f);
  fprintf(f, "  bool err = true;\n");
  fprintf(f,
          "  %s_%s *st;\n",
          csplat_options_get_proj_name(opts),
          st->name);
  fputc('\n', f);

  fprintf(f,
          "  if (verbose) printf("
          "\"testing %s_%s_new_cb() ... \");\n",
          csplat_options_get_proj_name(opts),
          st->name);

  fprintf(f,
          "  %s_%s_register_new_callback(new_callback_func);\n",
          csplat_options_get_proj_name(opts),
          st->name);

  fprintf(f,
          "  st = %s_%s_new();\n",
          csplat_options_get_proj_name(opts),
          st->name);

  fprintf(f, "  if (new_callback_called) err = false;\n");

  fprintf(f,
          "  if (verbose) printf(\"%%s\\n\", "
          "!err ? \"PASSED\" : \"FAILED\");\n");

  fprintf(f,
          "  if (st) %s_%s_free(st);\n",
          csplat_options_get_proj_name(opts),
          st->name);

  fputc('\n', f);
  fputs("exit:\n", f);
  fputs("  return err;\n", f);
  fputs("}\n", f);
  fputc('\n', f);

exit:
  return;
}

static void emit_ut_struct_callback_dup(FILE *f,
                                        csplat_project *p,
                                        csplat_declaration *d)
{
  csplat_options *opts;
  csplat_struct *st;

  if (!f || !p || !d) goto exit;

  if (d->type != csplat_declaration_type_struct) goto exit;

  st = d->st;
  if (!st) goto exit;

  opts = p->options;
  if (!opts) goto exit;

    /*
     *  emit callback function status variable
     */

  fprintf(f, "bool dup_callback_called = false;\n");
  fputc('\n', f);

    /*
     *  emit callback function
     */

  fprintf(f,
          "void dup_callback_func(%s_%s *st)\n",
          csplat_options_get_proj_name(opts),
          st->name);
  fputs("{\n", f);
  fprintf(f, "  dup_callback_called = true;\n");
  fputs("}\n", f);
  fputc('\n', f);

    /*
     *  emit callback test function
     */

  fprintf(f, "bool ut_dup_callback(void)\n");
  fputs("{\n", f);
  fprintf(f, "  bool err = true;\n");
  fprintf(f,
          "  %s_%s st;\n",
          csplat_options_get_proj_name(opts),
          st->name);
  fprintf(f,
          "  %s_%s *nst;\n",
          csplat_options_get_proj_name(opts),
          st->name);
  fputc('\n', f);

  fprintf(f,
          "  if (verbose) printf("
          "\"testing %s_%s_dup_cb() ... \");\n",
          csplat_options_get_proj_name(opts),
          st->name);

  fprintf(f,
          "  %s_%s_register_new_callback(dup_callback_func);\n",
          csplat_options_get_proj_name(opts),
          st->name);

  fprintf(f,
          "  memset(&st, 0, sizeof(%s_%s));\n",
          csplat_options_get_proj_name(opts),
          st->name);

  fprintf(f,
          "  nst = %s_%s_dup(&st);\n",
          csplat_options_get_proj_name(opts),
          st->name);

  fprintf(f, "  if (dup_callback_called) err = false;\n");

  fprintf(f,
          "  if (verbose) printf(\"%%s\\n\", "
          "!err ? \"PASSED\" : \"FAILED\");\n");

  fprintf(f,
          "  if (nst) %s_%s_free(nst);\n",
          csplat_options_get_proj_name(opts),
          st->name);

  fputc('\n', f);
  fputs("exit:\n", f);
  fputs("  return err;\n", f);
  fputs("}\n", f);
  fputc('\n', f);

exit:
  return;
}

static void emit_ut_struct_callback_free(FILE *f,
                                         csplat_project *p,
                                         csplat_declaration *d)
{
  csplat_options *opts;
  csplat_struct *st;

  if (!f || !p || !d) goto exit;

  if (d->type != csplat_declaration_type_struct) goto exit;

  st = d->st;
  if (!st) goto exit;

  opts = p->options;
  if (!opts) goto exit;

    /*
     *  emit callback function status variable
     */

  fprintf(f, "bool free_callback_called = false;\n");
  fputc('\n', f);

    /*
     *  emit callback function
     */

  fprintf(f,
          "void free_callback_func(%s_%s *st)\n",
          csplat_options_get_proj_name(opts),
          st->name);
  fputs("{\n", f);
  fprintf(f, "  free_callback_called = true;\n");
  fputs("}\n", f);
  fputc('\n', f);

    /*
     *  emit callback test function
     */

  fprintf(f, "bool ut_free_callback(void)\n");
  fputs("{\n", f);
  fprintf(f, "  bool err = true;\n");
  fprintf(f,
          "  %s_%s *st;\n",
          csplat_options_get_proj_name(opts),
          st->name);
  fputc('\n', f);

  fprintf(f,
          "  if (verbose) printf("
          "\"testing %s_%s_free_cb() ... \");\n",
          csplat_options_get_proj_name(opts),
          st->name);

  fprintf(f,
          "  %s_%s_register_free_callback(free_callback_func);\n",
          csplat_options_get_proj_name(opts),
          st->name);

  fprintf(f,
          "  st = %s_%s_new();\n",
          csplat_options_get_proj_name(opts),
          st->name);

  fprintf(f,
          "  if (st) %s_%s_free(st);\n",
          csplat_options_get_proj_name(opts),
          st->name);

  fprintf(f, "  if (free_callback_called) err = false;\n");

  fprintf(f,
          "  if (verbose) printf(\"%%s\\n\", "
          "!err ? \"PASSED\" : \"FAILED\");\n");

  fputc('\n', f);
  fputs("exit:\n", f);
  fputs("  return err;\n", f);
  fputs("}\n", f);
  fputc('\n', f);

exit:
  return;
}

static void emit_ut_struct_callback_set_members(FILE *f,
                                                csplat_project *p,
                                                csplat_declaration *d)
{
  int i;
  csplat_members *ms;
  csplat_member *m;
  csplat_struct *st;

  if (!f || !p || !d) goto exit;

  if (d->type != csplat_declaration_type_struct) goto exit;

  st = d->st;
  if (!st) goto exit;

  ms = st->members;
  if (!ms) goto exit;

  for (i = 0; i < ms->n; i++)
  {
    m = ms->member[i];
    if (!m) continue;
    emit_ut_struct_callback_set_member(f, p, d, m);
  }

exit:
  return;
}

static void emit_ut_struct_callback_set_member(FILE *f,
                                               csplat_project *p,
                                               csplat_declaration *d,
                                               csplat_member *m)
{
  char *decl;
  csplat_options *opts;
  csplat_struct *st;

  if (!f || !p || !d || !m) goto exit;

  if (d->type != csplat_declaration_type_struct) goto exit;

  st = d->st;
  if (!st) goto exit;

  opts = p->options;
  if (!opts) goto exit;

    /*
     *  emit callback function status variable
     */

  fprintf(f, "bool set_%s_callback_called = false;\n", m->name);
  fputc('\n', f);

    /*
     *  emit callback function
     */

  decl = csplat_member_parameter_decl(m);

  fprintf(f,
          "void set_%s_callback_func(%s_%s *st, %s%s%s %s)\n",
          m->name,
          csplat_options_get_proj_name(opts),
          st->name,
          m->source == csplat_source_type_project ?
                         csplat_options_get_proj_name(opts) :
                         "",
          m->source == csplat_source_type_project ? "_" : "",
          m->type_name,
          decl);
  fputs("{\n", f);
  fprintf(f, "  set_%s_callback_called = true;\n", m->name);
  fputs("}\n", f);
  fputc('\n', f);

  free(decl);

    /*
     *  emit callback test function
     */

  fprintf(f, "bool ut_set_%s_callback(void)\n", m->name);
  fputs("{\n", f);
  fprintf(f, "  bool err = true;\n");
  fprintf(f,
          "  %s_%s *st;\n",
          csplat_options_get_proj_name(opts),
          st->name);

  decl = csplat_member_variable_decl(m);
  fprintf(f,
          "  %s%s%s %s;\n",
          m->source == csplat_source_type_project ? 
            csplat_options_get_proj_name(opts) :
            "",
          m->source == csplat_source_type_project ? "_" : "",
          m->type_name,
          decl);
  free(decl);
  fputc('\n', f);

  fprintf(f,
          "  if (verbose) printf("
          "\"testing %s_%s_set_%s_cb() ... \");\n",
          csplat_options_get_proj_name(opts),
          st->name,
          m->name);

  fprintf(f,
          "  st = %s_%s_new();\n",
          csplat_options_get_proj_name(opts),
          st->name);

  fprintf(f, "  if (!st) goto exit;\n");

  decl = csplat_member_anonymous_parameter_decl(m);

  fprintf(f,
          "  %s_%s_register_set_%s_callback((void (*)(%s_%s *, %s%s%s %s))"
          "set_%s_callback_func);\n",
          csplat_options_get_proj_name(opts),
          st->name,
          m->name,
          csplat_options_get_proj_name(opts),
          st->name,
          m->source == csplat_source_type_project ?
                         csplat_options_get_proj_name(opts) :
                         "",
          m->source == csplat_source_type_project ? "_" : "",
          m->type_name,
          decl,
          m->name);

  free(decl);

  fprintf(f,
          "  %s_%s_set_%s(st, %s);\n",
          csplat_options_get_proj_name(opts),
          st->name,
          m->name,
          m->name);
          
  fprintf(f, "  if (set_%s_callback_called) err = false;\n", m->name);

  fprintf(f,
          "  if (verbose) printf(\"%%s\\n\", "
          "!err ? \"PASSED\" : \"FAILED\");\n");

  fprintf(f,
          "  if (st) %s_%s_free(st);\n",
          csplat_options_get_proj_name(opts),
          st->name);

  fputc('\n', f);
  fputs("exit:\n", f);
  fputs("  return err;\n", f);
  fputs("}\n", f);
  fputc('\n', f);

exit:
  return;
}

