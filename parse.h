#ifndef CSPL_PARSE_H
#define CSPL_PARSE_H

#include "source-type.h"
#include "include-type.h"
#include "declaration-type.h"
#include "include-directories.h"
#include "file.h"
#include "files.h"
#include "include.h"
#include "includes.h"
#include "enumeration.h"
#include "enumerations.h"
#include "enum.h"
#include "array.h"
#include "arrays.h"
#include "member.h"
#include "members.h"
#include "union.h"
#include "struct.h"
#include "declaration.h"
#include "declarations.h"
#include "project.h"
#include "strapp.h"
#include "comment-suspense.h"

bool csplat_parse_files(csplat_project *proj, int n_files, char **files);
bool csplat_parse_file(csplat_project *proj, char *file_name);
bool csplat_parse_buffer(csplat_project *proj, char *file_name, char *s);

#endif // CSPL_PARSE_H
