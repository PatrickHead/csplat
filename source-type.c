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

#include <string.h>

#include "source-type.h"

  /**
   *  @brief  converts @a csplat_source_type to string representation
   *
   *  @param type - @a cspl_source_type value
   *
   *  @return string containing text version of source type
   */

const char *csplat_source_type_to_string(csplat_source_type type)
{
  switch (type)
  {
    case csplat_source_type_primitive:
      return "csplat_source_type_primitive";
      break;

    case csplat_source_type_external:
      return "csplat_source_type_external";
      break;

    case csplat_source_type_project:
      return "csplat_source_type_project";
      break;

    case csplat_source_type_TBD:
      return "csplat_source_type_TBD";
      break;
  }

  return "[UNKNOWN]";
}

  /**
   *  @brief  converts string representation to @a csplat_source_type value
   *
   *  @param s - string containing text version of source type
   *
   *  @return @a csplat_source_type value
   */

csplat_source_type csplat_source_type_from_string(const char *s)
{
  if (!s) goto exit;

  if (!strncasecmp(s, "csplat_source_type_primitive", 26) ||
      !strncasecmp(s, "primitive", 9))
    return csplat_source_type_primitive;

  if (!strncasecmp(s, "csplat_source_type_external", 25) ||
      !strncasecmp(s, "external", 8))
    return csplat_source_type_external;

  if (!strncasecmp(s, "csplat_source_type_project", 24) ||
      !strncasecmp(s, "project", 7))
    return csplat_source_type_project;

  if (!strncasecmp(s, "csplat_source_type_TBD", 20) ||
      !strncasecmp(s, "TBD", 3))
    return csplat_source_type_project;

exit:
  return csplat_source_type_primitive;
}

