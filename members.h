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

#ifndef MEMBERS_H
#define MEMBERS_H

#include "member.h"

typedef struct csplat_members csplat_members;

struct csplat_members
{
  int n;
  csplat_member **member;
};

csplat_members *csplat_members_new(void);
void csplat_members_free(csplat_members *ms);
void csplat_members_add(csplat_members *es, csplat_member *m);
csplat_member *csplat_members_find_anonymous(csplat_members *ms);

#endif // MEMBERS_H
