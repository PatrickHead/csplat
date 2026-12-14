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
 *  @file csplat_license.c
 *  @brief utility functions for license text included in generated code
 */

#include "config.h"

#include <stdio.h>
#include <string.h>

#include "license.h"

  /**
   *  @fn char *csplat_license_get_text(csplat_license_type type);
   *
   *  @brief returns csplat_license text for @p type
   *
   *  @param type - csplat_license_type of text to return
   *
   *  @returns string containing text of @p type csplat_license
   */

#include "gplv3.txt.h"
#include "lgplv3.txt.h"
#include "publicdomain.txt.h"
  
const char *csplat_license_get_text(csplat_license_type type)
{
  switch (type)
  {
    case csplat_license_type_none: return NULL;
    case csplat_license_type_GPL_v3: return _gplv3;
    case csplat_license_type_LGPL_v3: return _lgplv3;
    case csplat_license_type_public_domain: return _publicdomain;
  }

  return NULL;
}

  /**
   *  @fn void csplat_license_emit(FILE *f)
   *
   *  @brief outputs the currently selected csplat_license text
   *
   *  @param f - open FILE * for output
   *  @param p - pointer to @a csplat_project struct
   *
   *  @par Returns
   *  Nothing.
   */

void csplat_license_emit(FILE *f, csplat_license_type type)
{
  const char *csplat_license_text = NULL;

  if (!f) f = stdout;

  csplat_license_text = csplat_license_get_text(type);
  if (!csplat_license_text) goto exit;

  fputs(csplat_license_text, f);
  fputs("\n", f);

exit:
  return;
}

