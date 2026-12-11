#include <stdlib.h>
#include <string.h>

#include "cspl-files.h"

cspl_files *cspl_files_new(void)
{
  cspl_files *fs = NULL;

  fs = malloc(sizeof(cspl_files));
  if (fs) memset(fs, 0, sizeof(cspl_files));

  return fs;
}

void cspl_files_free(cspl_files *fs)
{
  int i;

  if (!fs) goto exit;

  for (i = 0; i < fs->n; i++)
    cspl_file_free(fs->file[i]);
  free(fs);

exit:
  return;
}

void cspl_files_add(cspl_files *fs, cspl_file *f)
{
  cspl_file **tmp;

  if (!fs || !f) goto exit;

  tmp = realloc(fs->file, sizeof(cspl_file *) * (fs->n + 1));
  if (!tmp) goto exit;
  fs->file = tmp;

  fs->file[fs->n] = f;

  ++fs->n;

exit:
  return;
}

