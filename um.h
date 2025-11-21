/**************************************************************
 *
 *                     um.h
 *
 *     Assignment: UM
 *     Authors:    Carter Ng-Yu, Flora Xu
 *     Date:       11/17/2025
 *
 *     Purpose:    Header file for the um module. Declared the
 *                 runUM function, which is used by um module's
 *                 client to pass in a um file and run the
 *                 Universal Machine.
 *
 **************************************************************/

#ifndef UM_INCLUDED
#define UM_INCLUDED

#include <stdlib.h>
#include <stdio.h>
#include "instruction.h"
#include "seg_mem.h"
#include "bitpack.h"
#include <inttypes.h>
#include <stdint.h>
#include <sys/stat.h>

void runUM(FILE *inFile, char *fileName);

#undef typedef
#endif