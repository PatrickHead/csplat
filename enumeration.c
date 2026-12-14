#include <stdlib.h>
#include <string.h>

#include "enumeration.h"

#define ENUM_DEFAULT -1

csplat_enumeration *csplat_enumeration_new(void)
{
  csplat_enumeration *e = NULL;

  e = malloc(sizeof(csplat_enumeration));
  if (e) memset(e, 0, sizeof(csplat_enumeration));

  e->value = ENUM_DEFAULT;

  return e;
}

void csplat_enumeration_free(csplat_enumeration *e)
{
  if (!e) goto exit;

  if (e->name) free(e->name);
  if (e->comment) csplat_comment_free(e->comment);
  free(e);

exit:
  return;
}

