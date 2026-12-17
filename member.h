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
 *  @file member.h
 *
 *  @brief struct and functions to manage members of a struct or union
 *         declaration
 */

#ifndef MEMBER_H
#define MEMBER_H

#include <stdbool.h>

#include "source-type.h"
#include "arrays.h"
#include "comment.h"

  /**
   *  @brief create type for 'struct csplat_member'
   */

typedef struct csplat_member csplat_member;

  /**
   *  @brief data that describes a struct or union member
   */

struct csplat_member
{
  char *type_name;            /**<  string defining member C type   */
  char *name;                 /**<  name of member                  */
  csplat_source_type source;  /**<  source member's type            */
  int n_pointers;             /**<  number of '*'s in member decl   */
  csplat_arrays *arrays;      /**<  list of array levels in member  */
  csplat_comment *comment;    /**<  comment associated with member  */
  bool has_stdbool;           /**<  flag, if type is stdbool type   */
  bool has_stdint;            /**<  flag, if type is stdint type    */
};

csplat_member *csplat_member_new(void);
csplat_member *csplat_member_dup(csplat_member *m);
void csplat_member_free(csplat_member *m);
char *csplat_member_variable_decl(csplat_member *m);
char *csplat_member_parameter_decl(csplat_member *m);
char *csplat_member_anonymous_parameter_decl(csplat_member *m);

#endif // MEMBER_H
