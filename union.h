#ifndef CSPL_UNION_H
#define CSPL_UNION_H

#include "comment.h"
#include "members.h"
#include "includes.h"

typedef struct csplat_union csplat_union;

struct csplat_union
{
  char *name;
  csplat_comment *comment;
  csplat_members *members;
  csplat_includes *includes;
};

csplat_union *csplat_union_new(void);
void csplat_union_free(csplat_union *u);

#endif // CSPL_UNION_H
