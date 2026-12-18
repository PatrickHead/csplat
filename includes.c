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
 *  @file includes.c
 *
 *  @brief struct and functions to manage a list of @a include structs
 */

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "includes.h"

  /**
   *  @brief  creates an instance of @a cspl_includes struct
   *
   *  @par Parameters
   *         None.
   *
   *  @return pointer to @a cspl_includes struct
   */

csplat_includes *csplat_includes_new(void)
{
  csplat_includes *is = NULL;

  is = malloc(sizeof(csplat_includes));
  if (is) memset(is, 0, sizeof(csplat_includes));

  return is;
}

  /**
   *  @brief  frees all memory allocated to @p is
   *
   *  @param is - pointer to @a cspl_includes struct
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_includes_free(csplat_includes *is)
{
  int i;

  if (!is) goto exit;

  for (i = 0; i < is->n; i++)
    csplat_include_free(is->include[i]);
  if (is->include) free(is->include);
  free(is);

exit:
  return;
}

  /**
   *  @brief adds @a cspl_include to @p is
   *
   *  @param is - pointer to @a cspl_includes struct
   *  @param i - pointer to @a cspl_include struct
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_includes_add(csplat_includes *is, csplat_include *id)
{
  csplat_include **tmp;

  if (!is || !id) goto exit;

  tmp = realloc(is->include, sizeof(csplat_include *) * (is->n + 1));
  if (!tmp) goto exit;
  is->include = tmp;

  is->include[is->n] = id;

  ++is->n;

exit:
  return;
}

  /**
   *  @brief indicates when @p path exists in @p is
   *
   *  @param is - pointer to @a cspl_includes struct
   *  @param path - string containing string to match in *p is
   *
   *  @return true if @p name exists, NULL if not
   */

bool csplat_include_exists(csplat_includes *is, const char *path)
{
  int i;

  if (!is || !path) goto exit;

  for (i = 0; i < is->n; i++)
    if (!strcmp(path, is->include[i]->path))
      return true;

exit:
  return false;
}

