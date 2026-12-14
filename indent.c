#include <stdio.h>

#include "indent.h"

#define INDENT_SPACES 2

void csplat_indent(unsigned int indent)
{
  int i;

  for (i = 0; i < indent * INDENT_SPACES; i++) putchar(' ');
}

