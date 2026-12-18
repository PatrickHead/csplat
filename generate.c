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
 *  @file generate.c
 *
 *  @brief master function that generates all configured code modules
 */

#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "generate.h"
#include "mkdir_p.h"

  /**
   *  @brief  main code generator for @p proj
   *
   *  implementation notes
   *
   *    supported api interfaces
   *
   *      declaration (always, if it doesn't exist)
   *        enum
   *        union
   *        struct
   *
   *      makefile (optional)
   *
   *      vector (struct or union) (optional)
   *
   *      list (struct or union) (optional)
   *
   *      avl (struct or union) (optional)
   *
   *      dump (optional)
   *
   *      annotation (optional)
   *        plain
   *        doxygen
   *
   *  @param proj - pointer to @a cspl_project struct
   *
   *  @return true on error, false on success
   */

bool csplat_generate(csplat_project *proj)
{
  bool errors = true;
  csplat_options *opts;
  csplat_declarations *ds;
  csplat_declaration *d;
  int i;

  if (!proj || !proj->declarations || !proj->options) goto exit;

  ds = proj->declarations;
  if (!ds) goto exit;

  opts = proj->options;
  if (!opts) goto exit;

  csplat_generate_output_directory(proj);

    /*
     *  generate code for each declaration
     */

  for (i = 0; i < ds->n; i++)
  {
    d = ds->declaration[i];
    if (!d) continue;

      /*
       * always generate basic type code
       */

    csplat_generate_declaration(proj, d);

      /*
       * generate optional components
       */

    if (csplat_options_get_gen_vector(opts)) csplat_generate_vector(proj, d);
    if (csplat_options_get_gen_list(opts)) csplat_generate_list(proj, d);
    if (csplat_options_get_gen_avl(opts)) csplat_generate_avl(proj, d);
    if (csplat_options_get_gen_xml(opts)) csplat_generate_xml(proj, d);
    if (csplat_options_get_gen_json(opts)) csplat_generate_json(proj, d);
  }

  if (csplat_options_get_gen_dump(opts)) csplat_generate_dump(proj);
  csplat_generate_tests(proj);
  if (csplat_options_get_gen_makefile(opts)) csplat_generate_makefile(proj);

  errors = false;
  
exit:
  return errors;
}

  /**
   *  @brief  generates output directory @p proj
   *
   *  @param proj - pointer to @a cspl_project struct
   *
   *  @return true on error, false on success
   */

bool csplat_generate_output_directory(csplat_project *proj)
{
  bool failed = true;
  csplat_options *opts;

  if (!proj || !proj->options) goto exit;

  opts = proj->options;

  if (!opts->output_dir)
    opts->output_dir = strdup(opts->proj_name);

  if (access(opts->output_dir, F_OK))
    if (mkdir_p(opts->output_dir, 0775))
      goto exit;

  failed = false;

exit:
  return failed;
}

