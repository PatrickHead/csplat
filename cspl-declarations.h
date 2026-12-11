#ifndef CSPL_DECLARATIONS_H
#define CSPL_DECLARATIONS_H

#include "cspl-declaration.h"

typedef struct cspl_declarations cspl_declarations;

struct cspl_declarations
{
  int n;
  cspl_declaration **declaration;
};

cspl_declarations *cspl_declarations_new(void);
void cspl_declarations_free(cspl_declarations *ds);
void cspl_declarations_add(cspl_declarations *ds, cspl_declaration *d);
cspl_declaration *cspl_declarations_find(cspl_declarations *ds,
                                         const char *name);
bool cspl_declaration_exists(cspl_declarations *ds, const char *name);

#endif // CSPL_DECLARATIONS_H
