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
 *  @file declaration-type.c
 *
 *  @brief enum and functions that identify type of @a declaration
 */

#include <string.h>

#include "declaration-type.h"

  /**
   *  @brief  converts @a csplat_declaration_type to string representation
   *
   *  @param type - @a cspl_declaration_type value
   *
   *  @return string containing text version of declaration type
   */

const char *csplat_declaration_type_to_string(csplat_declaration_type type)
{
  switch (type)
  {
    case csplat_declaration_type_enum:
      return "csplat_declaration_type_enum";
      break;

    case csplat_declaration_type_union:
      return "csplat_declaration_type_union";
      break;

    case csplat_declaration_type_struct:
      return "csplat_declaration_type_struct";
      break;
  }

  return "[UNKNOWN]";
}

  /**
   *  @brief  converts string representation to @a csplat_declaration_type value
   *
   *  @param s - string containing text version of declaration type
   *
   *  @return @a csplat_declaration_type value
   */

csplat_declaration_type csplat_declaration_type_from_string(const char *s)
{
  if (!s) goto exit;

  if (!strncasecmp(s, "csplat_declaration_type_enum", 26) ||
      !strncasecmp(s, "enum", 4))
    return csplat_declaration_type_enum;

  if (!strncasecmp(s, "csplat_declaration_type_union", 27) ||
      !strncasecmp(s, "union", 5))
    return csplat_declaration_type_union;

  if (!strncasecmp(s, "csplat_declaration_type_struct", 28) ||
      !strncasecmp(s, "struct", 6))
    return csplat_declaration_type_struct;

exit:
  return csplat_declaration_type_enum;
}

