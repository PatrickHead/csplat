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

/** @file FILENAME.h
 *
 *  @brief DESCRIPTION
 */

#ifndef PROJECT_H
#define PROJECT_H

#include "options.h"
#include "files.h"
#include "includes.h"
#include "declarations.h"

typedef struct csplat_project csplat_project;

struct csplat_project
{
  csplat_options *options;
  csplat_files *files;
  csplat_includes *includes;
  csplat_declarations *declarations;
};

csplat_project *csplat_project_new(void);
void csplat_project_free(csplat_project *p);

#endif // PROJECT_H
