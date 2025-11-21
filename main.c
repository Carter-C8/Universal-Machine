/**************************************************************
 *
 *                     main.c
 *
 *     Assignment: UM
 *     Authors:    Carter Ng-Yu, Flora Xu
 *     Date:       11/17/2025
 *
 *     Purpose:    Implements a universal machine which takes a 
 *                 .um file of 32-bit instructions for the
 *                 machine, which are then fetched and 
 *                 executed.
 *
 **************************************************************/

#include "seg_mem.h"
#include "instruction.h"
#include "um.h"
#include "bitpack.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

/********** main ********
* Reads in a provided input file with instructions, initializes our UM and
* fetches and executes all of the provided instructions.
*
* Parameters:
*      int argc:              number of command line arguments
*      char *argv[]:          array of command line arguments
*
* Return:
*      Terminates with EXIT_SUCCESS 
*
* Expects:
*       argv[1] to represent a valid file pointer which contains a file with 
*       32-bit codewords that represent UM instructions
*       Only one provided argument that is the filename
*
* Notes:
*       Terminates with EXIT_FAILURE if file cannot be opened for reading
*       Terminates with EXIT_FAILURE if there is not only one provided argument 
*       that is the filename
*
************************/
int main(int argc, char *argv[])
{
        /* Ensure that there is a provided .um file */
        if (argc != 2) {
                fprintf(stderr, "ERROR: Invalid # of command-line arguments\n");
                exit(EXIT_FAILURE);
        }

        FILE *fp = fopen(argv[1], "r");
        if (fp == NULL) {
                fprintf(stderr, "ERROR: File could not be openeed\n");
                exit(EXIT_FAILURE);
        }
        runUM(fp, argv[1]);
        fclose(fp);
        return 0;
}
