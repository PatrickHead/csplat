#ifndef CSPL_PROJECT_H
#define CSPL_PROJECT_H

#include "cspl-options.h"
#include "cspl-files.h"
#include "cspl-includes.h"
#include "cspl-declarations.h"

typedef struct cspl_project cspl_project;

struct cspl_project
{
  cspl_options *options;
  cspl_files *files;
  cspl_includes *includes;
  cspl_declarations *declarations;
};

cspl_project *cspl_project_new(void);
void cspl_project_free(cspl_project *p);

#endif // CSPL_PROJECT_H
