#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "cspl-strapp.h"
#include "cspl-comment.h"

cspl_comment *cspl_comment_new(void)
{
  cspl_comment *c = NULL;

  c = malloc(sizeof(cspl_comment));
  if (c) memset(c, 0, sizeof(cspl_comment));

  return c;
}

cspl_comment *cspl_comment_dup(cspl_comment *c)
{
  cspl_comment *nc = NULL;
  int i;

  if (!c) goto exit;

  nc = cspl_comment_new();
  if (!nc) goto exit;

  for (i = 0; i < c->n_lines; i++) cspl_comment_add_line(nc, c->line[i]);

exit:
  return nc;
}

void cspl_comment_free(cspl_comment *c)
{
  int i;

  if (!c) return;
  for (i = 0; i < c->n_lines; i++) free(c->line[i]);
  if (c->line) free(c->line);
  free(c);
}

void cspl_comment_add_line(cspl_comment *c, char *line)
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

char *format_comment_lines(cspl_comment *c,
                           int field_width,
                           cspl_annotation_type a_type)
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
    case cspl_annotation_type_doxygen:
      comment = cspl_strapp(comment, "  /**< ");
      break;

    case cspl_annotation_type_none: goto exit;

    case cspl_annotation_type_plain:
    default:
      comment = cspl_strapp(comment, "  /* ");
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
      comment = cspl_strapp(comment, format);

      len -= comment_width;
      idx += comment_width;
      if (len > 0)
      {
        for (j = 0; j < field_width + 11; j++) spaces[j] = ' ';
        comment = cspl_strapp(comment, "\n");
        comment = cspl_strapp(comment, spaces);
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

  comment = cspl_strapp(comment, " */");

exit:
  return comment;
}

