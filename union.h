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
 *  @file union.h
 *
 *  @brief struct and functions to handle an union decl
 */

#ifndef UNION_H
#define UNION_H

#include "comment.h"
#include "members.h"
#include "includes.h"

  /**
   *  @brief create a type for 'struct csplat_union'
   */

typedef struct csplat_union csplat_union;

  /**
   *  @brief data that defines a union declaration
   */

struct csplat_union
{
  char *name;                 /**<  name of this union                  */
  csplat_comment *comment;    /**<  comment associated with this decl   */
  csplat_members *members;    /**<  list of members of this union       */
  csplat_includes *includes;  /**<  list of includes used by this decl  */
};

csplat_union *csplat_union_new(void);
void csplat_union_free(csplat_union *u);

#endif // UNION_H
