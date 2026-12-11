#ifndef CSPL_STRUCT_H
#define CSPL_STRUCT_H

#include "cspl-comment.h"
#include "cspl-members.h"
#include "cspl-includes.h"

typedef struct cspl_struct cspl_struct;

struct cspl_struct
{
  char *name;
  cspl_comment *comment;
  cspl_members *members;
  cspl_includes *includes;
};

cspl_struct *cspl_struct_new(void);
void cspl_struct_free(cspl_struct *s);

#endif // CSPL_STRUCT_H
