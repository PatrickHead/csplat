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
 *  @file annotation-type.h
 *
 *  @brief enum and functions that identify style of code annotation
 */

#ifndef ANNOTATION_TYPE_H
#define ANNOTATION_TYPE_H

typedef enum csplat_annotation_type csplat_annotation_type;

enum csplat_annotation_type
{
  csplat_annotation_type_none,
  csplat_annotation_type_plain,
  csplat_annotation_type_doxygen
};

const char *csplat_annotation_type_to_string(csplat_annotation_type type);
csplat_annotation_type csplat_annotation_type_from_string(const char *s);

#endif // ANNOTATION_TYPE_H
