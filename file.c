#include <stdlib.h>
#include <string.h>

#include "file.h"

csplat_file *csplat_file_new(void)
{
  csplat_file *f = NULL;

  f = malloc(sizeof(csplat_file));
  if (f) memset(f, 0, sizeof(csplat_file));

  return f;
}

void csplat_file_free(csplat_file *f)
{
  if (!f) return;
  if (f->path) free(f->path);
  free(f);
}

