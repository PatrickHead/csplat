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
 *  @file enumeration.c
 *
 *  @brief struct and functions to handle an individual named value in an enum
 */

#include <stdlib.h>
#include <string.h>

#include "enumeration.h"

#define ENUM_DEFAULT -1  /**<  indicates default enumeration value  */

  /**
   *  @brief  creates an instance of @a cspl_enumeration struct
   *
   *  @par Parameters
   *         None.
   *
   *  @return pointer to @a cspl_enumeration struct
   */

csplat_enumeration *csplat_enumeration_new(void)
{
  csplat_enumeration *e = NULL;

  e = malloc(sizeof(csplat_enumeration));
  if (e) memset(e, 0, sizeof(csplat_enumeration));

  e->value = ENUM_DEFAULT;

  return e;
}

  /**
   *  @brief  frees all memory allocated to @p e
   *
   *  @param e - pointer to @a cspl_enumeration struct
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_enumeration_free(csplat_enumeration *e)
{
  if (!e) goto exit;

  if (e->name) free(e->name);
  if (e->comment) csplat_comment_free(e->comment);
  free(e);

exit:
  return;
}

