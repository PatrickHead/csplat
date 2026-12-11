#ifndef CSPL_HEADER_H
#define CSPL_HEADER_H

#include "cspl-project.h"

#include <stdio.h>

void cspl_header_emit_guard_start(FILE *f, const char *guard_name);
void cspl_header_emit_guard_end(FILE *f, const char *guard_name);
void cspl_header_emit_cpp_compat_start(FILE *f, cspl_project *p);
void cspl_header_emit_cpp_compat_end(FILE *f, cspl_project *p);

#endif // CSPL_HEADER_H
