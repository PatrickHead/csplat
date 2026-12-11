#ifndef CSPL_UNION_H
#define CSPL_UNION_H

#include "cspl-comment.h"
#include "cspl-members.h"
#include "cspl-includes.h"

typedef struct cspl_union cspl_union;

struct cspl_union
{
  char *name;
  cspl_comment *comment;
  cspl_members *members;
  cspl_includes *includes;
};

cspl_union *cspl_union_new(void);
void cspl_union_free(cspl_union *u);

#endif // CSPL_UNION_H
