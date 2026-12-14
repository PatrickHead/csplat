#include "project.h"
#include "gen-declaration.h"
#include "gen-declaration-enum.h"
#include "gen-declaration-union.h"
#include "gen-declaration-struct.h"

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

