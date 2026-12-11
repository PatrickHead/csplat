#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "cspl-project.h"

cspl_project *cspl_project_new(void)
{
  cspl_project *p = NULL;

  p = malloc(sizeof(cspl_project));
  if (p) memset(p, 0, sizeof(cspl_project));

  return p;
}

void cspl_project_free(cspl_project *p)
{
  if (!p) goto exit;

  if (p->options) cspl_options_free(p->options);
  if (p->files) cspl_files_free(p->files);
  if (p->includes) cspl_includes_free(p->includes);
  if (p->declarations) cspl_declarations_free(p->declarations);
  free(p);

exit:
  return;
}

