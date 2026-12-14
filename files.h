#ifndef CSPL_FILES_H
#define CSPL_FILES_H

#include "file.h"

typedef struct csplat_files csplat_files;

struct csplat_files
{
  int n;
  csplat_file **file;
};

csplat_files *csplat_files_new(void);

void csplat_files_free(csplat_files *fs);
void csplat_files_add(csplat_files *fs, csplat_file *f);

#endif // CSPL_FILES_H
