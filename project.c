#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "project.h"

csplat_project *csplat_project_new(void)
{
  csplat_project *p = NULL;

  p = malloc(sizeof(csplat_project));
  if (p) memset(p, 0, sizeof(csplat_project));

  return p;
}

void csplat_project_free(csplat_project *p)
{
  if (!p) goto exit;

  if (p->options) csplat_options_free(p->options);
  if (p->files) csplat_files_free(p->files);
  if (p->includes) csplat_includes_free(p->includes);
  if (p->declarations) csplat_declarations_free(p->declarations);
  free(p);

exit:
  return;
}

