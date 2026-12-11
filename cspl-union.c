#include <stdlib.h>
#include <string.h>

#include "cspl-union.h"

cspl_union *cspl_union_new(void)
{
  cspl_union *u = NULL;

  u = malloc(sizeof(cspl_union));
  if (u) memset(u, 0, sizeof(cspl_union));

  return u;
}

void cspl_union_free(cspl_union *u)
{
  if (!u) return;
  if (u->name) free(u->name);
  if (u->comment) cspl_comment_free(u->comment);
  if (u->members) cspl_members_free(u->members);
  if (u->includes) cspl_includes_free(u->includes);
  free(u);
}

