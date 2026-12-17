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
 *  @file file.h
 *
 *  @brief struct and functions to manage a file path
 */

#ifndef FILE_H
#define FILE_H

typedef struct csplat_file csplat_file;

struct csplat_file
{
  char *path;
};

csplat_file *csplat_file_new(void);
void csplat_file_free(csplat_file *f);

#endif // FILE_H
