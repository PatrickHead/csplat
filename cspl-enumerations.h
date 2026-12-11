#ifndef CSPL_ENUMERATIONS_H
#define CSPL_ENUMERATIONS_H

#include "cspl-enumeration.h"

typedef struct cspl_enumerations cspl_enumerations;

struct cspl_enumerations
{
  int n;
  cspl_enumeration **enumeration;
};
  
cspl_enumerations *cspl_enumerations_new(void);
void cspl_enumerations_free(cspl_enumerations *es);
void cspl_enumerations_add(cspl_enumerations *es, cspl_enumeration *e);

#endif // CSPL_ENUMERATIONS_H
