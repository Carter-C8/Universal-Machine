/**************************************************************
 *
 *                     seg_mem.c
 *
 *     Assignment: UM
 *     Authors:    Carter Ng-Yu, Flora Xu
 *     Date:       11/17/2025
 *
 *     Purpose:    Implementation for seg_mem module. Defines
 *                 all functions that used in the seg_mem
 *                 modules, including creating a new instance of
 *                 and freeing the segmented memory, managing 
 *                 its unmapped IDs, and helper functions that
 *                 are called in instruction functions whenever
 *                 the UM needs to interact with the segmented
 *                 memory.
 *
 **************************************************************/

#include "seg_mem.h"
#include "assert.h"
#include <stdlib.h>

/******* struct SegMem *******
 * Purpose:
 * represent the segmented memory and keeps tract of unmapped segments' id 
 * for future reuse. 
 ********/
struct SegMem {
        Seq_T memory;
        Seq_T unmapped;
};

/* Helper function (not included in interface) */
void expandMemory(SegMem_p segMem);

/********** newSegMem ********
* Creates a SegMem struct which contains a segmented memory with numSeg amount
* of segments, and a segment 0 that has segLength amount of slots to store
* codewords. Also creates a sequence of unmapped segment identifiers.
*
* Parameters:
*      int numSeg:              How many segments should be created in the new
*                               segmented memory
*      int segLength:           How long segment zero should be (i.e. how many
*                               codewords should segment zero store)
*
* Return:
*       SegMem_p, which is a struct pointer to the intialized SegMem struct
*       containing the segmented memory and unmapped segment identifier
*
* Expects:
*       segLength and numSeg should be greater than 0
*
* Notes:
*       Unmapped segments will be stored as NULL
*       Segment 0 contains unitailized data
*       Adds segment identifiers to segMem->unmapped
************************/
SegMem_p newSegMem(int numSeg, int segLength)
{
        Seq_T segMem = Seq_new(numSeg);
        assert (segMem != NULL);
        Seq_T seg0 = Seq_new(segLength);
        assert (seg0 != NULL);
        Seq_addhi(segMem, (void *)seg0);
        
        /* Create segments and store identifiers in the 
           unmapped (identifier) sequence */
        Seq_T unmapped = Seq_new(numSeg);
        for (int i = 1; i < numSeg; i++) {
                void *segI = Seq_addhi(segMem, NULL);
                void *address = Seq_addlo(unmapped, (void *)(uintptr_t)i);
                (void)segI;
                (void)address;
        }
        
        /* Store segmented memory in the SegMem struct and return a pointer */
        SegMem_p segMemory = malloc(sizeof(struct SegMem));
        segMemory->memory = segMem;
        segMemory->unmapped = unmapped;
        return segMemory;
}

/********** freeSegMem ********
* Frees the segmented memory representation.
*
* Parameters:
*      SegMem_P segMem:         A pointer to the Segmented Memory and the 
*                               segment identifiers for unmapped segments
*
* Return:
*       nothing.
*
* Expects:
*       segMem to be a valid pointer
*
* Notes:
*
************************/
void freeSegMem(SegMem_p segMem)
{
        assert(segMem != NULL);
        for (int i = 0; i < Seq_length(segMem->memory); i++) {
                Seq_T currSeg = (Seq_T)Seq_get(segMem->memory, i);
                if (currSeg != NULL) {
                        Seq_free(&currSeg);
                }
        }
        Seq_free(&(segMem->memory));
        Seq_free(&(segMem->unmapped));
        free(segMem);
}

/********** mapSegHelper ********
* Allocates a new segment in the Segmented Memory using the provided segLength
* and stores the identifier in the provided uint32_t pointer *segI
*
* Parameters:
*      SegMem_P segMem:         A pointer to the Segmented Memory and the 
*                               segment identifiers for unmapped segments
*      uint32_t *segI:          A pointer to register B where the new segment's
*                               address/identifier will be stored
*      uint32_t segLength:      How many codewords the new segment will contain
*
* Return:
*       nothing.
*
* Expects:
*       *segI should point to a register within UM
*       segLength should be greater than 0
*       segMem should be a valid pointer to the current Segmented Memory
*
* Notes:
*       All codewords within the new segment will be set to 0
*       May CRE if segLength is less than 1
*       Updates *segI by storing the new segment's identifier in *segI
*       Will expand the segmented memory if there are no available unmapped
*       segments to use
************************/
void mapSegHelper(SegMem_p segMem, uint32_t *segI, uint32_t segLength)
{
        /* Expand segmented memory if there are no available unmapped segs */
        if (Seq_length(segMem->unmapped) == 0){
                expandMemory(segMem);
        }

        /* Get a unmapped identifier from available identifiers and create a
           new segment of all 0s */
        uint32_t identifier = (uint32_t)(uintptr_t)Seq_remlo(segMem->unmapped);
        Seq_T seg = Seq_new(segLength);
        for (uint32_t i = 0; i < segLength; i++) {
                uint32_t newElem = 0;
                Seq_addlo(seg, (void *)(uintptr_t)newElem);
        }
        
        void *prev = Seq_put(segMem->memory, identifier, seg);  
        assert(prev == NULL); /* confirm the segment was unmapped before*/
        
        *segI = identifier;
}

