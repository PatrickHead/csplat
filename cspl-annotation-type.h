#ifndef CSPL_ANNOTATION_TYPE_H
#define CSPL_ANNOTATION_TYPE_H

typedef enum cspl_annotation_type cspl_annotation_type;

enum cspl_annotation_type
{
  cspl_annotation_type_none,
  cspl_annotation_type_plain,
  cspl_annotation_type_doxygen
};

const char *cspl_annotation_type_to_string(cspl_annotation_type type);
cspl_annotation_type cspl_annotation_type_from_string(const char *s);

#endif // CSPL_ANNOTATION_TYPE_H
