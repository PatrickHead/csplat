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
 *  @file gen-decl-union.h
 *
 *  @brief generate API functions for a union declaration
 */

#ifndef GEN_DECL_UNION_H
#define GEN_DECL_UNION_H

#include <stdbool.h>

#include "project.h"
#include "union.h"

bool csplat_generate_declaration_union(csplat_project *proj, csplat_union *un);

#endif // GEN_DECL_UNION_H
