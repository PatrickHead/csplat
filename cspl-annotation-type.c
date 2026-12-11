#include <string.h>

#include "cspl-annotation-type.h"

const char *cspl_annotation_type_to_string(cspl_annotation_type type)
{
  switch (type)
  {
    case cspl_annotation_type_none: return "none";
    case cspl_annotation_type_plain: return "plain";
    case cspl_annotation_type_doxygen: return "doxygen";
  }

  return "none";
}

cspl_annotation_type cspl_annotation_type_from_string(const char *s)
{
  if (!s) return cspl_annotation_type_none;

  if (!strcasecmp(s, "none")) return cspl_annotation_type_none;
  else if (!strcasecmp(s, "plain")) return cspl_annotation_type_plain;
  else if (!strcasecmp(s, "doxygen")) return cspl_annotation_type_doxygen;

  return cspl_annotation_type_none;
}

