#ifndef CSPL_ANNOTATION_TYPE_H
#define CSPL_ANNOTATION_TYPE_H

typedef enum csplat_annotation_type csplat_annotation_type;

enum csplat_annotation_type
{
  csplat_annotation_type_none,
  csplat_annotation_type_plain,
  csplat_annotation_type_doxygen
};

const char *csplat_annotation_type_to_string(csplat_annotation_type type);
csplat_annotation_type csplat_annotation_type_from_string(const char *s);

#endif // CSPL_ANNOTATION_TYPE_H
