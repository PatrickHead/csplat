#include <stdlib.h>
#include <string.h>

#include "enumerations.h"

csplat_enumerations *csplat_enumerations_new(void)
{
  csplat_enumerations *es = NULL;

  es = malloc(sizeof(csplat_enumerations));
  if (es) memset(es, 0, sizeof(csplat_enumerations));

  return es;
}

void csplat_enumerations_free(csplat_enumerations *es)
{
  int i;

  if (!es) goto exit;

  for (i = 0; i < es->n; i++)
    csplat_enumeration_free(es->enumeration[i]);
  if (es->enumeration) free(es->enumeration);
  free(es);

exit:
  return;
}

void csplat_enumerations_add(csplat_enumerations *es, csplat_enumeration *e)
{
  csplat_enumeration **tmp;

  if (!es || !e) goto exit;

  tmp = realloc(es->enumeration, sizeof(csplat_enumeration *) * (es->n + 1));
  if (!tmp) goto exit;
  es->enumeration = tmp;

  es->enumeration[es->n] = e;

  ++es->n;

exit:
  return;
}

