#ifndef CSPL_PROJECT_H
#define CSPL_PROJECT_H

#include "options.h"
#include "files.h"
#include "includes.h"
#include "declarations.h"

typedef struct csplat_project csplat_project;

struct csplat_project
{
  csplat_options *options;
  csplat_files *files;
  csplat_includes *includes;
  csplat_declarations *declarations;
};

csplat_project *csplat_project_new(void);
void csplat_project_free(csplat_project *p);

#endif // CSPL_PROJECT_H
