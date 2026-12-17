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
 *  @file include.h
 *
 *  @brief struct and functions to track project include files
 *
 *         NOTE:  include files can be explicitly called out in the
 *                declaration configuration file, or ones that are generated
 *                by the project
 */

#ifndef INCLUDE_H
#define INCLUDE_H

#include "include-type.h"

typedef struct csplat_include csplat_include;

  /*
   *  @brief data describing include file
   */

struct csplat_include
{
  csplat_include_type type;  /**<  source type of include file            */
  char *path;                /**<  pathname of include file               */
  bool parsed;               /**<  flag, true if already parsed           */
};

csplat_include *csplat_include_new(void);
void csplat_include_free(csplat_include *id);

#endif // INCLUDE_H
