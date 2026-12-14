#ifndef CSPL_ARRAY_H
#define CSPL_ARRAY_H

typedef struct csplat_array csplat_array;

struct csplat_array
{
  unsigned int size;
};

csplat_array *csplat_array_new(void);
csplat_array *csplat_array_dup(csplat_array *a);
void csplat_array_free(csplat_array *a);

#endif // CSPL_ARRAY_H
