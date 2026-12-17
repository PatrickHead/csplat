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
 *  @file struct.c
 *
 *  @brief struct and functions to handle an struct decl
 */

#warning add internal annotation

#include <stdlib.h>
#include <string.h>

#include "struct.h"

csplat_struct *csplat_struct_new(void)
{
  csplat_struct *s = NULL;

  s = malloc(sizeof(csplat_struct));
  if (s) memset(s, 0, sizeof(csplat_struct));

  return s;
}

void csplat_struct_free(csplat_struct *s)
{
  if (!s) return;
  if (s->name) free(s->name);
  if (s->comment) csplat_comment_free(s->comment);
  if (s->members) csplat_members_free(s->members);
  if (s->includes) csplat_includes_free(s->includes);
  free(s);
}

