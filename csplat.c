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

static void usage(void);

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

static void usage(void)
{
  printf("csplat -h\n");
  printf("csplat [-p <csplat_project-name>]\n"
         "       [[-I <include-directory>] ...]\n"
         "       <decl file> ...\n");
}

