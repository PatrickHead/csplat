#ifndef CSPL_INCLUDES_H
#define CSPL_INCLUDES_H

#include <stdbool.h>

#include "cspl-include.h"

typedef struct cspl_includes cspl_includes;

struct cspl_includes
{
  int n;
  cspl_include **include;
};

cspl_includes *cspl_includes_new(void);
void cspl_includes_free(cspl_includes *is);
void cspl_includes_add(cspl_includes *is, cspl_include *id);
bool cspl_include_exists(cspl_includes *is, const char *path);

#endif // CSPL_INCLUDES_H
