#include <stdio.h>
#include <stdlib.h>
#include "gc.h"

void gc_text(int freed, int allocated);

// global variable to be head of allocated pieces
struct mem_chunk *memory_list_head = NULL;

// global variable for debugging
int debug = 0;


/**
 * Allocates memory dynamically and tracks it in the global memory list.
 *
 * This function allocates memory of the specified size and adds it to the global
 * memory list (`memory_list_head`) for tracking by the garbage collector. If the
 * allocation fails, the function prints an error message and exits the program.
 */

void *gc_malloc(int nbytes) {
    //dynamically allocated memory the ptr
    void *ptr = malloc(sizeof(int));
    if (ptr == NULL) {
        fprintf(stderr, "Error: gc_malloc failed to allocate memory\n");
        exit(1);
    }
    // dynamically allocating memory to the struct
    struct mem_chunk *new_chunk = malloc(sizeof(struct mem_chunk));
    if (new_chunk == NULL) {
        fprintf(stderr, "Error: gc_malloc failed to allocate memory\n");
        exit(1);
    }
    // intialzing the memory
    new_chunk->in_use = 0;
    new_chunk->address = ptr;
    new_chunk->next = memory_list_head;
    memory_list_head = new_chunk;
    return ptr; 
}

/* Executes the garbage collector.
 * obj is the root of the data structure to be traversed
 * mark_obj is a function that will traverse the data structure rooted at obj
 *
 * The function will also write to the LOGFILE the results messages with the
 * following format strings:
 * "Mark_and_sweep running\n"
 * "Chunks freed this pass: %d\n"
 * "Chunks still allocated: %d\n"
 */

void mark_and_sweep(void *obj, void (*mark_obj)(void *)) {
    // reseting step for in_use where in_use becomes equla to zero
    struct mem_chunk *current = memory_list_head;
    while (current != NULL) {
        current->in_use = 0;
        current = current->next;
     }
    // marking step either the data structure can be linked list of tree
    mark_obj(obj);

    current = memory_list_head;
    struct mem_chunk* prev = NULL; // Pointer to the previous node
    int freed_memory = 0;
    int allocated_memory = 0;
    // while loop to traverse through the memort linked list
    while (current != NULL) {
        if (current->in_use == 0) {
            if (prev == NULL) {
                memory_list_head = current->next;
                free(current);
            }
            else {
                 prev->next = current->next;
                 free(current);    
            }
        freed_memory++;   
        }
        else {
            allocated_memory++;   
            prev = current; 
        }
        current = current->next;
    }
    // passing arguments for freed and allocated memory to gc_text
    gc_text(freed_memory, allocated_memory);
}

/* Helper function to count freed and allocated chunks of memory
* freed are the chunks freed for one call of mark_and_sweep
* allocated are chunks of memory still allocated for one call of mark_and_sweep
* Opens a file and then append to the file to write the below fprintf statements according to the instructions giving in the assignment
*/ 
void gc_text(int freed, int allocated) {
    
    FILE *log;
    log = fopen(LOGFILE, "a");
    if (log == NULL){
        perror("fopen");
        exit(1);
    }
    // printf statement to append to the log file
    fprintf(log, "Mark_and_sweep running\n");
    fprintf(log, "Chunks freed this pass: %d\n", freed);
    fprintf(log, "Chunks still allocated: %d\n", allocated);
    fclose(log);
}

/*
 Mark the chunk of memory pointed to by vptr as in use.
 Return codes:
   0 if successful
   1 if chunk already marked as in use
   2 if chunk is not found in memory list

   Here is a print statement to print an error message:
   fprintf(stderr, "ERROR: mark_one address not in memory list\n");
 */
int mark_one(void *vptr) {
    // traverse the memory linked_list
    struct mem_chunk *current = memory_list_head; 
    // check for the current address and its in__use flag to market it 1 or not
    while (current != NULL) {
        if(current->address == vptr) {
            if (current->in_use == 1) {
                return 1;
            }
            else {
                current->in_use = 1;
                return 0;
            }
        }
        current = current->next;
    }
    // at the end if the chunks isnt found it will return 2 with the following printf statement
    fprintf(stderr, "ERROR: mark_one address not in memory list\n");
    return 2;
}


void print_memory_list() {
    struct mem_chunk *current = memory_list_head;
    while (current != NULL) {
        printf("%lx (%d) -> ",(unsigned long) current->address, current->in_use);
        current = current->next;
    }
    printf("\n");
}
