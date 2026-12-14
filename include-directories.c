#include <stdlib.h>
#include <string.h>

#include "include-directories.h"

csplat_include_directories *csplat_include_directories_new(void)
{
  csplat_include_directories *ids = NULL;

  ids = malloc(sizeof(csplat_include_directories));
  if (ids) memset(ids, 0, sizeof(csplat_include_directories));

  return ids;
}

void csplat_include_directories_free(csplat_include_directories *ids)
{
  int i;

  if (!ids) goto exit;

  for (i = 0; i < ids->n; i++) free(ids->dir[i]);
  if (ids->dir) free(ids->dir);
  free(ids);

exit:
  return;
}

void csplat_include_directories_add(csplat_include_directories *ids, char *d)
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

