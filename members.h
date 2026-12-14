#ifndef CSPL_MEMBERS_H
#define CSPL_MEMBERS_H

#include "member.h"

typedef struct csplat_members csplat_members;

struct csplat_members
{
  int n;
  csplat_member **member;
};

csplat_members *csplat_members_new(void);
void csplat_members_free(csplat_members *ms);
void csplat_members_add(csplat_members *es, csplat_member *m);
csplat_member *csplat_members_find_anonymous(csplat_members *ms);

#endif // CSPL_MEMBERS_H
