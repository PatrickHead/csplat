#ifndef CSPL_GENERATE_H
#define CSPL_GENERATE_H

#include "project.h"
#include "gen-decl-enum.h"
#include "gen-decl-union.h"
#include "gen-decl-struct.h"
#include "gen-decl.h"
#include "gen-vector.h"
#include "gen-list.h"
#include "gen-avl.h"
#include "gen-xml.h"
#include "gen-json.h"
#include "gen-dump.h"
#include "gen-tests.h"
#include "gen-makefile.h"

bool csplat_generate(csplat_project *proj);
bool csplat_generate_output_directory(csplat_project *proj);

#endif // CSPL_GENERATE_H
