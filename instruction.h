/**************************************************************
 *
 *                     instruction.h
 *
 *     Assignment: UM
 *     Authors:    Carter Ng-Yu, Flora Xu
 *     Date:       11/17/2025
 *
 *     Purpose:    Header file for instruction module. Declares
 *                 all instruction functions that corresponds to
 *                 operations in the UM, and is called by um
 *                 module in fetch-execution cycle.
 *
 **************************************************************/

#ifndef INSTRUCTION_INCLUDED
#define INSTRUCTION_INCLUDED

#include <stdio.h>
#include <stdint.h>
#include "seg_mem.h"
#include "assert.h"

/* Typdefing pointers to uint32_ts as umRegisters for clarity */
typedef uint32_t *umRegister;

void conditionalMove(umRegister regA, umRegister regB, umRegister regC);
void segmentedLoad(SegMem_p segMem, umRegister regA, umRegister regB, 
                   umRegister regC);
void segmentedStore(SegMem_p segMem, umRegister regA, umRegister regB, 
                    umRegister regC);
void addition(umRegister regA, umRegister regB, umRegister regC);
void multiplication(umRegister regA, umRegister regB, umRegister regC);
void division(umRegister regA, umRegister regB, umRegister regC);
void bitwiseNAND(umRegister regA, umRegister regB, umRegister regC);
void mapSegment(SegMem_p segMem, umRegister regB, umRegister regC);
void unmapSegment(SegMem_p segMem, umRegister regC);
void output(umRegister regC);
void input(umRegister regC);
void loadProgram(uint32_t *programCounter, umRegister regB, umRegister regC, 
                 SegMem_p segMem);
void loadValue(umRegister regA, uint32_t value);

#endif