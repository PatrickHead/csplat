#ifndef CSPL_MEMBER_H
#define CSPL_MEMBER_H

#include <stdbool.h>

#include "cspl-source-type.h"
#include "cspl-arrays.h"
#include "cspl-comment.h"

typedef struct cspl_member cspl_member;

struct cspl_member
{
  char *type_name;
  char *name;
  cspl_source_type source;
  int n_pointers;
  cspl_arrays *arrays;
  cspl_comment *comment;
  bool has_stdbool;
  bool has_stdint;
};

cspl_member *cspl_member_new(void);
cspl_member *cspl_member_dup(cspl_member *m);
void cspl_member_free(cspl_member *m);
char *cspl_member_variable_decl(cspl_member *m);
char *cspl_member_parameter_decl(cspl_member *m);
char *cspl_member_anonymous_parameter_decl(cspl_member *m);

#endif // CSPL_MEMBER_H
