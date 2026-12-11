#include <stdlib.h>
#include <string.h>

#include "cspl-include-directories.h"

cspl_include_directories *cspl_include_directories_new(void)
{
  cspl_include_directories *ids = NULL;

  ids = malloc(sizeof(cspl_include_directories));
  if (ids) memset(ids, 0, sizeof(cspl_include_directories));

  return ids;
}

void cspl_include_directories_free(cspl_include_directories *ids)
{
  int i;

  if (!ids) goto exit;

  for (i = 0; i < ids->n; i++) free(ids->dir[i]);
  if (ids->dir) free(ids->dir);
  free(ids);

exit:
  return;
}

void cspl_include_directories_add(cspl_include_directories *ids, char *d)
{
  char **tmp;

  if (!ids || !d) goto exit;

  tmp = realloc(ids->dir, sizeof(char *) * (ids->n + 1));
  if (!tmp) goto exit;
  ids->dir = tmp;

  ids->dir[ids->n] = d;

  ++ids->n;

exit:
  return;
}

