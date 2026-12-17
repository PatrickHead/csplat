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
 *  @file project.h
 *
 *  @brief struct and functions to manage csplat project
 */

#ifndef PROJECT_H
#define PROJECT_H

#include "options.h"
#include "files.h"
#include "includes.h"
#include "declarations.h"

  /**
   *  @brief create a type for a 'struct csplat_project'
   */

typedef struct csplat_project csplat_project;

  /**
   *  @brief aggregate of all data used during code generation
   */

struct csplat_project
{
  csplat_options *options;            /**< project options                  */
  csplat_files *files;                /**< all files encountered in project */
  csplat_includes *includes;          /**< list of include files declared   */
                                      /**< and encountered during parseing  */
  csplat_declarations *declarations;  /**< parsed type declarations         */
};

csplat_project *csplat_project_new(void);
void csplat_project_free(csplat_project *p);

#endif // PROJECT_H
