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

#ifndef INCLUDE_H
#define INCLUDE_H

#include "include-type.h"

typedef struct csplat_include csplat_include;

struct csplat_include
{
  csplat_include_type type;
  char *path;
  bool parsed;
};

csplat_include *csplat_include_new(void);
void csplat_include_free(csplat_include *id);

#endif // INCLUDE_H
