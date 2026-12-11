# csplat - C enum, struct and union code generator

<b>csplat</b>, an application which transform C enum, struct and union declarations into code modules

<a id="TOC"></a>
## Table of contents

* [Introduction](#introduction)
* [Installation](#installation)
* [Usage](#usage)
* [Example](#example)
* [Issues and Limitations](#known-issues-and-limitations)
* [Getting Help](#getting-help)
* [License](#license)

<a id="introduction"></a>
## Introduction

This software package contains an application that can generate boiler plate code to create, duplicate, free and manage the contents of the enums, structs or unions as recorded in the XML file.

The code generating application is named <b>csplat</b>.

[Back to Table of Contents](#TOC)

<a id="installation"></a>
## Installation

A reasonably modern version of GNU Autotools should be installed before installing <b>csplat</b> from the source files.   If you have installed <b>csplat</b> from a ready made DPKG package, then the rest of these installation instructions do not apply.  At the time of writing this document, Autotools version 2.71 were used.

To compile the source code, the standard Debian build essentials packages are required.

This package requires that the xml development library is installed.  The xml library package should be found at the same location as you found this package.

If you want to create the Doxygen API documentation, then of course Doxygen and friends need to installed.

If you have obtained the <b>csplat</b> source code from a GIT repository, then execute the `autoreconf` program while in the directory that the <b>csplat</b> GIT clone is located.

For both GIT clones and GNU Package tarballs, run the usual `./configure` followed by `make`.

To install the built `csplat` utility and GCC plugin, run `sudo make install`.

#### Summary Steps:
1. git clone <i><u>https://github.com/PatrickHead/csplat.git</u></i>
2. autoreconfigure
3. make  
4. sudo make install

The <b>csplat</b> application will be installed in <i>/usr/local/bin</i>.  

The code documentation will be installed in <i>/usr/local/share/doc/csplat/html</i>.

[Back to Table of Contents](#TOC)

<a id="usage"></a>
## Usage

NOTE:  This is not current as of 12/11/2026
    usage:

      csplat [-a <annotation>] [-b <base name>] [-l <license type>] [-m]
                [-M <makefile options>] [-r] [-g <generator options>]
                <input file>

      csplat -h

    where:

      <annotation> is of:
        none
        text
        doxygen

      <base name> is base name of project output files including directory path

      <license type> is one of:
        none
        gplv3
        lgplv3
        usalgplv3
        publicdomain

      <makefile options> is a comma separated list of:
        CC=<c compiler>
        COPTS=<compiler options>
        INSTALL_DIR=<base directory for installation>

      <generator options> is a comma separated list of:
        array - generate code for a dynamic array handler
        list - generate code for a doubly linked list handler
        avl - generate code for an AVL (balanced b-tree) handler

      <input file> is name of XML file containing C declarations

      -m = generate a makefile

      -r = generate a README.md file

      -h = this help display

[Back to Table of Contents](#TOC)

<a id="example"></a>
## Example

Assuming you have a file named <i>example.decl</i> in your current working directory with the following contents:

```C
struct person
{
  unsigned int id;
  char *first_name;
  char *middle_name_or_initial;
  char *last_name;
};
```

If you run the following command:

<b>csplat COMMAND goes here</b>

will produce two files;

<i>example.h</i> containing:

```C
#ifndef EXAMPLE_PERSON_H
#define EXAMPLE_PERSON_H

typedef struct example_person example_person;

struct example_person
{
  unsigned int id;
  char *first_name;
  char *middle_name_or_initial;
  char *last_name;
};

  /*
   *  basic maintenance functions
   */

example_person *example_person_new(void);
example_person *example_person_dup(example_person *st);
void example_person_free(example_person *st);

  /*
   *  getters and setters for structure members
   */

unsigned int example_person_get_id(example_person *st);
void example_person_set_id(example_person *st, unsigned int id);

char *example_person_get_first_name(example_person *st);
void example_person_set_first_name(example_person *st, char *first_name);

char *example_person_get_middle_name_or_initial(example_person *st);
void example_person_set_middle_name_or_initial(example_person *st, char *middle_name_or_initial);

char *example_person_get_last_name(example_person *st);
void example_person_set_last_name(example_person *st, char *last_name);

void example_person_register_new_callback(void (*cb)(example_person *st));
void example_person_register_dup_callback(void (*cb)(example_person *st));
void example_person_register_free_callback(void (*cb)(example_person *st));
void example_person_register_set_id_callback(void (*cb)(example_person *st, unsigned int id));
void example_person_register_set_first_name_callback(void (*cb)(example_person *st, char *first_name));
void example_person_register_set_middle_name_or_initial_callback(void (*cb)(example_person *st, char *middle_name_or_initial));
void example_person_register_set_last_name_callback(void (*cb)(example_person *st, char *last_name));

#endif // EXAMPLE_PERSON_H
```

and <i>example.c</i> containing:

```C
#include <stdlib.h>
#include <string.h>

#include "example-person.h"

  /*
   *  globals
   */

void (*example_person_new_cb)(example_person *st) = NULL;
void (*example_person_dup_cb)(example_person *st) = NULL;
void (*example_person_free_cb)(example_person *st) = NULL;
void (*example_person_set_id_cb)(example_person *st, unsigned int id);
void (*example_person_set_first_name_cb)(example_person *st, char *first_name);
void (*example_person_set_middle_name_or_initial_cb)(example_person *st, char *middle_name_or_initial);
void (*example_person_set_last_name_cb)(example_person *st, char *last_name);

example_person *example_person_new(void)
{
  example_person *st;

  st = malloc(sizeof(example_person));
  if (st) memset(st, 0, sizeof(example_person));

  if (example_person_new_cb) example_person_new_cb(st);

  return st;
}

example_person *example_person_dup(example_person *st)
{
  example_person *n_st = NULL;
  int i;

  if (!st) goto exit;

  n_st = example_person_new();
  if (!n_st) goto exit;

  memcpy(n_st, st, sizeof(example_person));

  n_st->id = st->id;
  if (st->first_name) n_st->first_name = strdup(st->first_name);
  if (st->middle_name_or_initial) n_st->middle_name_or_initial = strdup(st->middle_name_or_initial);
  if (st->last_name) n_st->last_name = strdup(st->last_name);

exit:
  return n_st;
}

void example_person_free(example_person *st)
{
  int i;

  if (!st) return;

  if (example_person_free_cb) example_person_free_cb(st);

  free(st);
}

unsigned int example_person_get_id(example_person *st)
{
  return st->id;
}

void example_person_set_id(example_person *st, unsigned int id)
{
  if (!st) return;

  if (example_person_set_id_cb)
    example_person_set_id_cb(st, id);
  else
    st->id = id;
}

char *example_person_get_first_name(example_person *st)
{
  return st ? (char *)st->first_name : NULL;
}

void example_person_set_first_name(example_person *st, char *first_name)
{
  if (!st) return;

  if (example_person_set_first_name_cb)
    example_person_set_first_name_cb(st, first_name);
  else
  {
    if (st->first_name) free(st->first_name);
    st->first_name = NULL;
    if (first_name) st->first_name = strdup(first_name);
  }
}

char *example_person_get_middle_name_or_initial(example_person *st)
{
  return st ? (char *)st->middle_name_or_initial : NULL;
}

void example_person_set_middle_name_or_initial(example_person *st, char *middle_name_or_initial)
{
  if (!st) return;

  if (example_person_set_middle_name_or_initial_cb)
    example_person_set_middle_name_or_initial_cb(st, middle_name_or_initial);
  else
  {
    if (st->middle_name_or_initial) free(st->middle_name_or_initial);
    st->middle_name_or_initial = NULL;
    if (middle_name_or_initial) st->middle_name_or_initial = strdup(middle_name_or_initial);
  }
}

char *example_person_get_last_name(example_person *st)
{
  return st ? (char *)st->last_name : NULL;
}

void example_person_set_last_name(example_person *st, char *last_name)
{
  if (!st) return;

  if (example_person_set_last_name_cb)
    example_person_set_last_name_cb(st, last_name);
  else
  {
    if (st->last_name) free(st->last_name);
    st->last_name = NULL;
    if (last_name) st->last_name = strdup(last_name);
  }
}

void example_person_register_new_callback(void (*cb)(example_person *st))
{
  example_person_new_cb = cb;
}

void example_person_register_dup_callback(void (*cb)(example_person *st))
{
  example_person_dup_cb = cb;
}

void example_person_register_free_callback(void (*cb)(example_person *st))
{
  example_person_free_cb = cb;
}

void example_person_register_set_id_callback(void (*cb)(example_person *st, unsigned int id))
{
  example_person_set_id_cb = cb;
}

void example_person_register_set_first_name_callback(void (*cb)(example_person *st, char *first_name))
{
  example_person_set_first_name_cb = cb;
}

void example_person_register_set_middle_name_or_initial_callback(void (*cb)(example_person *st, char *middle_name_or_initial))
{
  example_person_set_middle_name_or_initial_cb = cb;
}

void example_person_register_set_last_name_callback(void (*cb)(example_person *st, char *last_name))
{
  example_person_set_last_name_cb = cb;
}

```

[Back to Table of Contents](#TOC)

<a id="known-issues-and-limitations"></a>
## Known issues and limitations

As of 12/11/2026, this application is currently in beta testing and may contain bugs that make it not useful for production purposes.

[Back to Table of Contents](#TOC)

<a id="getting-help"></a>
## Getting help

If you encounter any bugs or require additional help, contact [Patrick Head](mailto:patrickhead@gmail.com)

[Back to Table of Contents](#TOC)

<a id="license"></a>
## License

This program is free software: you can redistribute it and/or modify it
under the terms of the GNU General Public License as published by the
Free Software Foundation, either version 3 of the License, or (at your
option) any later version.

This program is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License
for more details.

You should have received a copy of the GNU General Public License
along with this program. If not, see <https://www.gnu.org/licenses/>.

_This_ README file is itself distributed under the terms of the [Creative Commons 1.0 Universal license (CC0)](https://creativecommons.org/publicdomain/zero/1.0/).

[Back to Table of Contents](#TOC)

