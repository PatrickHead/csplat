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
 *  @file include-directories.h
 *
 *  @brief a list of directories for include files and generated Makefiles
 */

#ifndef INCLUDE_DIRECTORIES_H
#define INCLUDE_DIRECTORIES_H

typedef struct csplat_include_directories csplat_include_directories;

  /*
   *  @brief data to track an array of directory paths
   */

struct csplat_include_directories
{
  int n;       /**<  number of items in list          */
  char **dir;  /**<  array of directory path strings  */
};

csplat_include_directories *csplat_include_directories_new(void);
void csplat_include_directories_free(csplat_include_directories *ids);
void csplat_include_directories_add(csplat_include_directories *ids, char *d);

#endif // INCLUDE_DIRECTORIES_H

