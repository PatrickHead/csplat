#ifndef CSPL_ARRAYS_H
#define CSPL_ARRAYS_H

#include "cspl-array.h"

typedef struct cspl_arrays cspl_arrays;

struct cspl_arrays
{
  int n;
  cspl_array **array;
};

cspl_arrays *cspl_arrays_new(void);
cspl_arrays *cspl_arrays_dup(cspl_arrays *as);
void cspl_arrays_free(cspl_arrays *as);
void cspl_arrays_add(cspl_arrays *as, cspl_array *a);

#endif // CSPL_ARRAYS_H
