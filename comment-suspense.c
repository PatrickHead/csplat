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
 *
 *  A suspended comment is a global buffer used to accumulate parsed comments
 *  into a single comment for use later.
 */

#include <stddef.h>

#include "comment-suspense.h"

static csplat_comment *pending = NULL;  /**<  GLOBAL: holds cumulative comment */

  /**
   *  @brief  initialized comment suspense module, must be called before other
   *          functions are called
   *
   *  @par Parameters
   *         None.
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_comment_suspense_init(void) { csplat_comment_suspense_clear(); }

  /**
   *  @brief  cleanup comment suspense module, should be called when suspended
   *          comments are no longer tracked
   *
   *  @par Parameters
   *         None.
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_comment_suspense_cleanup(void) { csplat_comment_suspense_clear(); }

  /**
   *  @brief  clears and resets the global suspended comment
   *
   *  @par Parameters
   *         None.
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_comment_suspense_clear(void)
{
  if (pending) csplat_comment_free(pending);
  pending = NULL;
}

  /**
   *  @brief  returns the currently pending comment, if any
   *
   *  @par Parameters
   *         None.
   *
   *  @return pointer to @a csplat_comment struct
   */

csplat_comment *csplat_comment_suspense_pending(void) { return pending; }

  /**
   *  @brief  sets suspended comment
   *
   *          NOTE:  this replaces any existing pending comment in its entirety
   *
   *  @param c - pointer to @a csplat_comment struct
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_comment_suspense_suspend(csplat_comment *c)
{
  if (pending) csplat_comment_free(pending);
  pending = c;
}

