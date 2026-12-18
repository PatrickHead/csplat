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
 *  @file array.c
 *
 *  @brief struct and functions to record single level of array declaration
 */

#include <stdlib.h>
#include <string.h>

#include "array.h"

  /**
   *  @brief  creates an instance of @a cspl_array struct
   *
   *  @par Parameters
   *         None.
   *
   *  @return pointer to @a cspl_array struct
   */

csplat_array *csplat_array_new(void)
{
  csplat_array *a = NULL;

  a = malloc(sizeof(csplat_array));
  if (a) memset(a, 0, sizeof(csplat_array));

  return a;
}

  /**
   *  @brief  creates a deep copy of @p a
   *
   *  @param a - pointer to @a cspl_array struct
   *
   *  @return pointer to @a cspl_array struct
   */

csplat_array *csplat_array_dup(csplat_array *a)
{
  csplat_array *new_a = NULL;

  if (!a) goto exit;

  new_a = csplat_array_new();
  if (!new_a) goto exit;

  new_a->size = a->size;

exit:
  return new_a;
}

  /**
   *  @brief  frees all memory allocated to @p p
   *
   *  @param p - pointer to @a cspl_array struct
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_array_free(csplat_array *a)
{
  if (!a) goto exit;

  free(a);

exit:
  return;
}

