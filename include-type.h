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
 *  @file include-type.h
 *
 *  @brief enum that identifies available include file types (sources)
 */

#ifndef INCLUDE_TYPE_H
#define INCLUDE_TYPE_H

typedef enum
{
  csplat_include_type_system,  /**<  standard system include         */
  csplat_include_type_local,   /**<  local include file              */
  csplat_include_type_project  /**<  project generated include file  */
} csplat_include_type;

const char *csplat_include_type_to_string(csplat_include_type type);
csplat_include_type csplat_include_type_from_string(const char *s);

#endif // INCLUDE_TYPE_H
