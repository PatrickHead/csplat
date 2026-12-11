#ifndef CSPL_COMMENT_H
#define CSPL_COMMENT_H

#include "cspl-annotation-type.h"

typedef struct cspl_comment cspl_comment;

struct cspl_comment
{
  int n_lines;
  char **line;
};

cspl_comment *cspl_comment_new(void);
cspl_comment *cspl_comment_dup(cspl_comment *c);
void cspl_comment_free(cspl_comment *c);
void cspl_comment_add_line(cspl_comment *c, char *line);
char *format_comment_lines(cspl_comment *c,
                           int field_width,
                           cspl_annotation_type a_type);

#endif // CSPL_COMMENT_H