/********** unmapSegHelper ********
* Unmaps a specific segment using the provided identifier
*
* Parameters:
*      SegMem_P segMem:         A pointer to the Segmented Memory and the 
*                               segment identifiers for unmapped segments
*
* Return:
*       nothing.
*
* Expects:
*       segMem to be a valid pointer
*       identifier to identify a valid segment to unmap
*
* Notes:
*       May Segfault if unmapping segment 0 or a segment that is not mapped
*       Future map segment instructions may resuse this identifier
*       May CRE if segMem points to NULL
*
************************/
void unmapSegHelper(SegMem_p segMem, uint32_t identifier)
{
        assert(segMem != NULL);
        Seq_T prev = (Seq_T)Seq_put(segMem->memory, identifier, NULL);
        Seq_free(&prev);
        Seq_addlo(segMem->unmapped, (void *)(uintptr_t)identifier);
}

/********** get ********
* Gets a 32-bit codeword from segmented memory using the provided segment
* identifier and offset.
*
* Parameters:
*      SegMem_P segMem:         A pointer to the Segmented Memory and the 
*                               segment identifiers for unmapped segments
*      uint32_t segI:           Identifies the segment index to get from
*      uint32_t offset:         Identifies the word within the segment to get
*
* Return:
*       The uint32_t word that the segI and offset points to
*
* Expects:
*       segMem to be a valid pointer
*       segI and offset to identify a valid 32-bit codeword to get
*
* Notes:
*       May Segfault if getting from an umapped segment
*       May CRE if segMem points to NULL
*
************************/
uint32_t get(SegMem_p segMem, uint32_t segI, uint32_t offset)
{
        assert(segMem != NULL);
        Seq_T seg = (Seq_T)Seq_get(segMem->memory, segI);
        return (uint32_t)(uintptr_t)Seq_get(seg, offset);
}

/********** put ********
* Places a uint32_t codeword into a specified index within a specified segment
*
* Parameters:
*      SegMem_P segMem:         A pointer to the Segmented Memory and the 
*                               segment identifiers for unmapped segments
*      uint32_t segI:           Identifies the segment index to put into
*      uint32_t offset:         Identifies the word within the segment to put
*      uint32_t value:          The 32-bit codeword to place within the segment
*
* Return:
*       nothing
*
* Expects:
*       segMem to be a valid pointer
*       segI and offset to identify a valid 32-bit codeword to get
*
* Notes:
*       May Segfault if putting into an umapped segment
*       May CRE if segMem points to NULL
*
************************/
void put(SegMem_p segMem, uint32_t segI, uint32_t offset, uint32_t value)
{
        assert(segMem != NULL);
        Seq_T seg = (Seq_T)Seq_get(segMem->memory, segI);
        void *prev = Seq_put(seg, offset, (void *)(uintptr_t)value);
        (void)prev;
}

/********** replace ********
* Duplicates a specified segment and replaces segment 0 with the duplicate
*
* Parameters:
*      SegMem_P segMem:         A pointer to the Segmented Memory and the 
*                               segment identifiers for unmapped segments
*      uint32_t segI:           Identifies the segment index to duplicate
*
* Return:
*       nothing
*
* Expects:
*       segMem to be a valid pointer
*       segI identifies a mapped segment to duplicate
*
* Notes:
*       May Segfault if duplicating a umapped segment
*       May CRE if segMem points to NULL
*
************************/
void replace(SegMem_p segMem, uint32_t segI)
{
        assert(segMem != NULL);
        if (segI != 0) {
                Seq_T seg0 = (Seq_T)Seq_get(segMem->memory, 0);
                Seq_free(&seg0);
                
                /* Create duplicate and replace segment 0 */
                Seq_T seg = (Seq_T)Seq_get(segMem->memory, segI);
                int length = Seq_length(seg);
                Seq_T dup = Seq_new(length);
                for (int i = 0; i < length; i++) {
                        uint32_t val = (uint32_t)(uintptr_t)Seq_get(seg, i);
                        void *val2 = Seq_addhi(dup, (void *)(uintptr_t)val);
                        (void)val2;
                }
                void *prev = Seq_put(segMem->memory, 0, (void *)dup);
                (void)prev;
        }
}

/********** expandMemory ********
* Doubles the length of segmented memory, creating unmapped segments
*
* Parameters:
*      SegMem_P segMem:         A pointer to the Segmented Memory and the 
*                               segment identifiers for unmapped segments
*
* Return:
*       nothing.
*
* Expects:
*       Segmented Memory should have a length greater than 0
*
* Notes:
*       All new segments will be stored as NULL
*       May CRE if segLength is less than 1
*       Adds new identifiers to segMem->unmapped
************************/
void expandMemory(SegMem_p segMem)
{
        int length = Seq_length(segMem->memory);
        /* Add on new segments until the segmented memory has been doubled */
        for (int i = 0; i < length; i++) {
                void *segI = Seq_addhi(segMem->memory, NULL);
                void *index = Seq_addhi(segMem->unmapped, 
                                        (void *)(uintptr_t)(i + length));
                (void)segI;
                (void)index;
        }
}

/********** getSeg0 ********
* Gets Seg0 from the segmented memory
*
* Parameters:
*      SegMem_P segMem:         A pointer to the Segmented Memory and the 
*                               segment identifiers for unmapped segments
*
* Return:
*       A sequence that represents segment 0
*
* Expects:
*       segMem to be a valid pointer
*
* Notes:
*       May CRE if segMem is NULL
*      
************************/
Seq_T getSeg0(SegMem_p segMem)
{
        assert(segMem != NULL);
        return (Seq_T)Seq_get(segMem->memory, 0);
}