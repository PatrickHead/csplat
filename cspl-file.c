#include <stdlib.h>
#include <string.h>

#include "cspl-file.h"

cspl_file *cspl_file_new(void)
{
  cspl_file *f = NULL;

  f = malloc(sizeof(cspl_file));
  if (f) memset(f, 0, sizeof(cspl_file));

  return f;
}

void cspl_file_free(cspl_file *f)
{
  if (!f) return;
  if (f->path) free(f->path);
  free(f);
}

