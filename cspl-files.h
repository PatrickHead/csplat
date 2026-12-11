#ifndef CSPL_FILES_H
#define CSPL_FILES_H

#include "cspl-file.h"

typedef struct cspl_files cspl_files;

struct cspl_files
{
  int n;
  cspl_file **file;
};

cspl_files *cspl_files_new(void);

void cspl_files_free(cspl_files *fs);
void cspl_files_add(cspl_files *fs, cspl_file *f);

#endif // CSPL_FILES_H
