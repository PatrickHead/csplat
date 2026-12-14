#ifndef CSPL_ARRAY_H
#define CSPL_ARRAY_H

typedef struct cspl_array cspl_array;

struct cspl_array
{
  unsigned int size;
};

cspl_array *cspl_array_new(void);
cspl_array *cspl_array_dup(cspl_array *a);
void cspl_array_free(cspl_array *a);

#endif // CSPL_ARRAY_H
