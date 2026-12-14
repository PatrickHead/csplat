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

#ifndef UNION_H
#define UNION_H

#include "comment.h"
#include "members.h"
#include "includes.h"

typedef struct csplat_union csplat_union;

struct csplat_union
{
  char *name;
  csplat_comment *comment;
  csplat_members *members;
  csplat_includes *includes;
};

csplat_union *csplat_union_new(void);
void csplat_union_free(csplat_union *u);

#endif // UNION_H
