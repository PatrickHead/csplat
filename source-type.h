#ifndef CSPL_SOURCE_TYPE_H
#define CSPL_SOURCE_TYPE_H

typedef enum
{
  cspl_source_type_primitive,
  cspl_source_type_external,
  cspl_source_type_project,
  cspl_source_type_TBD
} cspl_source_type;

const char *cspl_source_type_to_string(cspl_source_type type);
cspl_source_type cspl_source_type_from_string(const char *s);

#endif // CSPL_SOURCE_TYPE_H
