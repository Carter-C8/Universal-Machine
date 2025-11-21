/**************************************************************
 *
 *                     seg_mem.h
 *
 *     Assignment: UM
 *     Authors:    Carter Ng-Yu, Flora Xu
 *     Date:       11/17/2025
 *
 *     Purpose:    Header file for the seg_mem module. Declares
 *                 functions that clients can used to create
 *                 a new instance of and free the segmented
 *                 memory, and helper functions for instruction
 *                 functions to use whenever the UM needs to
 *                 interact with the segmented memory.
 *
 **************************************************************/

#ifndef SEG_MEM_INCLUDED
#define SEG_MEM_INCLUDED
#include "seq.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

struct SegMem;
typedef struct SegMem *SegMem_p;

extern SegMem_p newSegMem(int numseg, int segLength);
extern void freeSegMem(SegMem_p segMem);
extern void mapSegHelper(SegMem_p segMem, uint32_t *seg_i, uint32_t segLength);
extern void unmapSegHelper(SegMem_p segMem, uint32_t identifier);
extern uint32_t get(SegMem_p segMem, uint32_t segi, uint32_t offset);
extern void put(SegMem_p segMem, uint32_t segi, uint32_t offset, 
                uint32_t value);
extern void replace(SegMem_p segMem, uint32_t segi);
extern Seq_T getSeg0(SegMem_p segMem);

#endif