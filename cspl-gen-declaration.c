#include "cspl-project.h"
#include "cspl-gen-declaration.h"
#include "cspl-gen-declaration-enum.h"
#include "cspl-gen-declaration-union.h"
#include "cspl-gen-declaration-struct.h"

bool cspl_generate_declaration(cspl_project *proj, cspl_declaration *decl)
{
  bool errors = true;

  if (!proj || !decl) goto exit;

  switch (decl->type)
  {
    case cspl_declaration_type_enum:
      errors = cspl_generate_declaration_enum(proj, decl->en);
      break;

    case cspl_declaration_type_union:
      errors = cspl_generate_declaration_union(proj, decl->un);
      break;

    case cspl_declaration_type_struct:
      errors = cspl_generate_declaration_struct(proj, decl->st);
      break;
  }

exit:
  return errors;
}

