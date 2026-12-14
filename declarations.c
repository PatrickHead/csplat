#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "declarations.h"

csplat_declarations *csplat_declarations_new(void)
{
  csplat_declarations *ds = NULL;

  ds = malloc(sizeof(csplat_declarations));
  if (ds) memset(ds, 0, sizeof(csplat_declarations));

  return ds;
}

void csplat_declarations_free(csplat_declarations *ds)
{
  int i;

  if (!ds) goto exit;

  for (i = 0; i < ds->n; i++)
    csplat_declaration_free(ds->declaration[i]);
  if (ds->declaration) free(ds->declaration);
  free(ds);

exit:
  return;
}

void csplat_declarations_add(csplat_declarations *ds, csplat_declaration *d)
{
  csplat_declaration **tmp;

  if (!ds || !d) goto exit;

  tmp = realloc(ds->declaration, sizeof(csplat_declaration *) * (ds->n + 1));
  if (!tmp) goto exit;
  ds->declaration = tmp;

  ds->declaration[ds->n] = d;

  ++ds->n;

exit:
  return;
}

bool csplat_declaration_exists(csplat_declarations *ds, const char *name)
{
  int i;

  if (!ds || !name) goto exit;

  for (i = 0; i < ds->n; i++)
    if (!strcmp(name, ds->declaration[i]->un->name))
      return true;

exit:
  return false;
}

csplat_declaration *csplat_declarations_find(csplat_declarations *ds, const char *name)
{
  int i;

  if (!ds || !name) goto exit;

  for (i = 0; i < ds->n; i++)
    if (!strcmp(name, ds->declaration[i]->un->name))
      return ds->declaration[i];

exit:
  return false;
}

