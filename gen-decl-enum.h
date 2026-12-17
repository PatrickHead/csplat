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
 *  @file gen-decl-enum.h
 *
 *  @brief generate API functions for an enum declaration
 */

#ifndef GEN_DECL_ENUM_H
#define GEN_DECL_ENUM_H

#include <stdbool.h>

#include "project.h"
#include "enum.h"

bool csplat_generate_declaration_enum(csplat_project *proj, csplat_enum *en);

#endif // GEN_DECL_ENUM_H
