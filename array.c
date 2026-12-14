#include <stdlib.h>
#include <string.h>

#include "array.h"

csplat_array *csplat_array_new(void)
{
  csplat_array *a = NULL;

  a = malloc(sizeof(csplat_array));
  if (a) memset(a, 0, sizeof(csplat_array));

  return a;
}

csplat_array *csplat_array_dup(csplat_array *a)
{
  csplat_array *new_a = NULL;

  if (!a) goto exit;

  new_a = csplat_array_new();
  if (!new_a) goto exit;

  new_a->size = a->size;

exit:
  return new_a;
}

void csplat_array_free(csplat_array *a)
{
  if (!a) goto exit;

  free(a);

exit:
  return;
}

