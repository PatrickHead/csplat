#include <string.h>

#include "license-type.h"

const char *csplat_license_type_to_string(csplat_license_type type)
{
  switch (type)
  {
    case csplat_license_type_none: return "none";
    case csplat_license_type_GPL_v3: return "gplv3";
    case csplat_license_type_LGPL_v3: return "lgplv3";
    case csplat_license_type_USA_LGPL_v3: return "usalgplv3";
    case csplat_license_type_DoN_LGPL_v3: return "donlgplv3";
    case csplat_license_type_public_domain: return "publicdomain";
  }

  return "none";
}

csplat_license_type csplat_license_type_from_string(const char *s)
{
  csplat_license_type type = csplat_license_type_none;

  if (!s) goto exit;

  if (!strcasecmp(s, "gplv3"))
    type = csplat_license_type_GPL_v3;
  else if (!strcasecmp(s, "lgplv3"))
    type = csplat_license_type_LGPL_v3;
  else if (!strcasecmp(s, "usalgplv3"))
    type = csplat_license_type_USA_LGPL_v3;
  else if (!strcasecmp(s, "donlgplv3"))
    type = csplat_license_type_DoN_LGPL_v3;
  else if (!strcasecmp(s, "publicdomain"))
    type = csplat_license_type_public_domain;

exit:
  return type;
}

