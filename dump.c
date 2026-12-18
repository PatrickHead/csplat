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
 *  @file dump.c
 *
 *  @brief functions to display contents of all components of a parsed project
 */

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "indent.h"
#include "dump.h"

  /**
   *  @brief  dumps contents of @p p including children
   *
   *  @param p - pointer to @a cspl_project struct
   *  @param ind - indentation level
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_project_dump(csplat_project *p, unsigned int ind)
{
  int i;
  char field[79];
  char *proj_name = NULL;
  csplat_include_directories *ids;

  if (!p) return;

  memset(field, ' ', 78);
  field[78] = 0;

  proj_name = csplat_options_get_proj_name(p->options);

  printf("/*\n");

  sprintf(field, "  project %-68.68s", proj_name ? proj_name : "[UNKNOWN]");
  printf(" *%s\n", field);

  ids = csplat_options_get_include_directories(p->options);
  if (ids)
  {
    sprintf(field, "  %-76.76s", "include directories:");
    printf(" *%s\n", field);

    for (i = 0; i < ids->n; i++)
    {
      sprintf(field, "    %-74.74s", ids->dir[i]);
      printf(" *%s\n", field);
    }
  }

  printf(" */\n");

  printf("\n");

  if (p->includes) csplat_includes_dump(p->includes, ind);
  if (p->declarations) csplat_declarations_dump(p->declarations, ind);
}

  /**
   *  @brief  dumps contents of @p is including children
   *
   *  @param p - pointer to @a cspl_includes struct
   *  @param ind - indentation level
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_includes_dump(csplat_includes *is, unsigned int ind)
{
  int i;

  if (!is) return;

  for (i = 0; i < is->n; i++)
    csplat_include_dump(is->include[i], ind);

  if (i) printf("\n");
}

  /**
   *  @brief  dumps contents of @p id including children
   *
   *  @param p - pointer to @a cspl_include struct
   *  @param ind - indentation level
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_include_dump(csplat_include *id, unsigned int ind)
{
  if (!id) goto exit;
  if (!id->path) goto exit;

  printf("#include ");

  switch (id->type)
  {
    case csplat_include_type_system: printf("<%s>\n", id->path); break;

    case csplat_include_type_local:
    case csplat_include_type_project:
      printf("\"%s\"\n", id->path);
      break;
  }

exit:
  return;
}

  /**
   *  @brief  dumps contents of @p ds including children
   *
   *  @param p - pointer to @a cspl_declarations struct
   *  @param ind - indentation level
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_declarations_dump(csplat_declarations *ds, unsigned int ind)
{
  int i;

  if (!ds) return;

  for (i = 0; i < ds->n; i++)
  {
    csplat_declaration_dump(ds->declaration[i], ind);
    printf("\n");
  }
}

  /**
   *  @brief  dumps contents of @p d including children
   *
   *  @param p - pointer to @a cspl_declaration struct
   *  @param ind - indentation level
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_declaration_dump(csplat_declaration *d, unsigned int ind)
{
  if (!d) return;

  switch (d->type)
  {
    case csplat_declaration_type_enum: csplat_enum_dump(d->en, ind); break;
    case csplat_declaration_type_union: csplat_union_dump(d->un, ind); break;
    case csplat_declaration_type_struct: csplat_struct_dump(d->st, ind); break;
  }
}

  /**
   *  @brief  dumps contents of @p ed including children
   *
   *  @param p - pointer to @a cspl_enum struct
   *  @param ind - indentation level
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_enum_dump(csplat_enum *ed, unsigned int ind)
{
  if (!ed) return;

  csplat_indent(ind);
  printf("enum");

  if (ed->name) printf(" %s", ed->name);

  printf("\n");

  csplat_indent(ind);
  printf("{\n");

  ++ind;

  if (ed->enumerations) csplat_enumerations_dump(ed->enumerations, ind);

  --ind;

  csplat_indent(ind);
  printf("};\n");
}

  /**
   *  @brief  dumps contents of @p es including children
   *
   *  @param p - pointer to @a cspl_enumerations struct
   *  @param ind - indentation level
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_enumerations_dump(csplat_enumerations *es, unsigned int ind)
{
  int i;

  if (!es) return;

  for (i = 0; i < es->n; i++)
  {
    csplat_enumeration_dump(es->enumeration[i], ind);
    if (i < (es->n - 1)) printf(",");
    printf("\n");
  }
}

  /**
   *  @brief  dumps contents of @p e including children
   *
   *  @param p - pointer to @a cspl_enumeration struct
   *  @param ind - indentation level
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_enumeration_dump(csplat_enumeration *e, unsigned int ind)
{
  if (!e) return;

  csplat_indent(ind);
  printf("%s", e->name ? e->name : "[UNKNOWN]");

  if (e->value != ENUM_DEFAULT) printf(" = %d", e->value);
}

  /**
   *  @brief  dumps contents of @p ud including children
   *
   *  @param p - pointer to @a cspl_union struct
   *  @param ind - indentation level
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_union_dump(csplat_union *ud, unsigned int ind)
{
  if (!ud) return;

  csplat_indent(ind);
  printf("union");

  if (ud->name) printf(" %s", ud->name);

  printf("\n");

  csplat_indent(ind);
  printf("{\n");

  ++ind;

  if (ud->members) csplat_members_dump(ud->members, ind);

  --ind;

  csplat_indent(ind);
  printf("};\n");
}

  /**
   *  @brief  dumps contents of @p sd including children
   *
   *  @param p - pointer to @a cspl_struct struct
   *  @param ind - indentation level
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_struct_dump(csplat_struct *sd, unsigned int ind)
{
  if (!sd) return;

  csplat_indent(ind);
  printf("struct");

  if (sd->name) printf(" %s", sd->name);

  printf("\n");

  csplat_indent(ind);
  printf("{\n");

  ++ind;

  if (sd->members) csplat_members_dump(sd->members, ind);

  --ind;

  csplat_indent(ind);
  printf("};\n");
}

  /**
   *  @brief  dumps contents of @p ms including children
   *
   *  @param p - pointer to @a cspl_members struct
   *  @param ind - indentation level
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_members_dump(csplat_members *ms, unsigned int ind)
{
  int i;

  if (!ms) return;

  for (i = 0; i < ms->n; i++) csplat_member_dump(ms->member[i], ind);
}

  /**
   *  @brief  dumps contents of @p m including children
   *
   *  @param p - pointer to @a cspl_member struct
   *  @param ind - indentation level
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_member_dump(csplat_member *m, unsigned int ind)
{
  csplat_array *arr;
  int i;

  if (!m) return;

  csplat_indent(ind);

  if (!m->type_name && !m->name)
    printf("ERROR no type or name\n");
  if (m->type_name && !m->name)
    printf("/* %s template goes here */\n", m->type_name);
  else if (m->name && !m->type_name)
    printf("ERROR '%s' has no type\n", m->name);
  else
  {
    printf("%s ", m->type_name);
    for (i = 0; i < m->n_pointers; i++) putchar('*');
    printf("%s", m->name);
    for (i = 0; m->arrays && (i < m->arrays->n); i++)
    {
      arr = m->arrays->array[i];
      if (!arr) continue;
      if (!i) putchar(' ');
      putchar('[');
      printf("%d", arr->size);
      putchar(']');
    }
    putchar(';');
    switch (m->source)
    {
      case csplat_source_type_TBD:
        printf("  /* source is not yet determined */");
        break;

      case csplat_source_type_project:
        printf("  /* from project */");
        break;

      case csplat_source_type_external:
        printf("  /* from external source */");
        break;

      case csplat_source_type_primitive:
        printf("  /* primitive */");
        break;

      default:
        break;
    }
    putchar('\n');
  }
}

  /**
   *  @brief  dumps contents of @p c including children
   *
   *  @param p - pointer to @a cspl_comment struct
   *  @param ind - indentation level
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_comment_dump(csplat_comment *c, unsigned int ind)
{
  int i;

  if (!c) return;

  if (c->n_lines)
  {
    csplat_indent(ind);
    printf("/*");
    if (c->n_lines > 1) printf("\n");
    else printf(" ");

    for (i = 0; i < c->n_lines; i++)
    {
      if (c->n_lines > 1)
      {
        csplat_indent(ind);
        printf(" *  %s\n", c->line[i]);
      }
      else printf("%s", c->line[i]);
    }

    if (c->n_lines > 1) csplat_indent(ind);
    printf(" */\n");
  }
}

