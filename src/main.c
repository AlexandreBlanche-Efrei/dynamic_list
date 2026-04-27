#include "list.h"
#include "datatype.h"

#include <stdio.h>
#include <stdlib.h>

int main() {

    print_implementation_type();

    list l = create_empty_list();
    push_back(&l, (T) { 1 });
    push_back(&l, (T) { 2 });
    push_back(&l, (T) { 3 });

    print_list(&l);
    printf("length = %d\n", length(&l));
    
    destroy_list(&l);
    return 0;
}