#include <stdlib.h>
#include <string.h>

#include "union.h"

csplat_union *csplat_union_new(void)
{
  csplat_union *u = NULL;

  u = malloc(sizeof(csplat_union));
  if (u) memset(u, 0, sizeof(csplat_union));

  return u;
}

void csplat_union_free(csplat_union *u)
{
  if (!u) return;
  if (u->name) free(u->name);
  if (u->comment) csplat_comment_free(u->comment);
  if (u->members) csplat_members_free(u->members);
  if (u->includes) csplat_includes_free(u->includes);
  free(u);
}

