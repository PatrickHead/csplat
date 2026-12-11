#include <string.h>

#include "cspl-license-type.h"

const char *cspl_license_type_to_string(cspl_license_type type)
{
  switch (type)
  {
    case cspl_license_type_none: return "none";
    case cspl_license_type_GPL_v3: return "gplv3";
    case cspl_license_type_LGPL_v3: return "lgplv3";
    case cspl_license_type_USA_LGPL_v3: return "usalgplv3";
    case cspl_license_type_DoN_LGPL_v3: return "donlgplv3";
    case cspl_license_type_public_domain: return "publicdomain";
  }

  return "none";
}

cspl_license_type cspl_license_type_from_string(const char *s)
{
  cspl_license_type type = cspl_license_type_none;

  if (!s) goto exit;

  if (!strcasecmp(s, "gplv3"))
    type = cspl_license_type_GPL_v3;
  else if (!strcasecmp(s, "lgplv3"))
    type = cspl_license_type_LGPL_v3;
  else if (!strcasecmp(s, "usalgplv3"))
    type = cspl_license_type_USA_LGPL_v3;
  else if (!strcasecmp(s, "donlgplv3"))
    type = cspl_license_type_DoN_LGPL_v3;
  else if (!strcasecmp(s, "publicdomain"))
    type = cspl_license_type_public_domain;

exit:
  return type;
}

