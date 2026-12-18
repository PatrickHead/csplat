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
 *  @file comment.c
 *
 *  @brief struct and functions to hold code comments
 */

#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "strapp.h"
#include "comment.h"

  /**
   *  @brief creates a new instance of a @a csplat_comment struct
   *
   *  @par Parameters
   *         None.
   *
   *  @return pointer to new @a csplat_comment struct
   */

csplat_comment *csplat_comment_new(void)
{
  csplat_comment *c = NULL;

  c = malloc(sizeof(csplat_comment));
  if (c) memset(c, 0, sizeof(csplat_comment));

  return c;
}

  /**
   *  @brief creates a copy of a @p c
   *
   *  @param c - pointer to @a csplat_comment to copy
   *
   *  @return pointer to new @a csplat_comment struct
   */

csplat_comment *csplat_comment_dup(csplat_comment *c)
{
  csplat_comment *nc = NULL;
  int i;

  if (!c) goto exit;

  nc = csplat_comment_new();
  if (!nc) goto exit;

  for (i = 0; i < c->n_lines; i++) csplat_comment_add_line(nc, c->line[i]);

exit:
  return nc;
}

  /**
   *  @brief frees all memory allocated to @p c
   *
   *  @param c - pointer to @a csplat_comment to copy
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_comment_free(csplat_comment *c)
{
  int i;

  if (!c) return;
  for (i = 0; i < c->n_lines; i++) free(c->line[i]);
  if (c->line) free(c->line);
  free(c);
}

  /**
   *  @brief appends @p line to @p c
   *
   *  @param c - pointer to @a csplat_comment to copy
   *  @param line - string containing new comment line to add
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_comment_add_line(csplat_comment *c, char *line)
{
  char **tmp;

  if (!c || !line) goto exit;

  tmp = realloc(c->line, sizeof(char *) * (c->n_lines + 1));
  if (!tmp) goto exit;
  c->line = tmp;

  c->line[c->n_lines] = strdup(line);

  ++c->n_lines;

exit:
  return;
}

  /**
   *  @brief formats comment lines contained in @p c
   *
   *  uses @p field_width to control where comment fields are wrapped
   *  considers @p a_type for output, ie. regular vs doxygen style comments
   *  the caller owns the string returned by this function
   *
   *  @param c - pointer to @a csplat_comment to copy
   *  @param field_width - comment wrapping hint
   *  @param a_type - @a csplat_annotation_type
   *
   *  @return  string containing formatted comment
   */

char *format_comment_lines(csplat_comment *c,
                           int field_width,
                           csplat_annotation_type a_type)
{
  int i;
  int j;
  int len;
  int idx;
  int comment_width;
  char *comment = NULL;
  char spaces[81];
  char format[81];

  if (!c) goto exit;
  if (!c->n_lines) goto exit;

  switch (a_type)
  {
    case csplat_annotation_type_doxygen:
      comment = csplat_strapp(comment, "  /**< ");
      break;

    case csplat_annotation_type_none: goto exit;

    case csplat_annotation_type_plain:
    default:
      comment = csplat_strapp(comment, "  /* ");
      break;
  }

  for (i = 0; i < c->n_lines; i++)
  {
    len = strlen(c->line[i]);
    idx = 0;

    while (len > 0)
    {
      memset(spaces, 0, 81);
      memset(format, 0, 81);

      comment_width = 80 - field_width - 2;  /* space for comment */

      if (!i) comment_width -= 5;  /* leading comment operator */
      else comment_width -= 2;  /* leading space-star */

      if (i == (c->n_lines - 1)) comment_width -= 3;  /* trailing operator */

        /* when truncated line just won't fit, then don't truncate at all */
      if ((comment_width < len) && (comment_width < 10))
        comment_width = len;

        /* if entire comment will fit, then comment_width is len */
      if (len < comment_width)
        comment_width = len;
      else
      {
          /* from end of comment segment to first blank */
        for (j = comment_width - 1;
             !isblank(c->line[i][j + idx]) && (j >= idx);
             j--)
          --comment_width;
      }

        /* from end of comment segment to non-blank */
      for (j = comment_width - 1;
           isblank(c->line[i][j + idx]) && (j >= idx);
           j--)
        --comment_width;

        /* grab comment segment */
      for (j = 0; (j < comment_width) && (j < len); j++)
        format[j] = c->line[i][j + idx];

        /* add segment to formatted comment */
      comment = csplat_strapp(comment, format);

      len -= comment_width;
      idx += comment_width;
      if (len > 0)
      {
        for (j = 0; j < field_width + 11; j++) spaces[j] = ' ';
        comment = csplat_strapp(comment, "\n");
        comment = csplat_strapp(comment, spaces);
      }

        /* scan past blanks for next segment */
      if (len > 0)
      {
        for (j = idx; c->line[i][j]; j++)
        {
          if (isblank(c->line[i][j]))
          {
            ++idx;
            --len;
          }
          else break;
        }
      }
    }
  }

  comment = csplat_strapp(comment, " */");

exit:
  return comment;
}

