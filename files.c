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

#warning add internal annotation

#include <stdlib.h>
#include <string.h>

#include "files.h"

csplat_files *csplat_files_new(void)
{
  csplat_files *fs = NULL;

  fs = malloc(sizeof(csplat_files));
  if (fs) memset(fs, 0, sizeof(csplat_files));

  return fs;
}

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

