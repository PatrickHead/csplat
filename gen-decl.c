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
 *  @file gen-decl.h
 *
 *  @brief generic declaration function generator
 */

#include "project.h"
#include "gen-decl.h"
#include "gen-decl-enum.h"
#include "gen-decl-union.h"
#include "gen-decl-struct.h"

  /**
   *  @brief  generates API functions to manage an instance an enum, struct, 
   *          or union
   *
   *          NOTE:  This function dispatches to specific code generator each
   *                 type of declaration
   *
   *  @param proj - pointer to @a cspl_project struct
   *  @param decl - pointer to @a cspl_declaration struct
   *
   *  @return true on error, false on success
   */

bool csplat_generate_declaration(csplat_project *proj, csplat_declaration *decl)
{
  bool errors = true;

  if (!proj || !decl) goto exit;

  switch (decl->type)
  {
    case csplat_declaration_type_enum:
      errors = csplat_generate_declaration_enum(proj, decl->en);
      break;

    case csplat_declaration_type_union:
      errors = csplat_generate_declaration_union(proj, decl->un);
      break;

    case csplat_declaration_type_struct:
      errors = csplat_generate_declaration_struct(proj, decl->st);
      break;
  }

exit:
  return errors;
}

