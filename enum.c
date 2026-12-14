#include <stdlib.h>
#include <string.h>

#include "enum.h"

csplat_enum *csplat_enum_new(void)
{
  csplat_enum *e = NULL;

  e = malloc(sizeof(csplat_enum));
  if (e) memset(e, 0, sizeof(csplat_enum));

  return e;
}

void csplat_enum_free(csplat_enum *e)
{
  if (!e) return;
  if (e->name) free(e->name);
  if (e->comment) csplat_comment_free(e->comment);
  if (e->enumerations) csplat_enumerations_free(e->enumerations);
  free(e);
}

