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
 *  @file file.c
 *
 *  @brief struct and functions to manage a file path
 */

#include <stdlib.h>
#include <string.h>

#include "file.h"

  /**
   *  @brief  creates an instance of @a cspl_file struct
   *
   *  @par Parameters
   *         None.
   *
   *  @return pointer to @a cspl_file struct
   */

csplat_file *csplat_file_new(void)
{
  csplat_file *f = NULL;

  f = malloc(sizeof(csplat_file));
  if (f) memset(f, 0, sizeof(csplat_file));

  return f;
}

  /**
   *  @brief  frees all memory allocated to @p f
   *
   *  @param f - pointer to @a cspl_file struct
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_file_free(csplat_file *f)
{
  if (!f) return;
  if (f->path) free(f->path);
  free(f);
}

