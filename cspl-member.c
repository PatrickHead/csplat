#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#warning add internal annotation

#include "cspl-strapp.h"
#include "cspl-member.h"

cspl_member *cspl_member_new(void)
{
  cspl_member *m = NULL;

  m = malloc(sizeof(cspl_member));
  if (m) memset(m, 0, sizeof(cspl_member));

  return m;
}

cspl_member *cspl_member_dup(cspl_member *m)
{
  cspl_member *new_m = NULL;

  if (!m) goto exit;

  new_m = cspl_member_new();
  if (!new_m) goto exit;

  if (m->type_name) new_m->type_name = strdup(m->type_name);
  if (m->name) new_m->name = strdup(m->name);
  new_m->source = m->source;
  new_m->n_pointers = m->n_pointers;
  new_m->arrays = cspl_arrays_dup(m->arrays);
  new_m->comment = cspl_comment_dup(m->comment);
  new_m->has_stdbool = m->has_stdbool;
  new_m->has_stdint = m->has_stdint;
  
exit:
  return new_m;
}

void cspl_member_free(cspl_member *m)
{
  if (!m) goto exit;

  if (m->type_name) free(m->type_name);
  if (m->name) free(m->name);
  if (m->arrays) cspl_arrays_free(m->arrays);
  if (m->comment) cspl_comment_free(m->comment);
  free(m);

exit:
  return;
}

char *cspl_member_variable_decl(cspl_member *m)
{
  char *decl = NULL;
  char *ptr_str = NULL;
  char *arr_str = NULL;
  char num_str[25];
  int i;

  if (!m) goto exit;

  memset(num_str, 0, 25);

  if (m->arrays && m->arrays->n)
  {
    for (i = 0; i < m->arrays->n; i++)
    {
      arr_str = cspl_strapp(arr_str, "[");
      sprintf(num_str, "%d", m->arrays->array[i]->size);
      arr_str = cspl_strapp(arr_str, num_str);
      arr_str = cspl_strapp(arr_str, "]");
    }
  }

  if (m->n_pointers)
  {
    for (i = 0; i < m->n_pointers; i++)
      ptr_str = cspl_strapp(ptr_str, "*");
  }

  decl = cspl_strapp(decl, ptr_str);
  decl = cspl_strapp(decl, m->name);
  if (arr_str) decl = cspl_strapp(decl, arr_str);

exit:
  if (ptr_str) free(ptr_str);
  if (arr_str) free(arr_str);

  return decl;
}

char *cspl_member_parameter_decl(cspl_member *m)
{
  char *decl = NULL;
  char *ptr_str = NULL;
  char *arr_str = NULL;
  char num_str[25];
  int i;

  if (!m) goto exit;

  memset(num_str, 0, 25);

  if (m->arrays && m->arrays->n)
  {
    for (i = 1; i < m->arrays->n; i++)
    {
      arr_str = cspl_strapp(arr_str, "[");
      sprintf(num_str, "%d", m->arrays->array[i]->size);
      arr_str = cspl_strapp(arr_str, num_str);
      arr_str = cspl_strapp(arr_str, "]");
    }
  }

  if (m->n_pointers)
  {
    for (i = 0; i < m->n_pointers; i++)
      ptr_str = cspl_strapp(ptr_str, "*");
  }

  if (m->source == cspl_source_type_project)
  {
    decl = cspl_strapp(decl, ptr_str);
    decl = cspl_strapp(decl, m->name);
  }
  else
  {
    if (m->arrays && m->arrays->n)
    {
      if (arr_str)
      {
        decl = cspl_strapp(decl, ptr_str);
        decl = cspl_strapp(decl, "*");
        decl = cspl_strapp(decl, m->name);
        decl = cspl_strapp(decl, arr_str);
      }
      else
      {
        decl = cspl_strapp(decl, "*");
        decl = cspl_strapp(decl, m->name);
      }
    }
    else
    {
      decl = cspl_strapp(decl, ptr_str);
      decl = cspl_strapp(decl, m->name);
    }
  }

exit:
  if (ptr_str) free(ptr_str);
  if (arr_str) free(arr_str);

  return decl;
}

char *cspl_member_anonymous_parameter_decl(cspl_member *m)
{
  char *decl = NULL;
  char *ptr_str = NULL;
  char *arr_str = NULL;
  char num_str[25];
  int i;

  if (!m) goto exit;

  memset(num_str, 0, 25);

  if (m->arrays && m->arrays->n)
  {
    for (i = 1; i < m->arrays->n; i++)
    {
      arr_str = cspl_strapp(arr_str, "[");
      sprintf(num_str, "%d", m->arrays->array[i]->size);
      arr_str = cspl_strapp(arr_str, num_str);
      arr_str = cspl_strapp(arr_str, "]");
    }
  }

  if (m->n_pointers)
  {
    for (i = 0; i < m->n_pointers; i++)
      ptr_str = cspl_strapp(ptr_str, "*");
  }

  if (m->source == cspl_source_type_project)
    decl = cspl_strapp(decl, ptr_str);
  else
  {
    if (m->arrays && m->arrays->n)
    {
      if (arr_str)
      {
        decl = cspl_strapp(decl, ptr_str);
        decl = cspl_strapp(decl, "(*)");
        decl = cspl_strapp(decl, arr_str);
      }
      else
        decl = cspl_strapp(decl, "*");
    }
    else
      decl = cspl_strapp(decl, ptr_str);
  }

exit:
  if (ptr_str) free(ptr_str);
  if (arr_str) free(arr_str);

  return decl;
}

