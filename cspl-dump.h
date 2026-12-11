#ifndef CSPL_DUMP_H
#define CSPL_DUMP_H

#include "cspl-parse.h"

void cspl_project_dump(cspl_project *p, unsigned int ind);
void cspl_includes_dump(cspl_includes *is, unsigned int ind);
void cspl_include_dump(cspl_include *id, unsigned int ind);
void cspl_declarations_dump(cspl_declarations *ds, unsigned int ind);
void cspl_declaration_dump(cspl_declaration *d, unsigned int ind);
void cspl_enum_dump(cspl_enum *ed, unsigned int ind);
void cspl_enumerations_dump(cspl_enumerations *es, unsigned int ind);
void cspl_enumeration_dump(cspl_enumeration *e, unsigned int ind);
void cspl_union_dump(cspl_union *ud, unsigned int ind);
void cspl_struct_dump(cspl_struct *sd, unsigned int ind);
void cspl_members_dump(cspl_members *ms, unsigned int ind);
void cspl_member_dump(cspl_member *m, unsigned int ind);
void cspl_comment_dump(cspl_comment *c, unsigned int ind);

#endif // CSPL_DUMP_H
