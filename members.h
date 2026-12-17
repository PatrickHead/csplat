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
 *  @file members.h
 *
 *  @brief struct and functions to manage a list of @a member structs
 */

#ifndef MEMBERS_H
#define MEMBERS_H

#include "member.h"

  /**
   *  @brief create a type for 'struct csplat_members'
   */

typedef struct csplat_members csplat_members;

  /**
   *  @brief data to manage an array of @a member structs
   */

struct csplat_members
{
  int n;                   /**<  size of array               */
  csplat_member **member;  /**<  array of @a member structs  */
};

csplat_members *csplat_members_new(void);
void csplat_members_free(csplat_members *ms);
void csplat_members_add(csplat_members *es, csplat_member *m);
csplat_member *csplat_members_find_anonymous(csplat_members *ms);

#endif // MEMBERS_H
