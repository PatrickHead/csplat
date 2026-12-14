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

#ifndef LICENSE_TYPE_H
#define LICENSE_TYPE_H

typedef enum csplat_license_type csplat_license_type;

enum csplat_license_type
{
  csplat_license_type_none = 0,      /**<  no license                  */
  csplat_license_type_GPL_v3,        /**<  GPL v3                      */
  csplat_license_type_LGPL_v3,       /**<  LGPL v3                     */
  csplat_license_type_public_domain  /**<  public domain, non-license  */
};

const char *csplat_license_type_to_string(csplat_license_type type);
csplat_license_type csplat_license_type_from_string(const char *s);

#endif // LICENSE_TYPE_H
