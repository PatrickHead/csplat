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
 *  @file project.c
 *
 *  @brief struct and functions to manage csplat project
 */

#warning add internal annotation

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "project.h"

csplat_project *csplat_project_new(void)
{
  csplat_project *p = NULL;

  p = malloc(sizeof(csplat_project));
  if (p) memset(p, 0, sizeof(csplat_project));

  return p;
}

void csplat_project_free(csplat_project *p)
{
  if (!p) goto exit;

  if (p->options) csplat_options_free(p->options);
  if (p->files) csplat_files_free(p->files);
  if (p->includes) csplat_includes_free(p->includes);
  if (p->declarations) csplat_declarations_free(p->declarations);
  free(p);

exit:
  return;
}

