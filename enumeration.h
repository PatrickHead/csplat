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
 *  @file enumeration.h
 *
 *  @brief struct and functions to handle an individual named value in an enum
 */

#ifndef ENUMERATION_H
#define ENUMERATION_H

#include "comment.h"

typedef struct csplat_enumeration csplat_enumeration;

  /**
   *  @brief  enumeration decl metadata
   */

struct csplat_enumeration
{
  char *name;               /**<  name of enumeration                  */
  int value;                /**<  value of enumeration                 */
  csplat_comment *comment;  /**<  comment associated with enumeration  */
};

csplat_enumeration *csplat_enumeration_new(void);
void csplat_enumeration_free(csplat_enumeration *e);

#endif // ENUMERATION_H
