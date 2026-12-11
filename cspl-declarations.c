#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "cspl-declarations.h"

cspl_declarations *cspl_declarations_new(void)
{
  cspl_declarations *ds = NULL;

  ds = malloc(sizeof(cspl_declarations));
  if (ds) memset(ds, 0, sizeof(cspl_declarations));

  return ds;
}

void cspl_declarations_free(cspl_declarations *ds)
{
  int i;

  if (!ds) goto exit;

  for (i = 0; i < ds->n; i++)
    cspl_declaration_free(ds->declaration[i]);
  if (ds->declaration) free(ds->declaration);
  free(ds);

exit:
  return;
}

void cspl_declarations_add(cspl_declarations *ds, cspl_declaration *d)
{
  cspl_declaration **tmp;

  if (!ds || !d) goto exit;

  tmp = realloc(ds->declaration, sizeof(cspl_declaration *) * (ds->n + 1));
  if (!tmp) goto exit;
  ds->declaration = tmp;

  ds->declaration[ds->n] = d;

  ++ds->n;

exit:
  return;
}

bool cspl_declaration_exists(cspl_declarations *ds, const char *name)
{
  int i;

  if (!ds || !name) goto exit;

  for (i = 0; i < ds->n; i++)
    if (!strcmp(name, ds->declaration[i]->un->name))
      return true;

exit:
  return false;
}

cspl_declaration *cspl_declarations_find(cspl_declarations *ds, const char *name)
{
  int i;

  if (!ds || !name) goto exit;

  for (i = 0; i < ds->n; i++)
    if (!strcmp(name, ds->declaration[i]->un->name))
      return ds->declaration[i];

exit:
  return false;
}

