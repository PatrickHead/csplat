#ifndef CSPL_COMMENT_SUSPENSE_H
#define CSPL_COMMENT_SUSPENSE_H

#include "comment.h"

void csplat_comment_suspense_init(void);
void csplat_comment_suspense_cleanup(void);
void csplat_comment_suspense_clear(void);

csplat_comment *csplat_comment_suspense_pending(void);
void csplat_comment_suspense_suspend(csplat_comment *c);

#endif // CSPL_COMMENT_SUSPENSE_H
