#include <string.h>

#include "cspl-include-type.h"

const char *cspl_include_type_to_string(cspl_include_type type)
{
  switch (type)
  {
    case cspl_include_type_system:
      return "cspl_include_type_system";
      break;

    case cspl_include_type_local:
      return "cspl_include_type_local";
      break;

    case cspl_include_type_project:
      return "cspl_include_type_project";
      break;
  }

  return "[UNKNOWN]";
}

cspl_include_type cspl_include_type_from_string(const char *s)
{
  if (!s) goto exit;

  if (!strncasecmp(s, "cspl_include_type_system", 24) ||
      !strncasecmp(s, "system", 6))
    return cspl_include_type_system;

  if (!strncasecmp(s, "cspl_include_type_local", 23) ||
      !strncasecmp(s, "local", 5))
    return cspl_include_type_local;

  if (!strncasecmp(s, "cspl_include_type_project", 25) ||
      !strncasecmp(s, "project", 7))
    return cspl_include_type_project;

exit:
  return cspl_include_type_system;
}

