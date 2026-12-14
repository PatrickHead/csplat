#include <string.h>

#include "include-type.h"

const char *csplat_include_type_to_string(csplat_include_type type)
{
  switch (type)
  {
    case csplat_include_type_system:
      return "csplat_include_type_system";
      break;

    case csplat_include_type_local:
      return "csplat_include_type_local";
      break;

    case csplat_include_type_project:
      return "csplat_include_type_project";
      break;
  }

  return "[UNKNOWN]";
}

csplat_include_type csplat_include_type_from_string(const char *s)
{
  if (!s) goto exit;

  if (!strncasecmp(s, "csplat_include_type_system", 24) ||
      !strncasecmp(s, "system", 6))
    return csplat_include_type_system;

  if (!strncasecmp(s, "csplat_include_type_local", 23) ||
      !strncasecmp(s, "local", 5))
    return csplat_include_type_local;

  if (!strncasecmp(s, "csplat_include_type_project", 25) ||
      !strncasecmp(s, "project", 7))
    return csplat_include_type_project;

exit:
  return csplat_include_type_system;
}

