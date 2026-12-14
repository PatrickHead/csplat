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

/** @file FILENAME.h
 *
 *  @brief DESCRIPTION
 */

#ifndef MEMBER_H
#define MEMBER_H

#include <stdbool.h>

#include "source-type.h"
#include "arrays.h"
#include "comment.h"

typedef struct csplat_member csplat_member;

struct csplat_member
{
  char *type_name;
  char *name;
  csplat_source_type source;
  int n_pointers;
  csplat_arrays *arrays;
  csplat_comment *comment;
  bool has_stdbool;
  bool has_stdint;
};

csplat_member *csplat_member_new(void);
csplat_member *csplat_member_dup(csplat_member *m);
void csplat_member_free(csplat_member *m);
char *csplat_member_variable_decl(csplat_member *m);
char *csplat_member_parameter_decl(csplat_member *m);
char *csplat_member_anonymous_parameter_decl(csplat_member *m);

#endif // MEMBER_H
