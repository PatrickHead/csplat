#include <stddef.h>

#include "comment-suspense.h"

static csplat_comment *pending = NULL;

void csplat_comment_suspense_init(void) { csplat_comment_suspense_clear(); }

void csplat_comment_suspense_cleanup(void) { csplat_comment_suspense_clear(); }

void csplat_comment_suspense_clear(void)
{
  csplat_comment_free(pending);
  pending = NULL;
}

csplat_comment *csplat_comment_suspense_pending(void) { return pending; }

void csplat_comment_suspense_suspend(csplat_comment *c)
{
  if (pending) csplat_comment_free(pending);
  pending = c;
}

