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

bool cspl_parse_files(cspl_project *proj, int n_files, char **files);
bool cspl_parse_file(cspl_project *proj, char *file_name);
bool cspl_parse_buffer(cspl_project *proj, char *file_name, char *s);

#endif // CSPL_PARSE_H
