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
 *  @file struct.h
 *
 *  @brief struct and functions to handle an struct decl
 */

#ifndef STRUCT_H
#define STRUCT_H

#include "comment.h"
#include "members.h"
#include "includes.h"

  /**
   *  @brief create type for 'struct csplat_struct'
   */

typedef struct csplat_struct csplat_struct;

  /**
   *  @brief data that defines a struct declaration
   */

struct csplat_struct
{
  char *name;                 /**<  name of this struct                 */
  csplat_comment *comment;    /**<  comment associated with this decl   */
  csplat_members *members;    /**<  list of members of this struct      */
  csplat_includes *includes;  /**<  list of includes used by this decl  */
};

csplat_struct *csplat_struct_new(void);
void csplat_struct_free(csplat_struct *s);

#endif // STRUCT_H
