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
 *  @file enumerations.h
 *
 *  @brief struct and functions to handle an array of @a enumeration
 */

#ifndef ENUMERATIONS_H
#define ENUMERATIONS_H

#include "enumeration.h"

typedef struct csplat_enumerations csplat_enumerations;

  /**
   *  @brief metadata for array of @a enumeration
   */

struct csplat_enumerations
{
  int n;                             /**<  number in list  */
  csplat_enumeration **enumeration;  /**<  array           */
};
  
csplat_enumerations *csplat_enumerations_new(void);
void csplat_enumerations_free(csplat_enumerations *es);
void csplat_enumerations_add(csplat_enumerations *es, csplat_enumeration *e);

#endif // ENUMERATIONS_H
