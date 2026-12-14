#ifndef CSPL_SOURCE_TYPE_H
#define CSPL_SOURCE_TYPE_H

typedef enum
{
  csplat_source_type_primitive,
  csplat_source_type_external,
  csplat_source_type_project,
  csplat_source_type_TBD
} csplat_source_type;

const char *csplat_source_type_to_string(csplat_source_type type);
csplat_source_type csplat_source_type_from_string(const char *s);

#endif // CSPL_SOURCE_TYPE_H
