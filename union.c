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
 *  @file union.c
 *
 *  @brief struct and functions to handle an union decl
 */


#warning add internal annotation

#include <stdlib.h>
#include <string.h>

#include "union.h"

csplat_union *csplat_union_new(void)
{
  csplat_union *u = NULL;

  u = malloc(sizeof(csplat_union));
  if (u) memset(u, 0, sizeof(csplat_union));

  return u;
}

void csplat_union_free(csplat_union *u)
{
  if (!u) return;
  if (u->name) free(u->name);
  if (u->comment) csplat_comment_free(u->comment);
  if (u->members) csplat_members_free(u->members);
  if (u->includes) csplat_includes_free(u->includes);
  free(u);
}

