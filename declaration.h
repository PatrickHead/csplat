#ifndef CSPL_DECLARATION_H
#define CSPL_DECLARATION_H

#include "declaration-type.h"
#include "enum.h"
#include "union.h"
#include "struct.h"

typedef struct csplat_member csplat_member;

typedef struct csplat_declaration csplat_declaration;

struct csplat_declaration
{
  csplat_declaration_type type;
  union
  {
    csplat_enum *en;
    csplat_union *un;
    csplat_struct *st;
  };
};

csplat_declaration *csplat_declaration_new(void);
csplat_declaration *csplat_declaration_dup(csplat_declaration *d);
void csplat_declaration_free(csplat_declaration *d);
csplat_member *csplat_declaration_find_anonymous(csplat_declaration *d);
char *csplat_declaration_get_name(csplat_declaration *d);

#endif // CSPL_DECLARATION_H
