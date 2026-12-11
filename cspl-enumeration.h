#ifndef CSPL_ENUMERATION_H
#define CSPL_ENUMERATION_H

#include "cspl-comment.h"

typedef struct cspl_enumeration cspl_enumeration;

struct cspl_enumeration
{
  char *name;
  int value;
  cspl_comment *comment;
};

cspl_enumeration *cspl_enumeration_new(void);
void cspl_enumeration_free(cspl_enumeration *e);

#endif // CSPL_ENUMERATION_H
