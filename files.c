#include <stdlib.h>
#include <string.h>

#include "files.h"

csplat_files *csplat_files_new(void)
{
  csplat_files *fs = NULL;

  fs = malloc(sizeof(csplat_files));
  if (fs) memset(fs, 0, sizeof(csplat_files));

  return fs;
}

void csplat_files_free(csplat_files *fs)
{
  int i;

  if (!fs) goto exit;

  for (i = 0; i < fs->n; i++)
    csplat_file_free(fs->file[i]);
  free(fs);

exit:
  return;
}

void csplat_files_add(csplat_files *fs, csplat_file *f)
{
  csplat_file **tmp;

  if (!fs || !f) goto exit;

  tmp = realloc(fs->file, sizeof(csplat_file *) * (fs->n + 1));
  if (!tmp) goto exit;
  fs->file = tmp;

  fs->file[fs->n] = f;

  ++fs->n;

exit:
  return;
}

