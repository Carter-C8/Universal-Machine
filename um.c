/**************************************************************
 *
 *                     um.c
 *
 *     Assignment: UM
 *     Authors:    Carter Ng-Yu, Flora Xu
 *     Date:       11/17/2025
 *
 *     Purpose:    Implementation for the um module. Defines
 *                 all functions that are used in the um
 *                 module, including runUM and helper functions
 *                 for initilization and processing code.
 *
 **************************************************************/

#include "um.h"
#include "bitpack.h"
#include "seg_mem.h"
#include <stdint.h>
#include <inttypes.h>
#include "instruction.h"

/* Function Declarations */
SegMem_p initializeUM(uint32_t registers[8], FILE *input, char *fileName);
void readSeg0(FILE *input, SegMem_p segMem);
struct processedWord processWord(uint32_t instr);

/* processedWord allows us to process a 32-bit instruction and store all the
   relevant information in one struct, i.e. 3 registers and the opcode */
struct processedWord {
       uint32_t A_i; /* First Register */
       uint32_t B_i; /* Second Register */
       uint32_t C_i; /* Third Register */
       uint32_t opcode; /* Instruction's Opcode */
};

/* Typedefing opcodes for readability */
typedef enum Um_opcode {
       CMOV = 0, SLOAD, SSTORE, ADD, MUL, DIV,
       NAND, HALT, MAP, UNMAP, OUT, IN, LOADP, LV
} Um_opcode;

/********** runUM ********
* Initializes the UM with the input file (of UM instructions), initializing and
* setting the registers, segmented memory, and program counter to their intial
* state. Afterwards, starts the UM's fetch/execution cycle.
*
* Parameters:
*      FILE *inFile: A file pointer to the provided binary UM instructions
*      char *fileName: The name of the provided file
*
* Return:
*       nothing.
*
* Expects:
*       A valid file pointer which contains a file with 32-bit codewords that
*       represent UM instructions
*
* Notes:
*       May CRE if inFile or fileNamE are NULL
*       Segment 0 will contain contain the inputted UM instructions
*       All other Segments besides Segment 0 will be unmapped
*       All registers will be 0
*       The Program Counter will point to the first codeword in segment 0
************************/
void runUM(FILE *inFile, char *fileName)
{
       assert(inFile != NULL);
       assert(fileName != NULL);
       uint32_t registers[8];
       uint32_t programCounter = 0;
       SegMem_p segMem = initializeUM(registers, inFile, fileName);
       
       /* Iterate through Segment 0's Instructions, Executing */
       Seq_T seg0 = getSeg0(segMem);
       uint32_t length = (uint32_t)Seq_length(seg0);

       while (programCounter < length) {
              struct processedWord instr =
                      processWord((uint32_t)(uintptr_t)Seq_get(seg0,
                                                              programCounter));
              programCounter ++;

              /* Check opcode and provide registers */
              if (instr.opcode == CMOV) {
                     conditionalMove(     &registers[instr.A_i],
                                          &registers[instr.B_i], 
                                          &registers[instr.C_i]);
              } else if (instr.opcode == SLOAD) {
                     segmentedLoad (      segMem, 
                                          &registers[instr.A_i], 
                                          &registers[instr.B_i], 
                                          &registers[instr.C_i]);
              } else if (instr.opcode == SSTORE) {
                     segmentedStore(      segMem, 
                                          &registers[instr.A_i], 
                                          &registers[instr.B_i], 
                                          &registers[instr.C_i]);
              } else if (instr.opcode == ADD) {
                     addition      (      &registers[instr.A_i], 
                                          &registers[instr.B_i], 
                                          &registers[instr.C_i]);
              } else if (instr.opcode == MUL) {
                     multiplication(      &registers[instr.A_i], 
                                          &registers[instr.B_i], 
                                          &registers[instr.C_i]);
              } else if (instr.opcode == DIV) {
                     division      (      &registers[instr.A_i],
                                           &registers[instr.B_i],
                                           &registers[instr.C_i]);
              } else if (instr.opcode == NAND) {
                     bitwiseNAND   (      &registers[instr.A_i], 
                                          &registers[instr.B_i], 
                                          &registers[instr.C_i]);
              } else if (instr.opcode == HALT) {
                     break;
              } else if (instr.opcode == MAP) {
                     mapSegment(segMem, &registers[instr.B_i], 
                                &registers[instr.C_i]);
              } else if (instr.opcode == UNMAP) {
                     unmapSegment( segMem, 
                                   &registers[instr.C_i]);
              } else if (instr.opcode == OUT) {
                     output(&registers[instr.C_i]);
              } else if (instr.opcode == IN) {
                     input(&registers[instr.C_i]);
              } else if (instr.opcode == LOADP) {
                     loadProgram   (      &programCounter, 
                                          &registers[instr.B_i], 
                                          &registers[instr.C_i], 
                                          segMem);
                     seg0 = getSeg0(segMem);
                     length = (uint32_t)Seq_length(seg0);
                     assert(programCounter <= length);
              } else if (instr.opcode == LV) {
                     loadValue(&registers[instr.A_i], instr.B_i);
              } else {
                     fprintf(stderr, "ERROR: Reading Invalid Instruction\n");
                     exit(EXIT_FAILURE);
              }

       }

       freeSegMem(segMem);
}

