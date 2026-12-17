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
 *  @file gen-vector.h
 *
 *  @brief generate API functions providing C++-like vector code
 */

#ifndef GEN_VECTOR_H
#define GEN_VECTOR_H

#include <stdbool.h>

#include "project.h"

bool csplat_generate_vector(csplat_project *proj, csplat_declaration *decl);

#endif // GEN_VECTOR_H
