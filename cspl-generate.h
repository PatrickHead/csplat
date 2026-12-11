#ifndef CSPL_GENERATE_H
#define CSPL_GENERATE_H

#include "cspl-project.h"
#include "cspl-gen-declaration-enum.h"
#include "cspl-gen-declaration-union.h"
#include "cspl-gen-declaration-struct.h"
#include "cspl-gen-declaration.h"
#include "cspl-gen-vector.h"
#include "cspl-gen-list.h"
#include "cspl-gen-avl.h"
#include "cspl-gen-xml.h"
#include "cspl-gen-json.h"
#include "cspl-gen-dump.h"
#include "cspl-gen-tests.h"
#include "cspl-gen-makefile.h"

bool cspl_generate(cspl_project *proj);
bool cspl_generate_output_directory(cspl_project *proj);

#endif // CSPL_GENERATE_H
