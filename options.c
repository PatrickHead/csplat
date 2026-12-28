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

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <getopt.h>

#include "options.h"

static void parse_generator_options(csplat_options *opts, char *gen_str);

  /**
   *  @brief  parses command line arguments into project option settings
   *
   *  @param argc - number of command line arguments
   *  @param argv - array of strings containing command line arguments
   *
   *  @return pointer to @a csplat_options struct on success, NULL on error
   */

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

      case 'g': parse_generator_options(os, optarg); break;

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

  /**
   *  @brief  creates an instance of @a csplat_options struct
   *
   *  @par Parameters
   *         None.
   *
   *  @return pointer to @a csplat_options struct on success, NULL on error
   */

csplat_options *csplat_options_new(void)
{
  csplat_options *os;

  os = malloc(sizeof(csplat_options));
  if (os) memset(os, 0, sizeof(csplat_options));

  return os;
}

  /**
   *  @brief  frees all memory allocated to @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *
   *  @return pointer to @a csplat_options struct on success, NULL on error
   */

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

  /**
   *  @brief  gets value of <i>proj_name</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *
   *  @return string containing project name
   */

char *csplat_options_get_proj_name(csplat_options *os)
{
  return os ? os->proj_name : NULL;
}

  /**
   *  @brief  sets value of <i>proj_name</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *  @param proj_name - string containing new project name
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_options_set_proj_name(csplat_options *os, const char *proj_name)
{
  if (!os) return;
  if (os->proj_name) free(os->proj_name);
  os->proj_name = NULL;
  if (proj_name) os->proj_name = (char *)proj_name;
}

  /**
   *  @brief  gets value of <i>include_directories</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *
   *  @return pointer @a csplat_include_directories struct
   */

csplat_include_directories *csplat_options_get_include_directories(csplat_options *os)
{
  return os ? os->include_directories : NULL;
}

  /**
   *  @brief  sets value of <i>include_directories</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *  @param include_directories - pointer to @a cspl_include_directories struct
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_options_set_include_directories(csplat_options *os,
                              csplat_include_directories *include_directories)
{
  if (!os) return;
  if (os->include_directories)
    csplat_include_directories_free(os->include_directories);
  os->include_directories = NULL;
  os->include_directories = include_directories;
}

  /**
   *  @brief  gets value of <i>output_dir</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *
   *  @return string containing path to output directory
   */

char *csplat_options_get_output_dir(csplat_options *os)
{
  return os ? os->output_dir : NULL;
}

  /**
   *  @brief  sets value of <i>output_dir</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *  @param output_dir - string containing new path to output directory
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_options_set_output_dir(csplat_options *os, const char *output_dir)
{
  if (!os) return;
  if (os->output_dir) free(os->output_dir);
  os->output_dir = NULL;
  if (output_dir) os->output_dir = strdup(output_dir);
}

  /**
   *  @brief  gets value of <i>single_file</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *
   *  @return true if single file generation, false if multiple files (default)
   */

bool csplat_options_get_gen_single_file(csplat_options *os)
{
  return os ? os->gen_single_file : false;
}

  /**
   *  @brief  sets value of <i>single_file</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *  @param single_file - true if single file generation, false if multiple
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_options_set_gen_single_file(csplat_options *os, bool flag)
{
  if (os) os->gen_single_file = flag;
}

  /**
   *  @brief  gets value of <i>gen_makefile</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *
   *  @return bool value of <i>gen_makefile</i> 
   */

bool csplat_options_get_gen_makefile(csplat_options *os)
{
  return os ? os->gen_makefile : false;
}

  /**
   *  @brief  sets value of <i>gen_makefile</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *  @param flag - true to generate Makefile(s)
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_options_set_gen_makefile(csplat_options *os, bool flag)
{
  if (os) os->gen_makefile = flag;
}

  /**
   *  @brief  gets value of <i>gen_vector</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *
   *  @return bool, value of <i>gen_vector</i>
   */

bool csplat_options_get_gen_vector(csplat_options *os)
{
  return os ? os->gen_vector : false;
}

  /**
   *  @brief  sets value of <i>gen_vector</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *  @param gen_vector - true to generate vector API code
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_options_set_gen_vector(csplat_options *os, bool flag)
{
  if (os) os->gen_vector = flag;
}

  /**
   *  @brief  gets value of <i>gen_list</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *
   *  @return bool, value of <i>gen_list</i>
   */

bool csplat_options_get_gen_list(csplat_options *os)
{
  return os ? os->gen_list : false;
}

  /**
   *  @brief  sets value of <i>gen_list</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *  @param gen_list - true to generate list API code
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_options_set_gen_list(csplat_options *os, bool flag)
{
  if (os) os->gen_list = flag;
}

  /**
   *  @brief  gets value of <i>gen_avl</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *
   *  @return bool, value of <i>gen_avl</i>
   */

bool csplat_options_get_gen_avl(csplat_options *os)
{
  return os ? os->gen_avl : false;
}

  /**
   *  @brief  sets value of <i>gen_avl</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *  @param gen_avl - true to generate AVL API code
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_options_set_gen_avl(csplat_options *os, bool flag)
{
  if (os) os->gen_avl = flag;
}

  /**
   *  @brief  gets value of <i>gen_xml</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *
   *  @return bool, value of <i>gen_xml</i>
   */

