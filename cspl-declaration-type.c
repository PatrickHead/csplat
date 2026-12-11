#include <string.h>

#include "cspl-declaration-type.h"

const char *cspl_declaration_type_to_string(cspl_declaration_type type)
{
  switch (type)
  {
    case cspl_declaration_type_enum:
      return "cspl_declaration_type_enum";
      break;

    case cspl_declaration_type_union:
      return "cspl_declaration_type_union";
      break;

    case cspl_declaration_type_struct:
      return "cspl_declaration_type_struct";
      break;
  }

  return "[UNKNOWN]";
}

cspl_declaration_type cspl_declaration_type_from_string(const char *s)
{
  if (!s) goto exit;

  if (!strncasecmp(s, "cspl_declaration_type_enum", 26) ||
      !strncasecmp(s, "enum", 4))
    return cspl_declaration_type_enum;

  if (!strncasecmp(s, "cspl_declaration_type_union", 27) ||
      !strncasecmp(s, "union", 5))
    return cspl_declaration_type_union;

  if (!strncasecmp(s, "cspl_declaration_type_struct", 28) ||
      !strncasecmp(s, "struct", 6))
    return cspl_declaration_type_struct;

exit:
  return cspl_declaration_type_enum;
}

