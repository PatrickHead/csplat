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
 *  @file generate.h
 *
 *  @brief master function that generates all configured code modules
 */

#ifndef GENERATE_H
#define GENERATE_H

#include "project.h"
#include "gen-decl-enum.h"
#include "gen-decl-union.h"
#include "gen-decl-struct.h"
#include "gen-decl.h"
#include "gen-vector.h"
#include "gen-list.h"
#include "gen-avl.h"
#include "gen-xml.h"
#include "gen-json.h"
#include "gen-dump.h"
#include "gen-tests.h"
#include "gen-makefile.h"

bool csplat_generate(csplat_project *proj);
bool csplat_generate_output_directory(csplat_project *proj);

#endif // GENERATE_H
