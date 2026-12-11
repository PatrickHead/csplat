#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "cspl-indent.h"
#include "cspl-dump.h"

void cspl_project_dump(cspl_project *p, unsigned int ind)
{
  int i;
  char field[79];
  char *proj_name = NULL;
  cspl_include_directories *ids;

  if (!p) return;

  memset(field, ' ', 78);
  field[78] = 0;

  proj_name = cspl_options_get_proj_name(p->options);

  printf("/*\n");

  sprintf(field, "  project %-68.68s", proj_name ? proj_name : "[UNKNOWN]");
  printf(" *%s\n", field);

  ids = cspl_options_get_include_directories(p->options);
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

  if (p->includes) cspl_includes_dump(p->includes, ind);
  if (p->declarations) cspl_declarations_dump(p->declarations, ind);
}

void cspl_includes_dump(cspl_includes *is, unsigned int ind)
{
  int i;

  if (!is) return;

  for (i = 0; i < is->n; i++)
    cspl_include_dump(is->include[i], ind);

  if (i) printf("\n");
}

void cspl_include_dump(cspl_include *id, unsigned int ind)
{
  if (!id) goto exit;
  if (!id->path) goto exit;

  printf("#include ");

  switch (id->type)
  {
    case cspl_include_type_system: printf("<%s>\n", id->path); break;

    case cspl_include_type_local:
    case cspl_include_type_project:
      printf("\"%s\"\n", id->path);
      break;
  }

exit:
  return;
}

void cspl_declarations_dump(cspl_declarations *ds, unsigned int ind)
{
  int i;

  if (!ds) return;

  for (i = 0; i < ds->n; i++)
  {
    cspl_declaration_dump(ds->declaration[i], ind);
    printf("\n");
  }
}

void cspl_declaration_dump(cspl_declaration *d, unsigned int ind)
{
  if (!d) return;

  switch (d->type)
  {
    case cspl_declaration_type_enum: cspl_enum_dump(d->en, ind); break;
    case cspl_declaration_type_union: cspl_union_dump(d->un, ind); break;
    case cspl_declaration_type_struct: cspl_struct_dump(d->st, ind); break;
  }
}

void cspl_enum_dump(cspl_enum *ed, unsigned int ind)
{
  if (!ed) return;

  cspl_indent(ind);
  printf("enum");

  if (ed->name) printf(" %s", ed->name);

  printf("\n");

  cspl_indent(ind);
  printf("{\n");

  ++ind;

  if (ed->enumerations) cspl_enumerations_dump(ed->enumerations, ind);

  --ind;

  cspl_indent(ind);
  printf("};\n");
}

void cspl_enumerations_dump(cspl_enumerations *es, unsigned int ind)
{
  int i;

  if (!es) return;

  for (i = 0; i < es->n; i++)
  {
    cspl_enumeration_dump(es->enumeration[i], ind);
    if (i < (es->n - 1)) printf(",");
    printf("\n");
  }
}

void cspl_enumeration_dump(cspl_enumeration *e, unsigned int ind)
{
  if (!e) return;

  cspl_indent(ind);
  printf("%s", e->name ? e->name : "[UNKNOWN]");

  if (e->value != ENUM_DEFAULT) printf(" = %d", e->value);
}

void cspl_union_dump(cspl_union *ud, unsigned int ind)
{
  if (!ud) return;

  cspl_indent(ind);
  printf("union");

  if (ud->name) printf(" %s", ud->name);

  printf("\n");

  cspl_indent(ind);
  printf("{\n");

  ++ind;

  if (ud->members) cspl_members_dump(ud->members, ind);

  --ind;

  cspl_indent(ind);
  printf("};\n");
}

void cspl_struct_dump(cspl_struct *sd, unsigned int ind)
{
  if (!sd) return;

  cspl_indent(ind);
  printf("struct");

  if (sd->name) printf(" %s", sd->name);

  printf("\n");

  cspl_indent(ind);
  printf("{\n");

  ++ind;

  if (sd->members) cspl_members_dump(sd->members, ind);

  --ind;

  cspl_indent(ind);
  printf("};\n");
}

void cspl_members_dump(cspl_members *ms, unsigned int ind)
{
  int i;

  if (!ms) return;

  for (i = 0; i < ms->n; i++) cspl_member_dump(ms->member[i], ind);
}

void cspl_member_dump(cspl_member *m, unsigned int ind)
{
  cspl_array *arr;
  int i;

  if (!m) return;

  cspl_indent(ind);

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
      case cspl_source_type_TBD:
        printf("  /* source is not yet determined */");
        break;

      case cspl_source_type_project:
        printf("  /* from project */");
        break;

      case cspl_source_type_external:
        printf("  /* from external source */");
        break;

      case cspl_source_type_primitive:
        printf("  /* primitive */");
        break;

      default:
        break;
    }
    putchar('\n');
  }
}

void cspl_comment_dump(cspl_comment *c, unsigned int ind)
{
  int i;

  if (!c) return;

  if (c->n_lines)
  {
    cspl_indent(ind);
    printf("/*");
    if (c->n_lines > 1) printf("\n");
    else printf(" ");

    for (i = 0; i < c->n_lines; i++)
    {
      if (c->n_lines > 1)
      {
        cspl_indent(ind);
        printf(" *  %s\n", c->line[i]);
      }
      else printf("%s", c->line[i]);
    }

    if (c->n_lines > 1) cspl_indent(ind);
    printf(" */\n");
  }
}

