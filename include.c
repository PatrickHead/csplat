#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "include.h"

csplat_include *csplat_include_new(void)
{
  csplat_include *id = NULL;

  id = malloc(sizeof(csplat_include));
  if (id) memset(id, 0, sizeof(csplat_include));

  return id;
}

void csplat_include_free(csplat_include *id)
{
  if (!id) return;
  if (id->path) free(id->path);
  free(id);
}

