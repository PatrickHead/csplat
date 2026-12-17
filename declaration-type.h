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
 *  @file declaration-type.h
 *
 *  @brief enum and functions that identify type of @a declaration
 */

#ifndef DECLARATION_TYPE_H
#define DECLARATION_TYPE_H

typedef enum
{
  csplat_declaration_type_enum,   /**<  enum    */
  csplat_declaration_type_union,  /**<  union   */
  csplat_declaration_type_struct  /**<  struct  */
} csplat_declaration_type;

const char *csplat_declaration_type_to_string(csplat_declaration_type type);
csplat_declaration_type csplat_declaration_type_from_string(const char *s);

#endif // DECLARATION_TYPE_H
