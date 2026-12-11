#ifndef CSPL_INCLUDE_H
#define CSPL_INCLUDE_H

#include "cspl-include-type.h"

typedef struct cspl_include cspl_include;

struct cspl_include
{
  cspl_include_type type;
  char *path;
  bool parsed;
};

cspl_include *cspl_include_new(void);
void cspl_include_free(cspl_include *id);

#endif // CSPL_INCLUDE_H
