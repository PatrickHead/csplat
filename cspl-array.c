#include <stdlib.h>
#include <string.h>

#include "cspl-array.h"

cspl_array *cspl_array_new(void)
{
  cspl_array *a = NULL;

  a = malloc(sizeof(cspl_array));
  if (a) memset(a, 0, sizeof(cspl_array));

  return a;
}

cspl_array *cspl_array_dup(cspl_array *a)
{
  cspl_array *new_a = NULL;

  if (!a) goto exit;

  new_a = cspl_array_new();
  if (!new_a) goto exit;

  new_a->size = a->size;

exit:
  return new_a;
}

void cspl_array_free(cspl_array *a)
{
  if (!a) goto exit;

  free(a);

exit:
  return;
}

