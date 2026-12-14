#ifndef CSPL_MEMBER_H
#define CSPL_MEMBER_H

#include <stdbool.h>

#include "source-type.h"
#include "arrays.h"
#include "comment.h"

typedef struct csplat_member csplat_member;

struct csplat_member
{
  char *type_name;
  char *name;
  csplat_source_type source;
  int n_pointers;
  csplat_arrays *arrays;
  csplat_comment *comment;
  bool has_stdbool;
  bool has_stdint;
};

csplat_member *csplat_member_new(void);
csplat_member *csplat_member_dup(csplat_member *m);
void csplat_member_free(csplat_member *m);
char *csplat_member_variable_decl(csplat_member *m);
char *csplat_member_parameter_decl(csplat_member *m);
char *csplat_member_anonymous_parameter_decl(csplat_member *m);

#endif // CSPL_MEMBER_H
