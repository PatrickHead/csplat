#ifndef CSPL_OPTIONS_H
#define CSPL_OPTIONS_H

#include <stdbool.h>

#include "include-directories.h"
#include "annotation-type.h"
#include "license-type.h"

typedef struct csplat_options csplat_options;

struct csplat_options
{
  char *proj_name;
  csplat_include_directories *include_directories;
  char *output_dir;
  bool gen_single_file;
  bool gen_makefile;
  bool gen_vector;
  bool gen_list;
  bool gen_avl;
  bool gen_xml;
  bool gen_json;
  bool gen_dump;
  bool help_requested;
  bool dump;
  csplat_annotation_type annotation;
  csplat_license_type license;
  bool cpp_compatible;
  char *copyright;
};

csplat_options *csplat_options_parse(int argc, char **argv);

csplat_options *csplat_options_new(void);
void csplat_options_free(csplat_options *os);

char *csplat_options_get_proj_name(csplat_options *os);
void csplat_options_set_proj_name(csplat_options *os, const char *proj_name);

csplat_include_directories *csplat_options_get_include_directories(csplat_options *os);
void csplat_options_set_include_directories(csplat_options *os,
                              csplat_include_directories *include_directories);

char *csplat_options_get_output_dir(csplat_options *os);
void csplat_options_set_output_dir(csplat_options *os, const char *output_dir);

bool csplat_options_get_gen_single_file(csplat_options *os);
void csplat_options_set_gen_single_file(csplat_options *os, bool flag);

bool csplat_options_get_gen_makefile(csplat_options *os);
void csplat_options_set_gen_makefile(csplat_options *os, bool flag);

bool csplat_options_get_gen_vector(csplat_options *os);
void csplat_options_set_gen_vector(csplat_options *os, bool flag);

bool csplat_options_get_gen_list(csplat_options *os);
void csplat_options_set_gen_list(csplat_options *os, bool flag);

bool csplat_options_get_gen_avl(csplat_options *os);
void csplat_options_set_gen_avl(csplat_options *os, bool flag);

bool csplat_options_get_gen_xml(csplat_options *os);
void csplat_options_set_gen_xml(csplat_options *os, bool flag);

bool csplat_options_get_gen_json(csplat_options *os);
void csplat_options_set_gen_json(csplat_options *os, bool flag);

bool csplat_options_get_gen_dump(csplat_options *os);
void csplat_options_set_gen_dump(csplat_options *os, bool flag);

bool csplat_options_get_help_requested(csplat_options *os);
void csplat_options_set_help_requested(csplat_options *os, bool flag);

bool csplat_options_get_dump(csplat_options *os);
void csplat_options_set_dump(csplat_options *os, bool flag);

csplat_annotation_type csplat_options_get_annotation_type(csplat_options *os);
void csplat_options_set_annotation_type(csplat_options *os,
                                      csplat_annotation_type type);

csplat_license_type csplat_options_get_license_type(csplat_options *os);
void csplat_options_set_license_type(csplat_options *os, csplat_license_type type);

bool csplat_options_get_cpp_compatible(csplat_options *os);
void csplat_options_set_cpp_compatible(csplat_options *os, bool flag);

char *csplat_options_get_copyright(csplat_options *os);
void csplat_options_set_copyright(csplat_options *os, const char *copyright);

#endif // CSPL_OPTIONS_H
