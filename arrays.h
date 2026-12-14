#ifndef CSPL_ARRAYS_H
#define CSPL_ARRAYS_H

#include "array.h"

typedef struct csplat_arrays csplat_arrays;

struct csplat_arrays
{
  int n;
  csplat_array **array;
};

csplat_arrays *csplat_arrays_new(void);
csplat_arrays *csplat_arrays_dup(csplat_arrays *as);
void csplat_arrays_free(csplat_arrays *as);
void csplat_arrays_add(csplat_arrays *as, csplat_array *a);

#endif // CSPL_ARRAYS_H
