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
 *  @file include.c
 *
 *  @brief struct and functions to track project include files
 *
 *         NOTE:  include files can be explicitly called out in the
 *                declaration configuration file, or ones that are generated
 *                by the project
 */

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "include.h"

  /**
   *  @brief  creates an instance of @a cspl_include struct
   *
   *  @par Parameters
   *         None.
   *
   *  @return pointer to @a cspl_include struct
   */

csplat_include *csplat_include_new(void)
{
  csplat_include *id = NULL;

  id = malloc(sizeof(csplat_include));
  if (id) memset(id, 0, sizeof(csplat_include));

  return id;
}

  /**
   *  @brief  frees all memory allocated to @p id
   *
   *  @param id - pointer to @a cspl_include struct
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_include_free(csplat_include *id)
{
  if (!id) return;
  if (id->path) free(id->path);
  free(id);
}

