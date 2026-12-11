#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "cspl-include.h"

cspl_include *cspl_include_new(void)
{
  cspl_include *id = NULL;

  id = malloc(sizeof(cspl_include));
  if (id) memset(id, 0, sizeof(cspl_include));

  return id;
}

void cspl_include_free(cspl_include *id)
{
  if (!id) return;
  if (id->path) free(id->path);
  free(id);
}

