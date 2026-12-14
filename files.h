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

/** @file FILENAME.h
 *
 *  @brief DESCRIPTION
 */

#ifndef FILES_H
#define FILES_H

#include "file.h"

typedef struct csplat_files csplat_files;

struct csplat_files
{
  int n;
  csplat_file **file;
};

csplat_files *csplat_files_new(void);

void csplat_files_free(csplat_files *fs);
void csplat_files_add(csplat_files *fs, csplat_file *f);

#endif // FILES_H
