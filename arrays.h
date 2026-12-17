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
 *  @file arrays.h
 *
 *  @brief struct and functions to manage an array of @a array
 */

#ifndef ARRAYS_H
#define ARRAYS_H

#include "array.h"

typedef struct csplat_arrays csplat_arrays;

  /**
   *  @brief handler for an array of @a array   
   */

struct csplat_arrays
{
  int n;
  csplat_array **array;
};

csplat_arrays *csplat_arrays_new(void);
csplat_arrays *csplat_arrays_dup(csplat_arrays *as);
void csplat_arrays_free(csplat_arrays *as);
void csplat_arrays_add(csplat_arrays *as, csplat_array *a);

#endif // ARRAYS_H
