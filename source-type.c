#include <string.h>

#include "source-type.h"

const char *csplat_source_type_to_string(csplat_source_type type)
{
  switch (type)
  {
    case csplat_source_type_primitive:
      return "csplat_source_type_primitive";
      break;

    case csplat_source_type_external:
      return "csplat_source_type_external";
      break;

    case csplat_source_type_project:
      return "csplat_source_type_project";
      break;

    case csplat_source_type_TBD:
      return "csplat_source_type_TBD";
      break;
  }

  return "[UNKNOWN]";
}

csplat_source_type csplat_source_type_from_string(const char *s)
{
  if (!s) goto exit;

  if (!strncasecmp(s, "csplat_source_type_primitive", 26) ||
      !strncasecmp(s, "primitive", 9))
    return csplat_source_type_primitive;

  if (!strncasecmp(s, "csplat_source_type_external", 25) ||
      !strncasecmp(s, "external", 8))
    return csplat_source_type_external;

  if (!strncasecmp(s, "csplat_source_type_project", 24) ||
      !strncasecmp(s, "project", 7))
    return csplat_source_type_project;

  if (!strncasecmp(s, "csplat_source_type_TBD", 20) ||
      !strncasecmp(s, "TBD", 3))
    return csplat_source_type_project;

exit:
  return csplat_source_type_primitive;
}

