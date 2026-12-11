#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <getopt.h>

#include "cspl-options.h"

cspl_options *cspl_options_parse(int argc, char **argv)
{
  cspl_options *os = NULL;
  int c;

  if ((argc <= 0) || !argv) goto exit;

  os = cspl_options_new();
  if (!os) goto exit;

  while ((c = getopt(argc, argv, "p:I:s:g:a:l:Cc:o:dh")) != EOF)
  {
    switch (c)
    {
      case 'p':
        cspl_options_set_proj_name(os, optarg);
        break;

      case 'I':
        if (!os->include_directories)
        {
          os->include_directories = cspl_include_directories_new();
          if (!os->include_directories) goto exit;
        }
        cspl_include_directories_add(os->include_directories, strdup(optarg));
        break;

      case 's': cspl_options_set_gen_single_file(os, true); break;

      case 'g': /* parse_generator_options(os, optarg); */ break;

      case 'd': cspl_options_set_dump(os, true); break;

      case 'a':
        cspl_options_set_annotation_type(os,
                                    cspl_annotation_type_from_string(optarg));
        break;

      case 'l':
        cspl_options_set_license_type(os, cspl_license_type_from_string(optarg));
        break;

      case 'C': cspl_options_set_cpp_compatible(os, true); break;

      case 'o':
        cspl_options_set_output_dir(os, optarg);
        break;

      case 'h': cspl_options_set_help_requested(os, true); break;

      case 'c':
        cspl_options_set_copyright(os, optarg);
        break;

      default:
        cspl_options_free(os);
        os = NULL;
        goto exit;
    }
  }

exit:
  return os;
}

cspl_options *cspl_options_new(void)
{
  cspl_options *os;

  os = malloc(sizeof(cspl_options));
  if (os) memset(os, 0, sizeof(cspl_options));

  return os;
}

void cspl_options_free(cspl_options *os)
{
  if (!os) return;
  if (os->proj_name) free(os->proj_name);
  if (os->include_directories)
    cspl_include_directories_free(os->include_directories);
  if (os->output_dir) free(os->output_dir);
  if (os->copyright) free(os->copyright);
  free(os);
}

char *cspl_options_get_proj_name(cspl_options *os)
{
  return os ? os->proj_name : NULL;
}

void cspl_options_set_proj_name(cspl_options *os, const char *proj_name)
{
  if (!os) return;
  if (os->proj_name) free(os->proj_name);
  os->proj_name = NULL;
  if (proj_name) os->proj_name = (char *)proj_name;
}

cspl_include_directories *cspl_options_get_include_directories(cspl_options *os)
{
  return os ? os->include_directories : NULL;
}

void cspl_options_set_include_directories(cspl_options *os,
                              cspl_include_directories *include_directories)
{
  if (!os) return;
  if (os->include_directories)
    cspl_include_directories_free(os->include_directories);
  os->include_directories = NULL;
  os->include_directories = include_directories;
}

char *cspl_options_get_output_dir(cspl_options *os)
{
  return os ? os->output_dir : NULL;
}

void cspl_options_set_output_dir(cspl_options *os, const char *output_dir)
{
  if (!os) return;
  if (os->output_dir) free(os->output_dir);
  os->output_dir = NULL;
  if (output_dir) os->output_dir = strdup(output_dir);
}

bool cspl_options_get_gen_single_file(cspl_options *os)
{
  return os ? os->gen_single_file : false;
}

void cspl_options_set_gen_single_file(cspl_options *os, bool flag)
{
  if (os) os->gen_single_file = flag;
}

bool cspl_options_get_gen_makefile(cspl_options *os)
{
  return os ? os->gen_makefile : false;
}

void cspl_options_set_gen_makefile(cspl_options *os, bool flag)
{
  if (os) os->gen_makefile = flag;
}

bool cspl_options_get_gen_vector(cspl_options *os)
{
  return os ? os->gen_vector : false;
}

void cspl_options_set_gen_vector(cspl_options *os, bool flag)
{
  if (os) os->gen_vector = flag;
}

bool cspl_options_get_gen_list(cspl_options *os)
{
  return os ? os->gen_list : false;
}

void cspl_options_set_gen_list(cspl_options *os, bool flag)
{
  if (os) os->gen_list = flag;
}

bool cspl_options_get_gen_avl(cspl_options *os)
{
  return os ? os->gen_avl : false;
}

void cspl_options_set_gen_avl(cspl_options *os, bool flag)
{
  if (os) os->gen_avl = flag;
}

bool cspl_options_get_gen_xml(cspl_options *os)
{
  return os ? os->gen_xml : false;
}

void cspl_options_set_gen_xml(cspl_options *os, bool flag)
{
  if (os) os->gen_xml = flag;
}

bool cspl_options_get_gen_json(cspl_options *os)
{
  return os ? os->gen_json : false;
}

void cspl_options_set_gen_json(cspl_options *os, bool flag)
{
  if (os) os->gen_json = flag;
}

bool cspl_options_get_gen_dump(cspl_options *os)
{
  return os ? os->gen_dump : false;
}

void cspl_options_set_gen_dump(cspl_options *os, bool flag)
{
  if (os) os->gen_dump = flag;
}

bool cspl_options_get_help_requested(cspl_options *os)
{
  return os ? os->help_requested : false;
}

void cspl_options_set_help_requested(cspl_options *os, bool flag)
{
  if (os) os->help_requested = flag;
}

bool cspl_options_get_dump(cspl_options *os)
{
  return os ? os->dump : false;
}

void cspl_options_set_dump(cspl_options *os, bool flag)
{
  if (os) os->dump = flag;
}

cspl_annotation_type cspl_options_get_annotation_type(cspl_options *os)
{
  return os ? os->annotation : cspl_annotation_type_none;
}

void cspl_options_set_annotation_type(cspl_options *os,
                                      cspl_annotation_type type)
{
  if (os) os->annotation = type;
}

cspl_license_type cspl_options_get_license_type(cspl_options *os)
{
  return os ? os->license : cspl_license_type_none;
}

void cspl_options_set_license_type(cspl_options *os, cspl_license_type type)
{
  if (os) os->license = type;
}

bool cspl_options_get_cpp_compatible(cspl_options *os)
{
  return os ? os->cpp_compatible : false;
}

void cspl_options_set_cpp_compatible(cspl_options *os, bool flag)
{
  if (os) os->cpp_compatible = flag;
}

char *cspl_options_get_copyright(cspl_options *os)
{
  return os ? os->copyright : NULL;
}

void cspl_options_set_copyright(cspl_options *os, const char *copyright)
{
  if (!os) return;
  if (os->copyright) free(os->copyright);
  os->copyright = NULL;
  if (copyright) os->copyright = strdup(copyright);
}

