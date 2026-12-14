#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "includes.h"

csplat_includes *csplat_includes_new(void)
{
  csplat_includes *is = NULL;

  is = malloc(sizeof(csplat_includes));
  if (is) memset(is, 0, sizeof(csplat_includes));

  return is;
}

void csplat_includes_free(csplat_includes *is)
{
  int i;

  if (!is) goto exit;

  for (i = 0; i < is->n; i++)
    csplat_include_free(is->include[i]);
  if (is->include) free(is->include);
  free(is);

exit:
  return;
}

void csplat_includes_add(csplat_includes *is, csplat_include *id)
{
  csplat_include **tmp;

  if (!is || !id) goto exit;

  tmp = realloc(is->include, sizeof(csplat_include *) * (is->n + 1));
  if (!tmp) goto exit;
  is->include = tmp;

  is->include[is->n] = id;

  ++is->n;

exit:
  return;
}

bool csplat_include_exists(csplat_includes *is, const char *path)
{
  int i;

  if (!is || !path) goto exit;

  for (i = 0; i < is->n; i++)
    if (!strcmp(path, is->include[i]->path))
      return true;

exit:
  return false;
}

