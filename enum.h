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
 *  @file enum.h
 *
 *  @brief struct and functions to handle an enum decl
 */

#ifndef ENUM_H
#define ENUM_H

#include "comment.h"
#include "enumerations.h"

#define ENUM_DEFAULT -1

typedef struct csplat_enum csplat_enum;

  /**
   *  @brief enum decl data
   */

struct csplat_enum
{
  char *name;                        /**<  name of enum decl                 */
  csplat_comment *comment;           /**<  comment associated with enum decl */
  csplat_enumerations *enumerations; /**<  list of @a enumeration            */
};

csplat_enum *csplat_enum_new(void);
void csplat_enum_free(csplat_enum *e);

#endif // ENUM_H
