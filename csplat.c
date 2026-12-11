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

#include "cspl-parse.h"
#include "cspl-generate.h"
#include "cspl-dump.h"
#include "cspl-comment-suspense.h"

static void usage(void);

int main(int argc, char **argv)
{
  int rv = 0;
  struct stat st;
  cspl_project *proj = NULL;

  cspl_comment_suspense_init();

  proj = cspl_project_new();
  if (!proj) goto exit;

  proj->options = cspl_options_parse(argc, argv);
  if (!proj->options)
  {
    usage();
    rv = 1;
    goto exit;
  }

  if (cspl_options_get_help_requested(proj->options))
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

  if (cspl_parse_files(proj, argc - optind, &argv[optind]))
  {
    rv = 1;
    fprintf(stderr, "csplat: ERROR parsing files\n");
    goto exit;
  }

  if (cspl_options_get_dump(proj->options)) cspl_project_dump(proj, 0);
  else cspl_generate(proj);

exit:
  if (proj) cspl_project_free(proj);
  cspl_comment_suspense_cleanup();

  return rv;
}

static void usage(void)
{
  printf("csplat -h\n");
  printf("csplat [-p <cspl_project-name>]\n"
         "       [[-I <include-directory>] ...]\n"
         "       <decl file> ...\n");
}

