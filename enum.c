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
 *  @file enum.c
 *
 *  @brief struct and functions to handle an enum decl
 */

#include <stdlib.h>
#include <string.h>

#include "enum.h"

  /**
   *  @brief  creates an instance of @a cspl_enum struct
   *
   *  @par Parameters
   *         None.
   *
   *  @return pointer to @a cspl_enum struct
   */

csplat_enum *csplat_enum_new(void)
{
  csplat_enum *e = NULL;

  e = malloc(sizeof(csplat_enum));
  if (e) memset(e, 0, sizeof(csplat_enum));

  return e;
}

  /**
   *  @brief  frees all memory allocated to @p e
   *
   *  @param e - pointer to @a cspl_enum struct
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_enum_free(csplat_enum *e)
{
  if (!e) return;
  if (e->name) free(e->name);
  if (e->comment) csplat_comment_free(e->comment);
  if (e->enumerations) csplat_enumerations_free(e->enumerations);
  free(e);
}

