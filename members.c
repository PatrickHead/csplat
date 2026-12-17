/*
 *  Copyright 2026 Patrick Head
 *
 *  This program is free software: you can redistribute it and/or modify it
 *  under the terms of the GNU General Public License as published by the
 *  Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful, but WITHOUT
 *  ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 *  FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License
 *  for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program. If not, see <https://www.gnu.org/licenses/>.
 */

/**
 *  @file members.c
 *
 *  @brief struct and functions to manage a list of @a member structs
 */

#warning add internal annotation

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

