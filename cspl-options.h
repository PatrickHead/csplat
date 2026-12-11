#ifndef CSPL_OPTIONS_H
#define CSPL_OPTIONS_H

#include <stdbool.h>

#include "cspl-include-directories.h"
#include "cspl-annotation-type.h"
#include "cspl-license-type.h"

typedef struct cspl_options cspl_options;

struct cspl_options
{
  char *proj_name;
  cspl_include_directories *include_directories;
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
  cspl_annotation_type annotation;
  cspl_license_type license;
  bool cpp_compatible;
  char *copyright;
};

cspl_options *cspl_options_parse(int argc, char **argv);

cspl_options *cspl_options_new(void);
void cspl_options_free(cspl_options *os);

char *cspl_options_get_proj_name(cspl_options *os);
void cspl_options_set_proj_name(cspl_options *os, const char *proj_name);

cspl_include_directories *cspl_options_get_include_directories(cspl_options *os);
void cspl_options_set_include_directories(cspl_options *os,
                              cspl_include_directories *include_directories);

char *cspl_options_get_output_dir(cspl_options *os);
void cspl_options_set_output_dir(cspl_options *os, const char *output_dir);

bool cspl_options_get_gen_single_file(cspl_options *os);
void cspl_options_set_gen_single_file(cspl_options *os, bool flag);

bool cspl_options_get_gen_makefile(cspl_options *os);
void cspl_options_set_gen_makefile(cspl_options *os, bool flag);

bool cspl_options_get_gen_vector(cspl_options *os);
void cspl_options_set_gen_vector(cspl_options *os, bool flag);

bool cspl_options_get_gen_list(cspl_options *os);
void cspl_options_set_gen_list(cspl_options *os, bool flag);

bool cspl_options_get_gen_avl(cspl_options *os);
void cspl_options_set_gen_avl(cspl_options *os, bool flag);

bool cspl_options_get_gen_xml(cspl_options *os);
void cspl_options_set_gen_xml(cspl_options *os, bool flag);

bool cspl_options_get_gen_json(cspl_options *os);
void cspl_options_set_gen_json(cspl_options *os, bool flag);

bool cspl_options_get_gen_dump(cspl_options *os);
void cspl_options_set_gen_dump(cspl_options *os, bool flag);

bool cspl_options_get_help_requested(cspl_options *os);
void cspl_options_set_help_requested(cspl_options *os, bool flag);

bool cspl_options_get_dump(cspl_options *os);
void cspl_options_set_dump(cspl_options *os, bool flag);

cspl_annotation_type cspl_options_get_annotation_type(cspl_options *os);
void cspl_options_set_annotation_type(cspl_options *os,
                                      cspl_annotation_type type);

cspl_license_type cspl_options_get_license_type(cspl_options *os);
void cspl_options_set_license_type(cspl_options *os, cspl_license_type type);

bool cspl_options_get_cpp_compatible(cspl_options *os);
void cspl_options_set_cpp_compatible(cspl_options *os, bool flag);

char *cspl_options_get_copyright(cspl_options *os);
void cspl_options_set_copyright(cspl_options *os, const char *copyright);

#endif // CSPL_OPTIONS_H
