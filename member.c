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
 *  @file member.c
 *
 *  @brief struct and functions to manage members of a struct or union
 *         declaration
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "strapp.h"
#include "member.h"

  /**
   *  @brief  creates an instance of @a cspl_member struct
   *
   *  @par Parameters
   *         None.
   *
   *  @return pointer to @a cspl_member struct
   */

csplat_member *csplat_member_new(void)
{
  csplat_member *m = NULL;

  m = malloc(sizeof(csplat_member));
  if (m) memset(m, 0, sizeof(csplat_member));

  return m;
}

  /**
   *  @brief  creates an instance of @a cspl_member struct
   *
   *  @param m - pointer to @a cspl_member struct
   *
   *  @return pointer to @a cspl_member struct
   */

csplat_member *csplat_member_dup(csplat_member *m)
{
  csplat_member *new_m = NULL;

  if (!m) goto exit;

  new_m = csplat_member_new();
  if (!new_m) goto exit;

  if (m->type_name) new_m->type_name = strdup(m->type_name);
  if (m->name) new_m->name = strdup(m->name);
  new_m->source = m->source;
  new_m->n_pointers = m->n_pointers;
  new_m->arrays = csplat_arrays_dup(m->arrays);
  new_m->comment = csplat_comment_dup(m->comment);
  new_m->has_stdbool = m->has_stdbool;
  new_m->has_stdint = m->has_stdint;
  
exit:
  return new_m;
}

  /**
   *  @brief  frees all memory allocated to @p m
   *
   *  @param m - pointer to @a cspl_member struct
   *
   *  @par Returns
   *         Nothing.
   */

void csplat_member_free(csplat_member *m)
{
  if (!m) goto exit;

  if (m->type_name) free(m->type_name);
  if (m->name) free(m->name);
  if (m->arrays) csplat_arrays_free(m->arrays);
  if (m->comment) csplat_comment_free(m->comment);
  free(m);

exit:
  return;
}

  /**
   *  @brief  returns well formed variable declaration based on type declaration
   *          in @p m
   *
   *  @param m - pointer to @a cspl_member struct
   *
   *  @return string containing variable declaration
   */

char *csplat_member_variable_decl(csplat_member *m)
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
      arr_str = csplat_strapp(arr_str, "[");
      sprintf(num_str, "%d", m->arrays->array[i]->size);
      arr_str = csplat_strapp(arr_str, num_str);
      arr_str = csplat_strapp(arr_str, "]");
    }
  }

  if (m->n_pointers)
  {
    for (i = 0; i < m->n_pointers; i++)
      ptr_str = csplat_strapp(ptr_str, "*");
  }

  decl = csplat_strapp(decl, ptr_str);
  decl = csplat_strapp(decl, m->name);
  if (arr_str) decl = csplat_strapp(decl, arr_str);

exit:
  if (ptr_str) free(ptr_str);
  if (arr_str) free(arr_str);

  return decl;
}

  /**
   *  @brief  returns well formed function parameter based on type declaration
   *          in @p m
   *
   *  @param m - pointer to @a cspl_member struct
   *
   *  @return string containing function parameter
   */

char *csplat_member_parameter_decl(csplat_member *m)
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
      arr_str = csplat_strapp(arr_str, "[");
      sprintf(num_str, "%d", m->arrays->array[i]->size);
      arr_str = csplat_strapp(arr_str, num_str);
      arr_str = csplat_strapp(arr_str, "]");
    }
  }

  if (m->n_pointers)
  {
    for (i = 0; i < m->n_pointers; i++)
      ptr_str = csplat_strapp(ptr_str, "*");
  }

  if (m->source == csplat_source_type_project)
  {
    decl = csplat_strapp(decl, ptr_str);
    decl = csplat_strapp(decl, m->name);
  }
  else
  {
    if (m->arrays && m->arrays->n)
    {
      if (arr_str)
      {
        decl = csplat_strapp(decl, ptr_str);
        decl = csplat_strapp(decl, "*");
        decl = csplat_strapp(decl, m->name);
        decl = csplat_strapp(decl, arr_str);
      }
      else
      {
        decl = csplat_strapp(decl, "*");
        decl = csplat_strapp(decl, m->name);
      }
    }
    else
    {
      decl = csplat_strapp(decl, ptr_str);
      decl = csplat_strapp(decl, m->name);
    }
  }

exit:
  if (ptr_str) free(ptr_str);
  if (arr_str) free(arr_str);

  return decl;
}

  /**
   *  @brief  returns well formed anonymous function parameter based on type
   *          declaration in @p m
   *
   *  NOTE:  This is useful for generated function declarations that have
   *         multi-level arrays as parameter, and need the first level to
   *         look like '(*)'
   *
   *  @param m - pointer to @a cspl_member struct
   *
   *  @return string containing function parameter
   */

char *csplat_member_anonymous_parameter_decl(csplat_member *m)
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
      arr_str = csplat_strapp(arr_str, "[");
      sprintf(num_str, "%d", m->arrays->array[i]->size);
      arr_str = csplat_strapp(arr_str, num_str);
      arr_str = csplat_strapp(arr_str, "]");
    }
  }

  if (m->n_pointers)
  {
    for (i = 0; i < m->n_pointers; i++)
      ptr_str = csplat_strapp(ptr_str, "*");
  }

  if (m->source == csplat_source_type_project)
    decl = csplat_strapp(decl, ptr_str);
  else
  {
    if (m->arrays && m->arrays->n)
    {
      if (arr_str)
      {
        decl = csplat_strapp(decl, ptr_str);
        decl = csplat_strapp(decl, "(*)");
        decl = csplat_strapp(decl, arr_str);
      }
      else
        decl = csplat_strapp(decl, "*");
    }
    else
      decl = csplat_strapp(decl, ptr_str);
  }

exit:
  if (ptr_str) free(ptr_str);
  if (arr_str) free(arr_str);

  return decl;
}

