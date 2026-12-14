#ifndef CSPL_COMMENT_H
#define CSPL_COMMENT_H

#include "annotation-type.h"

typedef struct csplat_comment csplat_comment;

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

#endif // CSPL_COMMENT_H
