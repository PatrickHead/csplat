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
 *  @file arrays.c
 *
 *  @brief struct and functions to manage an array of @a array
 */

#include <stdlib.h>
#include <string.h>

#include "arrays.h"

  /**
   *  @brief  creates an instance of @a cspl_arrays struct
   *
   *  @par Parameters
   *         None.
   *
   *  @return pointer to @a cspl_arrays struct
   */

csplat_arrays *csplat_arrays_new(void)
{
  csplat_arrays *as = NULL;

  as = malloc(sizeof(csplat_arrays));
  if (as) memset(as, 0, sizeof(csplat_arrays));

  return as;
}

  /**
   *  @brief  creates a deep copy of @p as
   *
   *  @param as - pointer to @a cspl_arrays struct
   *
   *  @return pointer to @a cspl_arrays struct
   */

csplat_arrays *csplat_arrays_dup(csplat_arrays *as)
{
  csplat_arrays *new_as = NULL;
  csplat_array *new_a = NULL;
  int i;

  if (!as) goto exit;

  new_as = csplat_arrays_new();
  if (!new_as) goto exit;

  for (i = 0; i < as->n; i++)
  {
    new_a = csplat_array_dup(as->array[i]);
    if (!new_a) continue;
    csplat_arrays_add(new_as, new_a);
  }

exit:
  return new_as;
}

  /**
   *  @brief  frees all memory allocated to @p as
   *
   *  @param as - pointer to @a cspl_arrays struct
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_arrays_free(csplat_arrays *as)
{
  int i;

  if (!as) goto exit;

  for (i = 0; i < as->n; i++)
    csplat_array_free(as->array[i]);
  if (as->array) free(as->array);
  free(as);

exit:
  return;
}

  /**
   *  @brief  adds @a cspl_array to @p as
   *
   *  @param as - pointer to @a cspl_arrays struct
   *  @param a - pointer to @a cspl_array struct
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_arrays_add(csplat_arrays *as, csplat_array *a)
{
  csplat_array **tmp;

  if (!as || !a) goto exit;

  tmp = realloc(as->array, sizeof(csplat_array *) * (as->n + 1));
  if (!tmp) goto exit;
  as->array = tmp;

  as->array[as->n] = a;

  ++as->n;

exit:
  return;
}

