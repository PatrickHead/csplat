#ifndef CSPL_PARSE_H
#define CSPL_PARSE_H

#include "cspl-source-type.h"
#include "cspl-include-type.h"
#include "cspl-declaration-type.h"
#include "cspl-include-directories.h"
#include "cspl-file.h"
#include "cspl-files.h"
#include "cspl-include.h"
#include "cspl-includes.h"
#include "cspl-enumeration.h"
#include "cspl-enumerations.h"
#include "cspl-enum.h"
#include "cspl-array.h"
#include "cspl-arrays.h"
#include "cspl-member.h"
#include "cspl-members.h"
#include "cspl-union.h"
#include "cspl-struct.h"
#include "cspl-declaration.h"
#include "cspl-declarations.h"
#include "cspl-project.h"
#include "cspl-strapp.h"
#include "cspl-comment-suspense.h"

bool cspl_parse_files(cspl_project *proj, int n_files, char **files);
bool cspl_parse_file(cspl_project *proj, char *file_name);
bool cspl_parse_buffer(cspl_project *proj, char *file_name, char *s);

#endif // CSPL_PARSE_H
