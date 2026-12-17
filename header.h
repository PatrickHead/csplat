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
 *  @file header.h
 *
 *  @brief functions to assist in generating header files
 */

#ifndef HEADER_H
#define HEADER_H

#include "project.h"

#include <stdio.h>

void csplat_header_emit_guard_start(FILE *f, const char *guard_name);
void csplat_header_emit_guard_end(FILE *f, const char *guard_name);
void csplat_header_emit_cpp_compat_start(FILE *f, csplat_project *p);
void csplat_header_emit_cpp_compat_end(FILE *f, csplat_project *p);

#endif // HEADER_H
