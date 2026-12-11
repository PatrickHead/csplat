#include <stdlib.h>
#include <string.h>

#include "cspl-arrays.h"

cspl_arrays *cspl_arrays_new(void)
{
  cspl_arrays *as = NULL;

  as = malloc(sizeof(cspl_arrays));
  if (as) memset(as, 0, sizeof(cspl_arrays));

  return as;
}

cspl_arrays *cspl_arrays_dup(cspl_arrays *as)
{
  cspl_arrays *new_as = NULL;
  cspl_array *new_a = NULL;
  int i;

  if (!as) goto exit;

  new_as = cspl_arrays_new();
  if (!new_as) goto exit;

  for (i = 0; i < as->n; i++)
  {
    new_a = cspl_array_dup(as->array[i]);
    if (!new_a) continue;
    cspl_arrays_add(new_as, new_a);
  }

exit:
  return new_as;
}

void cspl_arrays_free(cspl_arrays *as)
{
  int i;

  if (!as) goto exit;

  for (i = 0; i < as->n; i++)
    cspl_array_free(as->array[i]);
  if (as->array) free(as->array);
  free(as);

exit:
  return;
}

void cspl_arrays_add(cspl_arrays *as, cspl_array *a)
{
  cspl_array **tmp;

  if (!as || !a) goto exit;

  tmp = realloc(as->array, sizeof(cspl_array *) * (as->n + 1));
  if (!tmp) goto exit;
  as->array = tmp;

  as->array[as->n] = a;

  ++as->n;

exit:
  return;
}

