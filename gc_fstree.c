#include <stdio.h>
#include "fstree.h"
#include "gc.h"

/* Traverse the fstree data-structure and call mark_one(void *vptr) on
 * each piece of memory that is still used in the fstree
 *
 * mark_one returns 0 if the chunk was marked for the first time and 1 if
 * it has been seen already. We need this to avoid revisiting pieces of the
 * tree that we have already marked -- where hard links have created cycles
 */

void mark_fstree(void *head) {
    // check if head is null 
    if (head == NULL) {
        return;
     }
     // to check if mark_one equals to 1 then dont need to traverse in order to avoid cycles
    int result = mark_one(head);
    if (result == 1){
        return;
    }
    Fstree *f = (Fstree*)head;
    if (f->name != NULL) {
        mark_one(f->name);
    }
     // traversing through the tree to the mark each piece of memory recursively
    Link *cur_link = f->links;
    while (cur_link != NULL) {
          mark_one(cur_link);
          mark_fstree(cur_link->fptr);
          cur_link = cur_link->next;
    }
}


