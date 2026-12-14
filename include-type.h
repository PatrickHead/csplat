#ifndef CSPL_INCLUDE_TYPE_H
#define CSPL_INCLUDE_TYPE_H

typedef enum
{
  cspl_include_type_system,
  cspl_include_type_local,
  cspl_include_type_project
} cspl_include_type;

const char *cspl_include_type_to_string(cspl_include_type type);
cspl_include_type cspl_include_type_from_string(const char *s);

#endif // CSPL_INCLUDE_TYPE_H
