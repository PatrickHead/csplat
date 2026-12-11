#ifndef CSPL_ENUM_H
#define CSPL_ENUM_H

#include "cspl-comment.h"
#include "cspl-enumerations.h"

#define ENUM_DEFAULT -1

typedef struct cspl_enum cspl_enum;

struct cspl_enum
{
  char *name;
  cspl_comment *comment;
  cspl_enumerations *enumerations;
};

cspl_enum *cspl_enum_new(void);
void cspl_enum_free(cspl_enum *e);

#endif // CSPL_ENUM_H
