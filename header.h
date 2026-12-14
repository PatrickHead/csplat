#ifndef CSPL_HEADER_H
#define CSPL_HEADER_H

#include "project.h"

#include <stdio.h>

void csplat_header_emit_guard_start(FILE *f, const char *guard_name);
void csplat_header_emit_guard_end(FILE *f, const char *guard_name);
void csplat_header_emit_cpp_compat_start(FILE *f, csplat_project *p);
void csplat_header_emit_cpp_compat_end(FILE *f, csplat_project *p);

#endif // CSPL_HEADER_H
