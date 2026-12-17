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
 *  @file options.h
 *
 *  @brief struct and functions to manage project options
 */

#ifndef OPTIONS_H
#define OPTIONS_H

#include <stdbool.h>

#include "include-directories.h"
#include "annotation-type.h"
#include "license-type.h"

  /**
   *  @brief create a type for 'struct csplat_options'
   */

typedef struct csplat_options csplat_options;

  /**
   *  @brief contains options settings for project
   */

struct csplat_options
{
  char *proj_name;                    /**<  project name                    */
  csplat_include_directories *include_directories;  /**<  list of search    */
                                                    /**<   directories for  */
                                                    /**<   include files    */
  char *output_dir;                   /**<  directory where generated       */
                                      /**<   files are placed               */
  bool gen_single_file;               /**<  flag, output a single source    */
                                      /**<   file if true                   */
  bool gen_makefile;                  /**<  flag, generate Makefile(s)      */
  bool gen_vector;                    /**<  flag, generate C++ style        */
                                      /**<   vector API                     */
  bool gen_list;                      /**<  flag, generate linked list API  */
  bool gen_avl;                       /**<  flag, generate AVL  tree API    */
  bool gen_xml;                       /**<  flag, generate XML API          */
  bool gen_json;                      /**<  flag, generate JSON API         */
  bool gen_dump;                      /**<  flag, generate internals dump   */
                                      /**<   functions                      */
  bool help_requested;                /**<  flag, output help message       */
  bool dump;                          /**<  flag, dump internals during run */
  csplat_annotation_type annotation;  /**<  annotation style to generate    */
  csplat_license_type license;        /**<  license style to generate       */
  bool cpp_compatible;                /**<  flag, emit C++ directives       */
  char *copyright;                    /**<  text of copyright to generate   */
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

#endif // OPTIONS_H
