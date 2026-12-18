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
 *  @file annotation-type.c
 *
 *  @brief enum and functions that identify style of code annotation
 */

#include <string.h>

#include "annotation-type.h"

  /**
   *  @brief  converts @a csplat_annotation_type to string representation
   *
   *  @param type - @a cspl_annotation_type value
   *
   *  @return string containing text version of annotation type
   */

const char *csplat_annotation_type_to_string(csplat_annotation_type type)
{
  switch (type)
  {
    case csplat_annotation_type_none: return "none";
    case csplat_annotation_type_plain: return "plain";
    case csplat_annotation_type_doxygen: return "doxygen";
  }

  return "none";
}

  /**
   *  @brief  converts string representation to @a csplat_annotation_type value
   *
   *  @param s - string containing text version of annotation type
   *
   *  @return @a csplat_annotation_type value
   */

csplat_annotation_type csplat_annotation_type_from_string(const char *s)
{
  if (!s) return csplat_annotation_type_none;

  if (!strcasecmp(s, "none")) return csplat_annotation_type_none;
  else if (!strcasecmp(s, "plain")) return csplat_annotation_type_plain;
  else if (!strcasecmp(s, "doxygen")) return csplat_annotation_type_doxygen;

  return csplat_annotation_type_none;
}

