#ifndef CSPL_INCLUDE_TYPE_H
#define CSPL_INCLUDE_TYPE_H

typedef enum
{
  csplat_include_type_system,
  csplat_include_type_local,
  csplat_include_type_project
} csplat_include_type;

const char *csplat_include_type_to_string(csplat_include_type type);
csplat_include_type csplat_include_type_from_string(const char *s);

#endif // CSPL_INCLUDE_TYPE_H
