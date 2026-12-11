#include <stdlib.h>
#include <string.h>

#include "cspl-enumerations.h"

cspl_enumerations *cspl_enumerations_new(void)
{
  cspl_enumerations *es = NULL;

  es = malloc(sizeof(cspl_enumerations));
  if (es) memset(es, 0, sizeof(cspl_enumerations));

  return es;
}

void cspl_enumerations_free(cspl_enumerations *es)
{
  int i;

  if (!es) goto exit;

  for (i = 0; i < es->n; i++)
    cspl_enumeration_free(es->enumeration[i]);
  if (es->enumeration) free(es->enumeration);
  free(es);

exit:
  return;
}

void cspl_enumerations_add(cspl_enumerations *es, cspl_enumeration *e)
{
  cspl_enumeration **tmp;

  if (!es || !e) goto exit;

  tmp = realloc(es->enumeration, sizeof(cspl_enumeration *) * (es->n + 1));
  if (!tmp) goto exit;
  es->enumeration = tmp;

  es->enumeration[es->n] = e;

  ++es->n;

exit:
  return;
}

