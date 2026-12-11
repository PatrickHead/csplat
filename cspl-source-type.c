#include <string.h>

#include "cspl-source-type.h"

const char *cspl_source_type_to_string(cspl_source_type type)
{
  switch (type)
  {
    case cspl_source_type_primitive:
      return "cspl_source_type_primitive";
      break;

    case cspl_source_type_external:
      return "cspl_source_type_external";
      break;

    case cspl_source_type_project:
      return "cspl_source_type_project";
      break;

    case cspl_source_type_TBD:
      return "cspl_source_type_TBD";
      break;
  }

  return "[UNKNOWN]";
}

cspl_source_type cspl_source_type_from_string(const char *s)
{
  if (!s) goto exit;

  if (!strncasecmp(s, "cspl_source_type_primitive", 26) ||
      !strncasecmp(s, "primitive", 9))
    return cspl_source_type_primitive;

  if (!strncasecmp(s, "cspl_source_type_external", 25) ||
      !strncasecmp(s, "external", 8))
    return cspl_source_type_external;

  if (!strncasecmp(s, "cspl_source_type_project", 24) ||
      !strncasecmp(s, "project", 7))
    return cspl_source_type_project;

  if (!strncasecmp(s, "cspl_source_type_TBD", 20) ||
      !strncasecmp(s, "TBD", 3))
    return cspl_source_type_project;

exit:
  return cspl_source_type_primitive;
}

