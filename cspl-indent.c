#include <stdio.h>

#include "cspl-indent.h"

#define INDENT_SPACES 2

void cspl_indent(unsigned int indent)
{
  int i;

  for (i = 0; i < indent * INDENT_SPACES; i++) putchar(' ');
}

