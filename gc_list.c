#include <stdio.h>
#include "list.h"
#include "gc.h"

/* Traverse the list data-structure and call mark_one(void *vptr) on
 *  each piece of memory that is still used in the list
 * head is the head of the list data-structure being traversed NOT
 * the head of the memory-list which is part of gc
 */
void mark_list(void *head) {
    // casting the head with a linked list 
    List *curr = (List*)head;
    if (is_empty(curr) == 1) { 
        return;
    }
    // traversing through the linked list to the mark each piece of memory
    while (curr != NULL) {
        mark_one(curr);
        curr = curr->next;
    }
}