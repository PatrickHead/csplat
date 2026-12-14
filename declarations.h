#ifndef CSPL_DECLARATIONS_H
#define CSPL_DECLARATIONS_H

#include "declaration.h"

typedef struct csplat_declarations csplat_declarations;

struct csplat_declarations
{
  int n;
  csplat_declaration **declaration;
};

csplat_declarations *csplat_declarations_new(void);
void csplat_declarations_free(csplat_declarations *ds);
void csplat_declarations_add(csplat_declarations *ds, csplat_declaration *d);
csplat_declaration *csplat_declarations_find(csplat_declarations *ds,
                                         const char *name);
bool csplat_declaration_exists(csplat_declarations *ds, const char *name);

#endif // CSPL_DECLARATIONS_H
