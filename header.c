#include "header.h"

void csplat_header_emit_guard_start(FILE *f, const char *guard_name)
{
  if (!f || !guard_name) goto exit;

  fprintf(f, "#ifndef %s\n", guard_name);
  fprintf(f, "#define %s\n", guard_name);
  fputc('\n', f);

exit:
  return;
}

void csplat_header_emit_guard_end(FILE *f, const char *guard_name)
{
  if (!f || !guard_name) goto exit;

  fprintf(f, "#endif // %s\n", guard_name);

exit:
  return;
}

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

