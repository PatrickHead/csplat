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
 *  @file header.c
 *
 *  @brief functions to assist in generating header files
 */

#include "header.h"

  /**
   *  @brief  emits starting header guard
   *
   *  @param f - pointer to open @a FILE
   *  @param guard_name - macro name of header guard
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_header_emit_guard_start(FILE *f, const char *guard_name)
{
  if (!f || !guard_name) goto exit;

  fprintf(f, "#ifndef %s\n", guard_name);
  fprintf(f, "#define %s\n", guard_name);
  fputc('\n', f);

exit:
  return;
}

  /**
   *  @brief  emits end of header guard
   *
   *  @param f - pointer to open @a FILE
   *  @param guard_name - macro name of header guard
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_header_emit_guard_end(FILE *f, const char *guard_name)
{
  if (!f || !guard_name) goto exit;

  fprintf(f, "#endif // %s\n", guard_name);

exit:
  return;
}

  /**
   *  @brief  emits starting C++ compability directives
   *
   *  @param f - pointer to open @a FILE
   *  @param guard_name - macro name of header guard
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_header_emit_cpp_compat_start(FILE *f, csplat_project *p)
{
  csplat_options *opts;

  if (!f || !p) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  if (csplat_options_get_cpp_compatible(opts))
  {
    fprintf(f, "#ifdef __cplusplus\n");
    fprintf(f, "extern \"C\" {\n");
    fprintf(f, "#endif\n");
    fprintf(f, "\n");
  }

exit:
  return;
}

  /**
   *  @brief  emits end of C++ compability directives
   *
   *  @param f - pointer to open @a FILE
   *  @param guard_name - macro name of header guard
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_header_emit_cpp_compat_end(FILE *f, csplat_project *p)
{
  csplat_options *opts;

  if (!f || !p) goto exit;

  opts = p->options;
  if (!opts) goto exit;

  if (csplat_options_get_cpp_compatible(opts))
  {
    fprintf(f, "#ifdef __cplusplus\n");
    fprintf(f, "}\n");
    fprintf(f, "#endif\n");
    fprintf(f, "\n");
  }

exit:
  return;
}

