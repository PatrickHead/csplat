/*
 *  Copyright 2026 Patrick Head
 *
 *  This program is free software: you can redistribute it and/or modify it
 *  under the terms of the GNU General Public License as published by the
 *  Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful, but WITHOUT
 *  ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 *  FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License
 *  for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program. If not, see <https://www.gnu.org/licenses/>.
 */

/**
 *  @file options.c
 *
 *  @brief struct and functions to manage project options
 */

#warning add internal annotation

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <getopt.h>

#include "options.h"

csplat_options *csplat_options_parse(int argc, char **argv)
{
  csplat_options *os = NULL;
  int c;

  if ((argc <= 0) || !argv) goto exit;

  os = csplat_options_new();
  if (!os) goto exit;

  while ((c = getopt(argc, argv, "p:I:s:g:a:l:Cc:o:dh")) != EOF)
  {
    switch (c)
    {
      case 'p':
        csplat_options_set_proj_name(os, optarg);
        break;

      case 'I':
        if (!os->include_directories)
        {
          os->include_directories = csplat_include_directories_new();
          if (!os->include_directories) goto exit;
        }
        csplat_include_directories_add(os->include_directories, strdup(optarg));
        break;

      case 's': csplat_options_set_gen_single_file(os, true); break;

      case 'g': /* parse_generator_options(os, optarg); */ break;

      case 'd': csplat_options_set_dump(os, true); break;

      case 'a':
        csplat_options_set_annotation_type(os,
                                    csplat_annotation_type_from_string(optarg));
        break;

      case 'l':
        csplat_options_set_license_type(os, csplat_license_type_from_string(optarg));
        break;

      case 'C': csplat_options_set_cpp_compatible(os, true); break;

      case 'o':
        csplat_options_set_output_dir(os, optarg);
        break;

      case 'h': csplat_options_set_help_requested(os, true); break;

      case 'c':
        csplat_options_set_copyright(os, optarg);
        break;

      default:
        csplat_options_free(os);
        os = NULL;
        goto exit;
    }
  }

exit:
  return os;
}

csplat_options *csplat_options_new(void)
{
  csplat_options *os;

  os = malloc(sizeof(csplat_options));
  if (os) memset(os, 0, sizeof(csplat_options));

  return os;
}

void csplat_options_free(csplat_options *os)
{
  if (!os) return;
  if (os->proj_name) free(os->proj_name);
  if (os->include_directories)
    csplat_include_directories_free(os->include_directories);
  if (os->output_dir) free(os->output_dir);
  if (os->copyright) free(os->copyright);
  free(os);
}

char *csplat_options_get_proj_name(csplat_options *os)
{
  return os ? os->proj_name : NULL;
}

void csplat_options_set_proj_name(csplat_options *os, const char *proj_name)
{
  if (!os) return;
  if (os->proj_name) free(os->proj_name);
  os->proj_name = NULL;
  if (proj_name) os->proj_name = (char *)proj_name;
}

csplat_include_directories *csplat_options_get_include_directories(csplat_options *os)
{
  return os ? os->include_directories : NULL;
}

void csplat_options_set_include_directories(csplat_options *os,
                              csplat_include_directories *include_directories)
{
  if (!os) return;
  if (os->include_directories)
    csplat_include_directories_free(os->include_directories);
  os->include_directories = NULL;
  os->include_directories = include_directories;
}

char *csplat_options_get_output_dir(csplat_options *os)
{
  return os ? os->output_dir : NULL;
}

void csplat_options_set_output_dir(csplat_options *os, const char *output_dir)
{
  if (!os) return;
  if (os->output_dir) free(os->output_dir);
  os->output_dir = NULL;
  if (output_dir) os->output_dir = strdup(output_dir);
}

bool csplat_options_get_gen_single_file(csplat_options *os)
{
  return os ? os->gen_single_file : false;
}

void csplat_options_set_gen_single_file(csplat_options *os, bool flag)
{
  if (os) os->gen_single_file = flag;
}

bool csplat_options_get_gen_makefile(csplat_options *os)
{
  return os ? os->gen_makefile : false;
}

void csplat_options_set_gen_makefile(csplat_options *os, bool flag)
{
  if (os) os->gen_makefile = flag;
}

bool csplat_options_get_gen_vector(csplat_options *os)
{
  return os ? os->gen_vector : false;
}

void csplat_options_set_gen_vector(csplat_options *os, bool flag)
{
  if (os) os->gen_vector = flag;
}

bool csplat_options_get_gen_list(csplat_options *os)
{
  return os ? os->gen_list : false;
}

void csplat_options_set_gen_list(csplat_options *os, bool flag)
{
  if (os) os->gen_list = flag;
}

bool csplat_options_get_gen_avl(csplat_options *os)
{
  return os ? os->gen_avl : false;
}

void csplat_options_set_gen_avl(csplat_options *os, bool flag)
{
  if (os) os->gen_avl = flag;
}

bool csplat_options_get_gen_xml(csplat_options *os)
{
  return os ? os->gen_xml : false;
}

void csplat_options_set_gen_xml(csplat_options *os, bool flag)
{
  if (os) os->gen_xml = flag;
}

bool csplat_options_get_gen_json(csplat_options *os)
{
  return os ? os->gen_json : false;
}

void csplat_options_set_gen_json(csplat_options *os, bool flag)
{
  if (os) os->gen_json = flag;
}

bool csplat_options_get_gen_dump(csplat_options *os)
{
  return os ? os->gen_dump : false;
}

void csplat_options_set_gen_dump(csplat_options *os, bool flag)
{
  if (os) os->gen_dump = flag;
}

bool csplat_options_get_help_requested(csplat_options *os)
{
  return os ? os->help_requested : false;
}

void csplat_options_set_help_requested(csplat_options *os, bool flag)
{
  if (os) os->help_requested = flag;
}

bool csplat_options_get_dump(csplat_options *os)
{
  return os ? os->dump : false;
}

void csplat_options_set_dump(csplat_options *os, bool flag)
{
  if (os) os->dump = flag;
}

csplat_annotation_type csplat_options_get_annotation_type(csplat_options *os)
{
  return os ? os->annotation : csplat_annotation_type_none;
}

void csplat_options_set_annotation_type(csplat_options *os,
                                      csplat_annotation_type type)
{
  if (os) os->annotation = type;
}

csplat_license_type csplat_options_get_license_type(csplat_options *os)
{
  return os ? os->license : csplat_license_type_none;
}

void csplat_options_set_license_type(csplat_options *os, csplat_license_type type)
{
  if (os) os->license = type;
}

bool csplat_options_get_cpp_compatible(csplat_options *os)
{
  return os ? os->cpp_compatible : false;
}

void csplat_options_set_cpp_compatible(csplat_options *os, bool flag)
{
  if (os) os->cpp_compatible = flag;
}

char *csplat_options_get_copyright(csplat_options *os)
{
  return os ? os->copyright : NULL;
}

void csplat_options_set_copyright(csplat_options *os, const char *copyright)
{
  if (!os) return;
  if (os->copyright) free(os->copyright);
  os->copyright = NULL;
  if (copyright) os->copyright = strdup(copyright);
}

