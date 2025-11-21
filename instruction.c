/**************************************************************
 *
 *                     instruction.c
 *
 *     Assignment: UM
 *     Authors:    Carter Ng-Yu, Flora Xu
 *     Date:       11/17/2025
 *
 *     Purpose:    Implementation for instruction module. Defines
 *                 all instruction functions that executes on
 *                 their passed-in registers, values, and/ or
 *                 segmented memory.
 *
 **************************************************************/

#include "instruction.h"

/********** conditionalMove ********
* If register C is greater than 0, set the value in register A to equal the
* value in register B
*
* Parameters:
*      umRegister regA:         A pointer to a uint32_t which represents 
*                               register A
*      umRegister regB:         A pointer to a uint32_t which represents 
*                               register B
*      umRegister regC:         A pointer to a uint32_t which represents 
*                               register C
*
* Return:
*       nothing.
*
* Expects:
*       umRegisters to point to a valid register
*
* Notes:
*       May CRE if any umRegisters point to NULL
*
************************/
void conditionalMove(umRegister regA, umRegister regB, umRegister regC)
{
        assert(regA != NULL && regB != NULL && regC != NULL);
        if (*regC > 0) {
                *regA = *regB;
        }
}

/********** segmentedLoad ********
* Load the value from segmented memory at segment *regB offset *regC to regA.
*
* Parameters:
*      SegMem_p segMem:         A struct SegMem pointer to the Segmented Memory
*                               that's being loaded from
*      umRegister regA:         A pointer to a uint32_t which represents 
*                               register A
*      umRegister regB:         A pointer to a uint32_t which represents 
*                               register B
*      umRegister regC:         A pointer to a uint32_t which represents 
*                               register C
*
* Return:
*       nothing.
*
* Expects:
*       umRegisters to point to a valid register, SegMem_p point to a valid
*       segmented memory
*
* Notes:
*       May CRE if any umRegisters point to NULL
*
************************/
void segmentedLoad(SegMem_p segMem, umRegister regA, umRegister regB, 
                   umRegister regC)
{
        *regA = get(segMem, *regB, *regC);
}

/********** segmentedStore ********
* Store the value in regC to segmented memory at segment *regA offset *regB.
*
* Parameters:
*      SegMem_p segMem:         A struct SegMem pointer to the Segmented Memory
*                               that's being stored to
*      umRegister regA:         A pointer to a uint32_t which represents 
*                               register A
*      umRegister regB:         A pointer to a uint32_t which represents 
*                               register B
*      umRegister regC:         A pointer to a uint32_t which represents 
*                               register C
*
* Return:
*       nothing.
*
* Expects:
*       umRegisters to point to a valid register, SegMem_p point to a valid
*       segmented memory
*
* Notes:
*       May CRE if any umRegisters point to NULL
*
************************/
void segmentedStore(SegMem_p segMem, umRegister regA, umRegister regB, 
                    umRegister regC)
{
        put(segMem, *regA, *regB, *regC);
}

/********** addition ********
* store the sum of *regB add *regC mod 2^32 in regA
*
* Parameters:
*      umRegister regA:         A pointer to a uint32_t which represents 
*                               register A
*      umRegister regB:         A pointer to a uint32_t which represents 
*                               register B
*      umRegister regC:         A pointer to a uint32_t which represents 
*                               register C
*
* Return:
*       nothing.
*
* Expects:
*       umRegisters to point to a valid register
*
* Notes:
*       May CRE if any umRegisters point to NULL
*
************************/
void addition(umRegister regA, umRegister regB, umRegister regC)
{
        *regA = (*regB + *regC);
}

/********** multiplication ********
* store the product of *regB multiply *regC mod 2^32 in regA
*
* Parameters:
*      umRegister regA:         A pointer to a uint32_t which represents 
*                               register A
*      umRegister regB:         A pointer to a uint32_t which represents 
*                               register B
*      umRegister regC:         A pointer to a uint32_t which represents 
*                               register C
*
* Return:
*       nothing.
*
* Expects:
*       umRegisters to point to a valid register
*
* Notes:
*       May CRE if any umRegisters point to NULL
*
************************/
void multiplication(umRegister regA, umRegister regB, umRegister regC)
{
        *regA = (*regB * *regC);
}

/********** division ********
* store the result of *regB divide *regC round down to closest integer in regA
*
* Parameters:
*      umRegister regA:         A pointer to a uint32_t which represents 
*                               register A
*      umRegister regB:         A pointer to a uint32_t which represents 
*                               register B
*      umRegister regC:         A pointer to a uint32_t which represents 
*                               register C
*
* Return:
*       nothing.
*
* Expects:
*       umRegisters to point to a valid register
*
* Notes:
*       May CRE if any umRegisters point to NULL
*
************************/
void division(umRegister regA, umRegister regB, umRegister regC)
{
        *regA = *regB / *regC;
}

