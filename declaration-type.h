#ifndef CSPL_DECLARATION_TYPE_H
#define CSPL_DECLARATION_TYPE_H

typedef enum
{
  csplat_declaration_type_enum,
  csplat_declaration_type_union,
  csplat_declaration_type_struct
} csplat_declaration_type;

const char *csplat_declaration_type_to_string(csplat_declaration_type type);
csplat_declaration_type csplat_declaration_type_from_string(const char *s);

#endif // CSPL_DECLARATION_TYPE_H
