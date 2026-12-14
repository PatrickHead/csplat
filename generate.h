#ifndef CSPL_GENERATE_H
#define CSPL_GENERATE_H

#include "project.h"
#include "gen-declaration-enum.h"
#include "gen-declaration-union.h"
#include "gen-declaration-struct.h"
#include "gen-declaration.h"
#include "gen-vector.h"
#include "gen-list.h"
#include "gen-avl.h"
#include "gen-xml.h"
#include "gen-json.h"
#include "gen-dump.h"
#include "gen-tests.h"
#include "gen-makefile.h"

bool cspl_generate(cspl_project *proj);
bool cspl_generate_output_directory(cspl_project *proj);

#endif // CSPL_GENERATE_H
