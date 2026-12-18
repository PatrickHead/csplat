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
 *  @file enumerations.c
 *
 *  @brief struct and functions to handle an array of @a enumeration
 */

#include <stdlib.h>
#include <string.h>

#include "enumerations.h"

  /**
   *  @brief  creates an instance of @a cspl_enumerations struct
   *
   *  @par Parameters
   *         None.
   *
   *  @return pointer to @a cspl_enumerations struct
   */

csplat_enumerations *csplat_enumerations_new(void)
{
  csplat_enumerations *es = NULL;

  es = malloc(sizeof(csplat_enumerations));
  if (es) memset(es, 0, sizeof(csplat_enumerations));

  return es;
}

  /**
   *  @brief  frees all memory allocated to @p es
   *
   *  @param es - pointer to @a cspl_enumerations struct
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_enumerations_free(csplat_enumerations *es)
{
  int i;

  if (!es) goto exit;

  for (i = 0; i < es->n; i++)
    csplat_enumeration_free(es->enumeration[i]);
  if (es->enumeration) free(es->enumeration);
  free(es);

exit:
  return;
}

  /**
   *  @brief  adds @a cspl_enumeration to @p es
   *
   *  @param es - pointer to @a cspl_enumerations struct
   *  @param e - pointer to @a cspl_enumeration struct
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_enumerations_add(csplat_enumerations *es, csplat_enumeration *e)
{
  csplat_enumeration **tmp;

  if (!es || !e) goto exit;

  tmp = realloc(es->enumeration, sizeof(csplat_enumeration *) * (es->n + 1));
  if (!tmp) goto exit;
  es->enumeration = tmp;

  es->enumeration[es->n] = e;

  ++es->n;

exit:
  return;
}

