#include <stdlib.h>
#include <string.h>

#include "cspl-members.h"

cspl_members *cspl_members_new(void)
{
  cspl_members *es = NULL;

  es = malloc(sizeof(cspl_members));
  if (es) memset(es, 0, sizeof(cspl_members));

  return es;
}

void cspl_members_free(cspl_members *ms)
{
  int i;

  if (!ms) goto exit;

  for (i = 0; ms->member && (i < ms->n); i++)
    cspl_member_free(ms->member[i]);
  if (ms->member) free(ms->member);
  free(ms);

exit:
  return;
}

void cspl_members_add(cspl_members *ms, cspl_member *m)
{
  cspl_member **tmp;

  if (!ms || !m) goto exit;

  tmp = realloc(ms->member, sizeof(cspl_member *) * (ms->n + 1));
  if (!tmp) goto exit;
  ms->member = tmp;

  ms->member[ms->n] = m;

  ++ms->n;

exit:
  return;
}

cspl_member *cspl_members_find_anonymous(cspl_members *ms)
{
  cspl_member *m = NULL;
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

