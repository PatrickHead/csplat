#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "cspl-includes.h"

cspl_includes *cspl_includes_new(void)
{
  cspl_includes *is = NULL;

  is = malloc(sizeof(cspl_includes));
  if (is) memset(is, 0, sizeof(cspl_includes));

  return is;
}

void cspl_includes_free(cspl_includes *is)
{
  int i;

  if (!is) goto exit;

  for (i = 0; i < is->n; i++)
    cspl_include_free(is->include[i]);
  if (is->include) free(is->include);
  free(is);

exit:
  return;
}

void cspl_includes_add(cspl_includes *is, cspl_include *id)
{
  cspl_include **tmp;

  if (!is || !id) goto exit;

  tmp = realloc(is->include, sizeof(cspl_include *) * (is->n + 1));
  if (!tmp) goto exit;
  is->include = tmp;

  is->include[is->n] = id;

  ++is->n;

exit:
  return;
}

bool cspl_include_exists(cspl_includes *is, const char *path)
{
  int i;

  if (!is || !path) goto exit;

  for (i = 0; i < is->n; i++)
    if (!strcmp(path, is->include[i]->path))
      return true;

exit:
  return false;
}

