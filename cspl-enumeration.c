#include <stdlib.h>
#include <string.h>

#include "cspl-enumeration.h"

#define ENUM_DEFAULT -1

cspl_enumeration *cspl_enumeration_new(void)
{
  cspl_enumeration *e = NULL;

  e = malloc(sizeof(cspl_enumeration));
  if (e) memset(e, 0, sizeof(cspl_enumeration));

  e->value = ENUM_DEFAULT;

  return e;
}

void cspl_enumeration_free(cspl_enumeration *e)
{
  if (!e) goto exit;

  if (e->name) free(e->name);
  if (e->comment) cspl_comment_free(e->comment);
  free(e);

exit:
  return;
}

