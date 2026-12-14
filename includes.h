#ifndef CSPL_INCLUDES_H
#define CSPL_INCLUDES_H

#include <stdbool.h>

#include "include.h"

typedef struct csplat_includes csplat_includes;

struct csplat_includes
{
  int n;
  csplat_include **include;
};

csplat_includes *csplat_includes_new(void);
void csplat_includes_free(csplat_includes *is);
void csplat_includes_add(csplat_includes *is, csplat_include *id);
bool csplat_include_exists(csplat_includes *is, const char *path);

#endif // CSPL_INCLUDES_H
