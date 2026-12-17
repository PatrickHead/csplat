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
 *  @file parse.h
 *
 *  @brief C syntax parsing module, targetting just what is needed to parse
 *         enums, structs, and unions
 */

#ifndef PARSE_H
#define PARSE_H

#include "source-type.h"
#include "include-type.h"
#include "declaration-type.h"
#include "include-directories.h"
#include "file.h"
#include "files.h"
#include "include.h"
#include "includes.h"
#include "enumeration.h"
#include "enumerations.h"
#include "enum.h"
#include "array.h"
#include "arrays.h"
#include "member.h"
#include "members.h"
#include "union.h"
#include "struct.h"
#include "declaration.h"
#include "declarations.h"
#include "project.h"
#include "strapp.h"
#include "comment-suspense.h"

bool csplat_parse_files(csplat_project *proj, int n_files, char **files);
bool csplat_parse_file(csplat_project *proj, char *file_name);
bool csplat_parse_buffer(csplat_project *proj, char *file_name, char *s);

#endif // PARSE_H
