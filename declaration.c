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
 *  @file declaration.c
 *
 *  @brief struct and functions to manage a C language declaration for
 *         enum, struct, or union
 */

#warning add internal annotation

#include <stdlib.h>
#include <string.h>

#include "declaration.h"

csplat_declaration *csplat_declaration_new(void)
{
  csplat_declaration *d = NULL;

  d = malloc(sizeof(csplat_declaration));
  if (d) memset(d, 0, sizeof(csplat_declaration));

  return d;
}

csplat_declaration *csplat_declaration_dup(csplat_declaration *d)
{
  csplat_declaration *new_d = NULL;

  if (!d) goto exit;

exit:
  return new_d;
}

void csplat_declaration_free(csplat_declaration *d)
{
  if (!d) goto exit;

  switch (d->type)
  {
    case csplat_declaration_type_enum: csplat_enum_free(d->en); break;
    case csplat_declaration_type_union: csplat_union_free(d->un); break;
    case csplat_declaration_type_struct: csplat_struct_free(d->st); break;
  }

  free(d);

exit:
  return;
}

csplat_member *csplat_declaration_find_anonymous(csplat_declaration *d)
{
  csplat_member *m = NULL;
  csplat_members *ms = NULL;

  switch (d->type)
  {
    case csplat_declaration_type_struct:
      ms = d->st ? d->st->members : NULL;
      break;

    default: break;
  }

  if (!ms) goto exit;

  m = csplat_members_find_anonymous(ms);

exit:
  return m;
}

char *csplat_declaration_get_name(csplat_declaration *d)
{
  switch (d->type)
  {
    case csplat_declaration_type_enum: return d->en->name;
    case csplat_declaration_type_union: return d->un->name;
    case csplat_declaration_type_struct: return d->st->name;
  }

  return d->en->name;
}

