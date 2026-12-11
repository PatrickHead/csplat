#ifndef CSPL_COMMENT_SUSPENSE_H
#define CSPL_COMMENT_SUSPENSE_H

#include "cspl-comment.h"

void cspl_comment_suspense_init(void);
void cspl_comment_suspense_cleanup(void);
void cspl_comment_suspense_clear(void);

cspl_comment *cspl_comment_suspense_pending(void);
void cspl_comment_suspense_suspend(cspl_comment *c);

#endif // CSPL_COMMENT_SUSPENSE_H
