#include <stdlib.h>
#include <string.h>

#include "cspl-enum.h"

cspl_enum *cspl_enum_new(void)
{
  cspl_enum *e = NULL;

  e = malloc(sizeof(cspl_enum));
  if (e) memset(e, 0, sizeof(cspl_enum));

  return e;
}

void cspl_enum_free(cspl_enum *e)
{
  if (!e) return;
  if (e->name) free(e->name);
  if (e->comment) cspl_comment_free(e->comment);
  if (e->enumerations) cspl_enumerations_free(e->enumerations);
  free(e);
}

