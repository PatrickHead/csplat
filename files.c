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
 *  @file files.c
 *
 *  @brief struct and function to handle a list of @a file
 */

#include <stdlib.h>
#include <string.h>

#include "files.h"

  /**
   *  @brief  creates an instance of @a cspl_files struct
   *
   *  @par Parameters
   *         None.
   *
   *  @return pointer to @a cspl_files struct
   */

csplat_files *csplat_files_new(void)
{
  csplat_files *fs = NULL;

  fs = malloc(sizeof(csplat_files));
  if (fs) memset(fs, 0, sizeof(csplat_files));

  return fs;
}

  /**
   *  @brief  frees all memory allocated to @p fs
   *
   *  @param fs - pointer to @a cspl_files struct
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_files_free(csplat_files *fs)
{
  int i;

  if (!fs) goto exit;

  for (i = 0; i < fs->n; i++)
    csplat_file_free(fs->file[i]);
  free(fs);

exit:
  return;
}

  /**
   *  @brief adds @a cspl_file to @p fs
   *
   *  @param fs - pointer to @a cspl_files struct
   *  @param f - pointer to @a cspl_file struct
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_files_add(csplat_files *fs, csplat_file *f)
{
  csplat_file **tmp;

  if (!fs || !f) goto exit;

  tmp = realloc(fs->file, sizeof(csplat_file *) * (fs->n + 1));
  if (!tmp) goto exit;
  fs->file = tmp;

  fs->file[fs->n] = f;

  ++fs->n;

exit:
  return;
}

