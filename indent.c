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
 *  @file indent.c
 *
 *  @brief helper function to indent generated output
 */

#include <stdio.h>

#include "indent.h"

#define INDENT_SPACES 2  /**<  spaces per indent  */

  /**
   *  @brief  emits INDENT_SPACES @p indent number of times
   *
   *  @param indent - number of indents
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_indent(unsigned int indent)
{
  int i;

  for (i = 0; i < indent * INDENT_SPACES; i++) putchar(' ');
}

