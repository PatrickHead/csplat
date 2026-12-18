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
 *  @file license-type.c
 *
 *  @brief enum to identify license type that is include in generated code
 */

#include <string.h>

#include "license-type.h"

  /**
   *  @brief  converts @a csplat_license_type to string representation
   *
   *  @param type - @a cspl_license_type value
   *
   *  @return string containing text version of license type
   */

const char *csplat_license_type_to_string(csplat_license_type type)
{
  switch (type)
  {
    case csplat_license_type_none: return "none";
    case csplat_license_type_GPL_v3: return "gplv3";
    case csplat_license_type_LGPL_v3: return "lgplv3";
    case csplat_license_type_public_domain: return "publicdomain";
  }

  return "none";
}

  /**
   *  @brief  converts string representation to @a csplat_license_type value
   *
   *  @param s - string containing text version of license type
   *
   *  @return @a csplat_license_type value
   */

csplat_license_type csplat_license_type_from_string(const char *s)
{
  csplat_license_type type = csplat_license_type_none;

  if (!s) goto exit;

  if (!strcasecmp(s, "gplv3"))
    type = csplat_license_type_GPL_v3;
  else if (!strcasecmp(s, "lgplv3"))
    type = csplat_license_type_LGPL_v3;
  else if (!strcasecmp(s, "publicdomain"))
    type = csplat_license_type_public_domain;

exit:
  return type;
}

