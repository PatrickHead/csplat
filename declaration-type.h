#ifndef CSPL_DECLARATION_TYPE_H
#define CSPL_DECLARATION_TYPE_H

typedef enum
{
  cspl_declaration_type_enum,
  cspl_declaration_type_union,
  cspl_declaration_type_struct
} cspl_declaration_type;

const char *cspl_declaration_type_to_string(cspl_declaration_type type);
cspl_declaration_type cspl_declaration_type_from_string(const char *s);

#endif // CSPL_DECLARATION_TYPE_H
