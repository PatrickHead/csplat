#ifndef CSPL_INCLUDE_H
#define CSPL_INCLUDE_H

#include "include-type.h"

typedef struct csplat_include csplat_include;

struct csplat_include
{
  csplat_include_type type;
  char *path;
  bool parsed;
};

csplat_include *csplat_include_new(void);
void csplat_include_free(csplat_include *id);

#endif // CSPL_INCLUDE_H
