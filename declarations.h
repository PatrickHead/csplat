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
 *  @file declarations.h
 *
 *  @brief struct and functions to manage an array of @a declaration
 */

#ifndef DECLARATIONS_H
#define DECLARATIONS_H

#include "declaration.h"

typedef struct csplat_declarations csplat_declarations;

  /**
   *  @brief @a declaration list data
   */

struct csplat_declarations
{
  int n;                             /**<  number in list         */
  csplat_declaration **declaration;  /**<  array of declarations  */
};

csplat_declarations *csplat_declarations_new(void);
void csplat_declarations_free(csplat_declarations *ds);
void csplat_declarations_add(csplat_declarations *ds, csplat_declaration *d);
csplat_declaration *csplat_declarations_find(csplat_declarations *ds,
                                         const char *name);
bool csplat_declaration_exists(csplat_declarations *ds, const char *name);

#endif // DECLARATIONS_H
