#include <stddef.h>

#include "cspl-comment-suspense.h"

static cspl_comment *pending = NULL;

void cspl_comment_suspense_init(void) { cspl_comment_suspense_clear(); }

void cspl_comment_suspense_cleanup(void) { cspl_comment_suspense_clear(); }

void cspl_comment_suspense_clear(void)
{
  cspl_comment_free(pending);
  pending = NULL;
}

cspl_comment *cspl_comment_suspense_pending(void) { return pending; }

void cspl_comment_suspense_suspend(cspl_comment *c)
{
  if (pending) cspl_comment_free(pending);
  pending = c;
}

