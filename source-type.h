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
 *  @file source-type.h
 *
 *  @brief enum to identify source type of declarations
 */

#ifndef SOURCE_TYPE_H
#define SOURCE_TYPE_H

  /**
   *  @brief available source types,  TBD is used when type has not yet been
   *         confirmed
   */

typedef enum
{
  csplat_source_type_primitive,  /**<  C language primitive type  */
  csplat_source_type_external,   /**<  externally defined type    */
  csplat_source_type_project,    /**<  type internal to project   */
  csplat_source_type_TBD         /**<  not yet determined         */
} csplat_source_type;

const char *csplat_source_type_to_string(csplat_source_type type);
csplat_source_type csplat_source_type_from_string(const char *s);

#endif // SOURCE_TYPE_H
