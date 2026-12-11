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

Assuming you have a file named <i>example-def.h</i> in your current working directory with the following contents:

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
EXAMPLE.H goes here
```

and <i>example.c</i> containing:

```C
EXAMPLE.C goes here
```

[Back to Table of Contents](#TOC)

<a id="known-issues-and-limitations"></a>
## Known issues and limitations

As of 01/14/2025, this application is currently in beta testing and may contain bugs that make it not useful for production purposes.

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

