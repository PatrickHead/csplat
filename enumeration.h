#ifndef CSPL_ENUMERATION_H
#define CSPL_ENUMERATION_H

#include "comment.h"

typedef struct csplat_enumeration csplat_enumeration;

struct csplat_enumeration
{
  char *name;
  int value;
  csplat_comment *comment;
};

csplat_enumeration *csplat_enumeration_new(void);
void csplat_enumeration_free(csplat_enumeration *e);

#endif // CSPL_ENUMERATION_H
