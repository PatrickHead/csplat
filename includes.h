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
 *  @file includes.h
 *
 *  @brief struct and functions to manage a list of @a include structs
 */

#ifndef INCLUDES_H
#define INCLUDES_H

#include <stdbool.h>

#include "include.h"

  /**
   *  @brief create a type for <i>struct csplat_includes</i>
   */

typedef struct csplat_includes csplat_includes;

  /**
   *  @brief data that tracks an array of @a include structs
   */

struct csplat_includes
{
  int n;                     /**<  length of array            */
  csplat_include **include;  /**<  array of @include structs  */
};

csplat_includes *csplat_includes_new(void);
void csplat_includes_free(csplat_includes *is);
void csplat_includes_add(csplat_includes *is, csplat_include *id);
bool csplat_include_exists(csplat_includes *is, const char *path);

#endif // INCLUDES_H
