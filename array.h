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
 *  @file array.h
 *
 *  @brief struct and functions to record single level of array declaration
 */

#ifndef ARRAY_H
#define ARRAY_H

typedef struct csplat_array csplat_array;

  /**
   *   @brief metadata for a single level of an array decl
   */

struct csplat_array
{
  unsigned int size;  /**<  number of elements in array at this level  */
};

csplat_array *csplat_array_new(void);
csplat_array *csplat_array_dup(csplat_array *a);
void csplat_array_free(csplat_array *a);

#endif // ARRAY_H
