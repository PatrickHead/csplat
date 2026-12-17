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
 *  @file comment.h
 *
 *  @brief struct and functions to hold code comments
 */

#ifndef COMMENT_H
#define COMMENT_H

#include "annotation-type.h"

typedef struct csplat_comment csplat_comment;

  /**
   *  @brief list of strings that constitute a code comment section
   */

struct csplat_comment
{
  int n_lines;
  char **line;
};

csplat_comment *csplat_comment_new(void);
csplat_comment *csplat_comment_dup(csplat_comment *c);
void csplat_comment_free(csplat_comment *c);
void csplat_comment_add_line(csplat_comment *c, char *line);
char *format_comment_lines(csplat_comment *c,
                           int field_width,
                           csplat_annotation_type a_type);

#endif // COMMENT_H
