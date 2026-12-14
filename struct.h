#ifndef CSPL_STRUCT_H
#define CSPL_STRUCT_H

#include "comment.h"
#include "members.h"
#include "includes.h"

typedef struct csplat_struct csplat_struct;

struct csplat_struct
{
  char *name;
  csplat_comment *comment;
  csplat_members *members;
  csplat_includes *includes;
};

csplat_struct *csplat_struct_new(void);
void csplat_struct_free(csplat_struct *s);

#endif // CSPL_STRUCT_H
