#include <stdlib.h>
#include <string.h>

#include "cspl-declaration.h"

cspl_declaration *cspl_declaration_new(void)
{
  cspl_declaration *d = NULL;

  d = malloc(sizeof(cspl_declaration));
  if (d) memset(d, 0, sizeof(cspl_declaration));

  return d;
}

cspl_declaration *cspl_declaration_dup(cspl_declaration *d)
{
  cspl_declaration *new_d = NULL;

  if (!d) goto exit;

exit:
  return new_d;
}

void cspl_declaration_free(cspl_declaration *d)
{
  if (!d) goto exit;

  switch (d->type)
  {
    case cspl_declaration_type_enum: cspl_enum_free(d->en); break;
    case cspl_declaration_type_union: cspl_union_free(d->un); break;
    case cspl_declaration_type_struct: cspl_struct_free(d->st); break;
  }

  free(d);

exit:
  return;
}

cspl_member *cspl_declaration_find_anonymous(cspl_declaration *d)
{
  cspl_member *m = NULL;
  cspl_members *ms = NULL;

  switch (d->type)
  {
    case cspl_declaration_type_struct:
      ms = d->st ? d->st->members : NULL;
      break;

    default: break;
  }

  if (!ms) goto exit;

  m = cspl_members_find_anonymous(ms);

exit:
  return m;
}

char *cspl_declaration_get_name(cspl_declaration *d)
{
  switch (d->type)
  {
    case cspl_declaration_type_enum: return d->en->name;
    case cspl_declaration_type_union: return d->un->name;
    case cspl_declaration_type_struct: return d->st->name;
  }

  return d->en->name;
}

