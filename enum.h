#ifndef CSPL_ENUM_H
#define CSPL_ENUM_H

#include "comment.h"
#include "enumerations.h"

#define ENUM_DEFAULT -1

typedef struct csplat_enum csplat_enum;

struct csplat_enum
{
  char *name;
  csplat_comment *comment;
  csplat_enumerations *enumerations;
};

csplat_enum *csplat_enum_new(void);
void csplat_enum_free(csplat_enum *e);

#endif // CSPL_ENUM_H
