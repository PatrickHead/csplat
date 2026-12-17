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
 *  @file comment-suspense.h
 *
 *  @brief functions to handle list of comments accumulated ("suspended") for
 *         next emitted comment section
 */

#warning add internal annotation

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

