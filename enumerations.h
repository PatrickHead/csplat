#ifndef CSPL_ENUMERATIONS_H
#define CSPL_ENUMERATIONS_H

#include "enumeration.h"

typedef struct csplat_enumerations csplat_enumerations;

struct csplat_enumerations
{
  int n;
  csplat_enumeration **enumeration;
};
  
csplat_enumerations *csplat_enumerations_new(void);
void csplat_enumerations_free(csplat_enumerations *es);
void csplat_enumerations_add(csplat_enumerations *es, csplat_enumeration *e);

#endif // CSPL_ENUMERATIONS_H
