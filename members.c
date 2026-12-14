#include <stdlib.h>
#include <string.h>

#include "members.h"

csplat_members *csplat_members_new(void)
{
  csplat_members *es = NULL;

  es = malloc(sizeof(csplat_members));
  if (es) memset(es, 0, sizeof(csplat_members));

  return es;
}

void csplat_members_free(csplat_members *ms)
{
  int i;

  if (!ms) goto exit;

  for (i = 0; ms->member && (i < ms->n); i++)
    csplat_member_free(ms->member[i]);
  if (ms->member) free(ms->member);
  free(ms);

exit:
  return;
}

void csplat_members_add(csplat_members *ms, csplat_member *m)
{
  csplat_member **tmp;

  if (!ms || !m) goto exit;

  tmp = realloc(ms->member, sizeof(csplat_member *) * (ms->n + 1));
  if (!tmp) goto exit;
  ms->member = tmp;

  ms->member[ms->n] = m;

  ++ms->n;

exit:
  return;
}

csplat_member *csplat_members_find_anonymous(csplat_members *ms)
{
  csplat_member *m = NULL;
  int i;

  if (!ms) goto exit;

  for (i = 0; i < ms->n; i++)
  {
    m = ms->member[i];
    if (m && !m->name)
      break;
  }

exit:
  return m;
}

