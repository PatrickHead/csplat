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
 *  @file declaration.h
 *
 *  @brief struct and functions to manage a C language declaration for
 *         enum, struct, or union
*/

#ifndef DECLARATION_H
#define DECLARATION_H

#include "declaration-type.h"
#include "enum.h"
#include "union.h"
#include "struct.h"

typedef struct csplat_member csplat_member;

typedef struct csplat_declaration csplat_declaration;

  /**
   *  @brief metadata for decl
   */

struct csplat_declaration
{
  csplat_declaration_type type;  /**<  type of decl  */
  union
  {
    csplat_enum *en;             /**<  enum          */
    csplat_union *un;            /**<  union         */
    csplat_struct *st;           /**<  struct        */
  };
};

csplat_declaration *csplat_declaration_new(void);
csplat_declaration *csplat_declaration_dup(csplat_declaration *d);
void csplat_declaration_free(csplat_declaration *d);
csplat_member *csplat_declaration_find_anonymous(csplat_declaration *d);
char *csplat_declaration_get_name(csplat_declaration *d);

#endif // DECLARATION_H
