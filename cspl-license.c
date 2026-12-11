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
 *  @file cspl_license.c
 *  @brief utility functions for license text included in generated code
 */

#include "config.h"

#include <stdio.h>
#include <string.h>

#include "cspl-license.h"

  /**
   *  @fn char *cspl_license_get_text(cspl_license_type type);
   *
   *  @brief returns cspl_license text for @p type
   *
   *  @param type - cspl_license_type of text to return
   *
   *  @returns string containing text of @p type cspl_license
   */

#include "gplv3.txt.h"
#include "lgplv3.txt.h"
#include "usalgplv3.txt.h"
#include "donlgplv3.txt.h"
#include "publicdomain.txt.h"
  
const char *cspl_license_get_text(cspl_license_type type)
{
  switch (type)
  {
    case cspl_license_type_none: return NULL;
    case cspl_license_type_GPL_v3: return _gplv3;
    case cspl_license_type_LGPL_v3: return _lgplv3;
    case cspl_license_type_USA_LGPL_v3: return _usalgplv3;
    case cspl_license_type_DoN_LGPL_v3: return _donlgplv3;
    case cspl_license_type_public_domain: return _publicdomain;
  }

  return NULL;
}

  /**
   *  @fn void cspl_license_emit(FILE *f)
   *
   *  @brief outputs the currently selected cspl_license text
   *
   *  @param f - open FILE * for output
   *  @param p - pointer to @a cspl_project struct
   *
   *  @par Returns
   *  Nothing.
   */

void cspl_license_emit(FILE *f, cspl_license_type type)
{
  const char *cspl_license_text = NULL;

  if (!f) f = stdout;

  cspl_license_text = cspl_license_get_text(type);
  if (!cspl_license_text) goto exit;

  fputs(cspl_license_text, f);
  fputs("\n", f);

exit:
  return;
}

