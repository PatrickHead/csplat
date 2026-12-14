#include <stdlib.h>
#include <string.h>

#include "struct.h"

csplat_struct *csplat_struct_new(void)
{
  csplat_struct *s = NULL;

  s = malloc(sizeof(csplat_struct));
  if (s) memset(s, 0, sizeof(csplat_struct));

  return s;
}

void csplat_struct_free(csplat_struct *s)
{
  if (!s) return;
  if (s->name) free(s->name);
  if (s->comment) csplat_comment_free(s->comment);
  if (s->members) csplat_members_free(s->members);
  if (s->includes) csplat_includes_free(s->includes);
  free(s);
}

