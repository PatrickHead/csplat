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
 *  @file include-directories.c
 *
 *  @brief a list of directories for include files and generated Makefiles
 */

#include <stdlib.h>
#include <string.h>

#include "include-directories.h"

  /**
   *  @brief  creates an instance of @a cspl_include_directories struct
   *
   *  @par Parameters
   *         None.
   *
   *  @return pointer to @a cspl_include_directories struct
   */

csplat_include_directories *csplat_include_directories_new(void)
{
  csplat_include_directories *ids = NULL;

  ids = malloc(sizeof(csplat_include_directories));
  if (ids) memset(ids, 0, sizeof(csplat_include_directories));

  return ids;
}

  /**
   *  @brief  frees all memory allocated to @p ids
   *
   *  @param ids - pointer to @a cspl_include_directories struct
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_include_directories_free(csplat_include_directories *ids)
{
  int i;

  if (!ids) goto exit;

  for (i = 0; i < ids->n; i++) free(ids->dir[i]);
  if (ids->dir) free(ids->dir);
  free(ids);

exit:
  return;
}

  /**
   *  @brief adds @p d to @p ids
   *
   *  @param ids - pointer to @a cspl_include_directories struct
   *  @param d - string containing include directory to add
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_include_directories_add(csplat_include_directories *ids, char *d)
{
  char **tmp;

  if (!ids || !d) goto exit;

  tmp = realloc(ids->dir, sizeof(char *) * (ids->n + 1));
  if (!tmp) goto exit;
  ids->dir = tmp;

  ids->dir[ids->n] = d;

  ++ids->n;

exit:
  return;
}

