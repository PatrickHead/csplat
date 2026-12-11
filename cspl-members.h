#ifndef CSPL_MEMBERS_H
#define CSPL_MEMBERS_H

#include "cspl-member.h"

typedef struct cspl_members cspl_members;

struct cspl_members
{
  int n;
  cspl_member **member;
};

cspl_members *cspl_members_new(void);
void cspl_members_free(cspl_members *ms);
void cspl_members_add(cspl_members *es, cspl_member *m);
cspl_member *cspl_members_find_anonymous(cspl_members *ms);

#endif // CSPL_MEMBERS_H
