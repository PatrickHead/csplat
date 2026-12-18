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
 *  @file csplat.c
 *
 *  @brief entry point of <b>csplat</b> application
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <getopt.h>

#include "parse.h"
#include "generate.h"
#include "dump.h"
#include "comment-suspense.h"

  /*
   *  module specific function prototypes
   */

static void usage(void);

  /**
   *  @brief main entry point for <b>csplat</b> application
   *
   *  @param argc - number of command line arguments
   *  @param argv - array of command line argument strings
   *
   *  @return integer, 0 on success, 1-127 on failure
   */

int main(int argc, char **argv)
{
  int rv = 0;
  struct stat st;
  csplat_project *proj = NULL;

  csplat_comment_suspense_init();

  proj = csplat_project_new();
  if (!proj) goto exit;

  proj->options = csplat_options_parse(argc, argv);
  if (!proj->options)
  {
    usage();
    rv = 1;
    goto exit;
  }

  if (csplat_options_get_help_requested(proj->options))
  {
    usage();
    rv = 1;
    goto exit;
  }

  memset(&st, 0, sizeof(struct stat));

  if (optind >= argc)
  {
    usage();
    rv = 1;
    goto exit;
  }

  if (csplat_parse_files(proj, argc - optind, &argv[optind]))
  {
    rv = 1;
    fprintf(stderr, "csplat: ERROR parsing files\n");
    goto exit;
  }

  if (csplat_options_get_dump(proj->options)) csplat_project_dump(proj, 0);
  else csplat_generate(proj);

exit:
  if (proj) csplat_project_free(proj);
  csplat_comment_suspense_cleanup();

  return rv;
}

  /*
   *  module specific functions
   */

static void usage(void)
{
  printf("csplat -h\n");
  printf("csplat [-p <csplat_project-name>]\n"
         "       [[-I <include-directory>] ...]\n"
         "       <decl file> ...\n");
}

