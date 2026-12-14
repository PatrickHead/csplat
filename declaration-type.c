#include <string.h>

#include "declaration-type.h"

const char *csplat_declaration_type_to_string(csplat_declaration_type type)
{
  switch (type)
  {
    case csplat_declaration_type_enum:
      return "csplat_declaration_type_enum";
      break;

    case csplat_declaration_type_union:
      return "csplat_declaration_type_union";
      break;

    case csplat_declaration_type_struct:
      return "csplat_declaration_type_struct";
      break;
  }

  return "[UNKNOWN]";
}

csplat_declaration_type csplat_declaration_type_from_string(const char *s)
{
  if (!s) goto exit;

  if (!strncasecmp(s, "csplat_declaration_type_enum", 26) ||
      !strncasecmp(s, "enum", 4))
    return csplat_declaration_type_enum;

  if (!strncasecmp(s, "csplat_declaration_type_union", 27) ||
      !strncasecmp(s, "union", 5))
    return csplat_declaration_type_union;

  if (!strncasecmp(s, "csplat_declaration_type_struct", 28) ||
      !strncasecmp(s, "struct", 6))
    return csplat_declaration_type_struct;

exit:
  return csplat_declaration_type_enum;
}