bool csplat_options_get_gen_xml(csplat_options *os)
{
  return os ? os->gen_xml : false;
}

  /**
   *  @brief  sets value of <i>gen_xml</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *  @param gen_xml - true to generate XML API code
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_options_set_gen_xml(csplat_options *os, bool flag)
{
  if (os) os->gen_xml = flag;
}

  /**
   *  @brief  gets value of <i>gen_json</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *
   *  @return bool, value of <i>gen_json</i>
   */

bool csplat_options_get_gen_json(csplat_options *os)
{
  return os ? os->gen_json : false;
}

  /**
   *  @brief  sets value of <i>gen_json</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *  @param gen_json - true to generate JSON API code
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_options_set_gen_json(csplat_options *os, bool flag)
{
  if (os) os->gen_json = flag;
}

  /**
   *  @brief  gets value of <i>gen_dump</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *
   *  @return bool, value of <i>gen_dump</i>
   */

bool csplat_options_get_gen_dump(csplat_options *os)
{
  return os ? os->gen_dump : false;
}

  /**
   *  @brief  sets value of <i>gen_dump</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *  @param gen_dump - true to generate internal data dumper code
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_options_set_gen_dump(csplat_options *os, bool flag)
{
  if (os) os->gen_dump = flag;
}

  /**
   *  @brief  gets value of <i>help_requested</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *
   *  @return true if help requested from command line
   */

bool csplat_options_get_help_requested(csplat_options *os)
{
  return os ? os->help_requested : false;
}

  /**
   *  @brief  sets value of <i>help_requested</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *  @param help_requested - true to display help message
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_options_set_help_requested(csplat_options *os, bool flag)
{
  if (os) os->help_requested = flag;
}

  /**
   *  @brief  gets value of <i>get_dump</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *
   *  @return true if output should be an internal data dump
   */

bool csplat_options_get_dump(csplat_options *os)
{
  return os ? os->dump : false;
}

  /**
   *  @brief  sets value of <i>set_dump</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *  @param set_dump - true to output internal data dump
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_options_set_dump(csplat_options *os, bool flag)
{
  if (os) os->dump = flag;
}

  /**
   *  @brief  gets value of <i>annotation_type</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *
   *  @return @a csplat_annotation_type
   */

csplat_annotation_type csplat_options_get_annotation_type(csplat_options *os)
{
  return os ? os->annotation : csplat_annotation_type_none;
}

  /**
   *  @brief  sets value of <i>annotation_type</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *  @param annotation_type - @a csplat_annotation_type value
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_options_set_annotation_type(csplat_options *os,
                                      csplat_annotation_type type)
{
  if (os) os->annotation = type;
}

  /**
   *  @brief  gets value of <i>license_type</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *
   *  @return @a csplat_license_type value
   */

csplat_license_type csplat_options_get_license_type(csplat_options *os)
{
  return os ? os->license : csplat_license_type_none;
}

  /**
   *  @brief  sets value of <i>license_type</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *  @param type - @a csplat_license_type value
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_options_set_license_type(csplat_options *os, csplat_license_type type)
{
  if (os) os->license = type;
}

  /**
   *  @brief  gets value of <i>cpp_compatible</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *
   *  @return value of <i>cpp_compatible</i>
   */

bool csplat_options_get_cpp_compatible(csplat_options *os)
{
  return os ? os->cpp_compatible : false;
}

  /**
   *  @brief  sets value of <i>cpp_compatible</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *  @param cpp_compatible - true to generate C++ compatibility directives
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_options_set_cpp_compatible(csplat_options *os, bool flag)
{
  if (os) os->cpp_compatible = flag;
}

  /**
   *  @brief  gets value of <i>copyright</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *
   *  @return string copyright text
   */

char *csplat_options_get_copyright(csplat_options *os)
{
  return os ? os->copyright : NULL;
}

  /**
   *  @brief  sets value of <i>copyright</i> in @p os
   *
   *  @param os - pointer to @a csplat_options struct
   *  @param copyright - string containing new copyright text
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_options_set_copyright(csplat_options *os, const char *copyright)
{
  if (!os) return;
  if (os->copyright) free(os->copyright);
  os->copyright = NULL;
  if (copyright) os->copyright = strdup(copyright);
}

static void parse_generator_options(csplat_options *opts, char *gen_str)
{
  char *start, *end;

  if (!opts || !gen_str) goto exit;

  start = end = gen_str;
  while (*start)
  {
    end = start;
    while (*end && (*end != ',')) ++end;

    if (!strncasecmp(start, "makefile", end - start))
      opts->gen_makefile = true;
    else if (!strncasecmp(start, "vector", end - start))
      opts->gen_vector = true;
    else if (!strncasecmp(start, "list", end - start))
      opts->gen_list = true;
    else if (!strncasecmp(start, "avl", end - start))
      opts->gen_avl = true;
    else if (!strncasecmp(start, "xml", end - start))
      opts->gen_xml = true;
    else if (!strncasecmp(start, "json", end - start))
      opts->gen_json = true;
    else if (!strncasecmp(start, "dump", end - start))
      opts->gen_dump = true;

    start = end + (*end ? 1 : 0);
  }

exit:
  return;
}

