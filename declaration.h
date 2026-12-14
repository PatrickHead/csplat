#ifndef CSPL_DECLARATION_H
#define CSPL_DECLARATION_H

#include "declaration-type.h"
#include "enum.h"
#include "union.h"
#include "struct.h"

typedef struct cspl_member cspl_member;

typedef struct cspl_declaration cspl_declaration;

struct cspl_declaration
{
  cspl_declaration_type type;
  union
  {
    cspl_enum *en;
    cspl_union *un;
    cspl_struct *st;
  };
};

cspl_declaration *cspl_declaration_new(void);
cspl_declaration *cspl_declaration_dup(cspl_declaration *d);
void cspl_declaration_free(cspl_declaration *d);
cspl_member *cspl_declaration_find_anonymous(cspl_declaration *d);
char *cspl_declaration_get_name(cspl_declaration *d);

#endif // CSPL_DECLARATION_H