/********** initializeUM ********
* Initializes UM by setting all registers, segmented memory, and segment 0 to
* their initial state.
*
* Parameters:
*      uint32_t registers[8]: Array of 8 uint32_ts that are our registers for um
*      FILE *input: A file pointer to the provided binary UM instructions
*      char *fileName: The name of the provided file
*
* Return:
*      SegMem_p, a pointer to the new and initialized segmented memory and the
*      segment identifiers for unmapped segments
*
* Expects:
*       A valid file pointer which contains a file with 32-bit codewords that
*       represent UM instructions
*       fileName to be the name and filepath of the provided file
*
* Notes:
*       May CRE if input or fileName point to NULL
*       May CRE if filepath is not correct
*
************************/
SegMem_p initializeUM(uint32_t registers[8], FILE *input, char *fileName)
{
       assert(input != NULL);
       assert(fileName != NULL);
       /* Set all registers to 0 */
       for (int i = 0; i < 8; i++) {
              registers[i] = 0;
       }

       /* Find length of the file */
       struct stat fileInfo;
       assert(stat(fileName, &fileInfo) == 0);
       if (fileInfo.st_size % 4 != 0) {
              fprintf(stderr, "ERROR: um filesize Invalid\n");
              exit(EXIT_FAILURE);
       }
       int fileSize = (fileInfo.st_size / 4);

       /* Create and iniialize segmented mememory */
       SegMem_p umMemory = newSegMem(10, fileSize);
       readSeg0(input, umMemory);
       
       return umMemory;
}

/********** readSeg0 ********
* Initializes segment 0 with the provided 32-bit instructions from the input
* file
*
* Parameters:
*      FILE *input: A file pointer to the provided binary UM instructions
*      SegMem_P segMem:         A pointer to the Segmented Memory and the 
*                               segment identifiers for unmapped segments
*
* Return:
*      nothing.
*
* Expects:
*       A valid file pointer which contains a file with 32-bit codewords that
*       represent UM instructions
*
* Notes:
*       May CRE if input or segMem point to NULL
*
************************/
void readSeg0(FILE *input, SegMem_p segMem)
{      
       assert(input != NULL);
       assert(segMem != NULL);
       Seq_T seg0 = getSeg0(segMem);
       /* reads in 4 char at a time since 4 chars corresponds to 32 bits */
       int first = fgetc(input);
       while (first != EOF) {
              unsigned char inchar[4];
              inchar[0] = first & 0xFF;
              int reads = fread(&(inchar[1]), sizeof(char), 3, input);
              /* checks if successfully read in 4 characters */
              assert(reads == 3);

              /* Pack the characters into a 32-bit instruction*/
              uint64_t instruction = 0ULL;
              for (int i = 0; i < 4 ; i ++) {
                     instruction = Bitpack_newu (instruction, 
                                                 8, 
                                                 (4 - 1 - i) * 8, 
                                                 (uint64_t)inchar[i]);
              }
              /* add the new instruction to seg0 */
              Seq_addhi(seg0, (void *)(uintptr_t)instruction);

              first = fgetc(input);
       }
}

/********** processWord ********
* Processes a binary UM instruction, retrieving the instruction's opcode,
* register A, register B, and register C from the 32-bit codeword
*
* Parameters:
*      u_int32_t instr: 32-bit binary codeword (UM instruction)
*
* Return:
*       processedWord struct that contains the opcode of the instruction, and
*       uint32_ts that represent the index of the instruction's register A, 
*       register B, and register C
*
* Expects:
*       A 32-bit binary codeword that represents a UM instruction (contains an
*       opcode of 0-13 in 4 bits from the MSB)
*
* Notes:
*       If the opcode is 13, retrieves only register A, and stores the value in
*       the register B pointer
*
************************/
struct processedWord processWord(uint32_t instr)
{
       struct processedWord word;
       word.opcode = (uint32_t) Bitpack_getu((uint64_t)instr, 4, 28);
       if (word.opcode == 13) { /* Special Case for Load Value */
              word.A_i = (uint32_t) Bitpack_getu((uint64_t)instr, 3, 25);
              word.B_i = (uint32_t) Bitpack_getu((uint64_t)instr, 25, 0);
       } else {
              word.A_i = (uint32_t) Bitpack_getu((uint64_t)instr, 3, 6);
              word.B_i = (uint32_t) Bitpack_getu((uint64_t)instr, 3, 3);
              word.C_i = (uint32_t) Bitpack_getu((uint64_t)instr, 3, 0);
       }
       return word;
}