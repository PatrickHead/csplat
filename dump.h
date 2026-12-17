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
 *  @file dump.h
 *
 *  @brief functions to display contents of all components of a parsed project
 */

#ifndef DUMP_H
#define DUMP_H

#include "parse.h"

void csplat_project_dump(csplat_project *p, unsigned int ind);
void csplat_includes_dump(csplat_includes *is, unsigned int ind);
void csplat_include_dump(csplat_include *id, unsigned int ind);
void csplat_declarations_dump(csplat_declarations *ds, unsigned int ind);
void csplat_declaration_dump(csplat_declaration *d, unsigned int ind);
void csplat_enum_dump(csplat_enum *ed, unsigned int ind);
void csplat_enumerations_dump(csplat_enumerations *es, unsigned int ind);
void csplat_enumeration_dump(csplat_enumeration *e, unsigned int ind);
void csplat_union_dump(csplat_union *ud, unsigned int ind);
void csplat_struct_dump(csplat_struct *sd, unsigned int ind);
void csplat_members_dump(csplat_members *ms, unsigned int ind);
void csplat_member_dump(csplat_member *m, unsigned int ind);
void csplat_comment_dump(csplat_comment *c, unsigned int ind);

#endif // DUMP_H
