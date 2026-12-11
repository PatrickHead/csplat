#include <stdlib.h>
#include <string.h>

#include "cspl-struct.h"

cspl_struct *cspl_struct_new(void)
{
  cspl_struct *s = NULL;

  s = malloc(sizeof(cspl_struct));
  if (s) memset(s, 0, sizeof(cspl_struct));

  return s;
}

void cspl_struct_free(cspl_struct *s)
{
  if (!s) return;
  if (s->name) free(s->name);
  if (s->comment) cspl_comment_free(s->comment);
  if (s->members) cspl_members_free(s->members);
  if (s->includes) cspl_includes_free(s->includes);
  free(s);
}

