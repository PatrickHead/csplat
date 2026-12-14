#include <string.h>

#include "annotation-type.h"

const char *csplat_annotation_type_to_string(csplat_annotation_type type)
{
  switch (type)
  {
    case csplat_annotation_type_none: return "none";
    case csplat_annotation_type_plain: return "plain";
    case csplat_annotation_type_doxygen: return "doxygen";
  }

  return "none";
}

csplat_annotation_type csplat_annotation_type_from_string(const char *s)
{
  if (!s) return csplat_annotation_type_none;

  if (!strcasecmp(s, "none")) return csplat_annotation_type_none;
  else if (!strcasecmp(s, "plain")) return csplat_annotation_type_plain;
  else if (!strcasecmp(s, "doxygen")) return csplat_annotation_type_doxygen;

  return csplat_annotation_type_none;
}

