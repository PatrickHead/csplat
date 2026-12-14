/*
 *  Copyright 2026 Patrick T. Head
 *
 *  This program is free software: you can redistribute it and/or modify it
 *  under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 3 of the License, or (at your
 *  option) any later version.
 *
 *  This program is distributed in the hope that it will be useful, but WITHOUT
 *  ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 *  FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License
 *  for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program. If not, see <https://www.gnu.org/license/>.
 */

/**
 *  @file csplat_copyright.c
 *  @brief utility functions for copyright text included in generated code
 */

#include "config.h"

#include <stdio.h>
#include <string.h>

#include "copyright.h"

  /**
   *  @fn void csplat_copyright_emit(FILE *f, const char *text)
   *
   *  @brief outputs the currently selected csplat_copyright text
   *
   *  @param f - open FILE * for output
   *  @param text - copyright text to be included in comment section
   *
   *  @par Returns
   *  Nothing.
   */

void csplat_copyright_emit(FILE *f, const char *text)
{
  char *start, *eol;

  if (!text) goto exit;

  if (!f) f = stdout;

  fputs("/*\n", f);

  fputs(" *  Copyright ", f);

  start = (char *)text;
  while (*start)
  {
    eol = strchr(start, '\n');
    if (!eol)
    {
      if (start != text)
        fputs(" *  ", f);
      fprintf(f, "%s\n", start);
      break;
    }
    *eol = 0;
    if (start != text)
      fputs(" *  ", f);
    fprintf(f, "%s\n", start);
    start = eol + 1;
  }
    
  fputs(" */\n", f);
  fputs("\n", f);

exit:
  return;
}