/********** bitwiseNAND ********
* store the result of not (*regB bitwiseAND *regC) in regA
*
* Parameters:
*      umRegister regA:         A pointer to a uint32_t which represents 
*                               register A
*      umRegister regB:         A pointer to a uint32_t which represents 
*                               register B
*      umRegister regC:         A pointer to a uint32_t which represents 
*                               register C
*
* Return:
*       nothing.
*
* Expects:
*       umRegisters to point to a valid register
*
* Notes:
*       May CRE if any umRegisters point to NULL
*
************************/
void bitwiseNAND(umRegister regA, umRegister regB, umRegister regC)
{
        *regA = ~(*regB & *regC);
}

/********** mapSegment ********
* Map a segment of length *regB and store the segment identifier in regC
*
* Parameters:
*      SegMem_p segMem:         A struct SegMem pointer to the Segmented Memory
*                               that's being mapped
*      umRegister regB:         A pointer to a uint32_t which represents 
*                               register B
*      umRegister regC:         A pointer to a uint32_t which represents 
*                               register C
*
* Return:
*       nothing.
*
* Expects:
*       umRegisters to point to a valid register, SegMem_p point to a valid
*       segmented memory
*
* Notes:
*       May CRE if any umRegisters point to NULL
*
************************/
void mapSegment(SegMem_p segMem, umRegister regB, umRegister regC)
{
        mapSegHelper(segMem, regB, *regC);
}

/********** unmapSegment ********
* unmap a segment with segment identifier *regC
*
* Parameters:
*      SegMem_p segMem:         A struct SegMem pointer to the Segmented Memory
*                               that's being unmapped
*      umRegister regC:         A pointer to a uint32_t which represents 
*                               register C
*
* Return:
*       nothing.
*
* Expects:
*       umRegisters to point to a valid register, SegMem_p point to a valid
*       segmented memory
*
* Notes:
*       May CRE if any umRegisters point to NULL
*
************************/
void unmapSegment(SegMem_p segMem, umRegister regC)
{
        unmapSegHelper(segMem, *regC);
}

/********** output ********
* output the value in regC to stdout
*
* Parameters:
*      umRegister regC:         A pointer to a uint32_t which represents 
*                               register C
*
* Return:
*       nothing.
*
* Expects:
*       umRegisters to point to a valid register
*       value in regC is smaller than 255.
*
* Notes:
*       May CRE if any umRegisters point to NULL
*
************************/
void output(umRegister regC)
{
        assert(*regC <= 255);
        putchar(*regC);
}

/********** input ********
* store an input value to regC
*
* Parameters:
*      umRegister regC:         A pointer to a uint32_t which represents 
*                               register C
*
* Return:
*       nothing.
*
* Expects:
*       umRegisters to point to a valid register
*       value from input is smaller than 255.
*
* Notes:
*       May CRE if any umRegisters point to NULL
*
************************/
void input(umRegister regC)
{
        int c = getchar();
        if (c == EOF) {
                *regC = 0xFFFFFFFF;
        } else {
                uint32_t i = (uint32_t)c;
                assert(i <= 255);
                *regC = i;   
        }
}

/********** loadProgram ********
* Load the segment *regB to segment 0; if segment *regB is segment 0, nothing
* happens; else, duplicate segment *regB and replaces segment0. Set program
* counter point to segment 0 offset *regC
*
* Parameters:
*      uint32_t *programCounter: A pointer to program counter
*                               that's being unmapped
*      umRegister regB:         A pointer to a uint32_t which represents 
*                               register B
*      umRegister regC:         A pointer to a uint32_t which represents 
*                               register C
*      SegMem_p segMem:         A struct SegMem pointer to the Segmented Memory
*                               that's being unmapped
*
* Return:
*       nothing.
*
* Expects:
*       umRegisters to point to a valid register, SegMem_p point to a valid
*       segmented memory
*
* Notes:
*       May CRE if any umRegisters point to NULL
*
************************/
void loadProgram(uint32_t *programCounter, umRegister regB, umRegister regC, 
                 SegMem_p segMem)
{
        replace(segMem, *regB);
        *programCounter = *regC;
}

/********** loadValue ********
* load the passed in value to regA
*
* Parameters:
*      umRegister regA:         A pointer to a uint32_t which represents 
*                               register A
*
* Return:
*       nothing.
*
* Expects:
*       umRegisters to point to a valid register
*
* Notes:
*       May CRE if any umRegisters point to NULL
*
************************/
void loadValue(umRegister regA, uint32_t value)
{
        *regA = value;
}