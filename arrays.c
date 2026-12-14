#include <stdlib.h>
#include <string.h>

#include "arrays.h"

csplat_arrays *csplat_arrays_new(void)
{
  csplat_arrays *as = NULL;

  as = malloc(sizeof(csplat_arrays));
  if (as) memset(as, 0, sizeof(csplat_arrays));

  return as;
}

csplat_arrays *csplat_arrays_dup(csplat_arrays *as)
{
  csplat_arrays *new_as = NULL;
  csplat_array *new_a = NULL;
  int i;

  if (!as) goto exit;

  new_as = csplat_arrays_new();
  if (!new_as) goto exit;

  for (i = 0; i < as->n; i++)
  {
    new_a = csplat_array_dup(as->array[i]);
    if (!new_a) continue;
    csplat_arrays_add(new_as, new_a);
  }

exit:
  return new_as;
}

void csplat_arrays_free(csplat_arrays *as)
{
  int i;

  if (!as) goto exit;

  for (i = 0; i < as->n; i++)
    csplat_array_free(as->array[i]);
  if (as->array) free(as->array);
  free(as);

exit:
  return;
}

void csplat_arrays_add(csplat_arrays *as, csplat_array *a)
{
  csplat_array **tmp;

  if (!as || !a) goto exit;

  tmp = realloc(as->array, sizeof(csplat_array *) * (as->n + 1));
  if (!tmp) goto exit;
  as->array = tmp;

  as->array[as->n] = a;

  ++as->n;

exit:
  return;
}

