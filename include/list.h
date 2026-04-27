#ifndef LIST_H
#define LIST_H

// Dynamic list of elements of size T
// T defined in datatype.h

// Forward declarations
typedef struct S T;                 // Data container
typedef struct SListImpl ListImpl;  // Implementation container

// Dynamic list type
// "PImpl"-like definition: pointer to implementation
// Two implementations provided in list_array_impl.c and list_linked_list_impl.c
typedef struct {
    ListImpl * impl;
} list;

/// For testing purposes
void print_implementation_type();
///

// Returns an empty list
list create_empty_list();

// Returns the length of the list
int length(list * l);

// Returns the value of the element at given index
T get(list * l, int index);

// Sets the element at given index to given value
void set(list * l, int index, T value);

// Adds an element with given value at the back of the list
void push_back(list *l, T value);

// Adds an element with given value at the front of the list
void push_front(list *l, T value);

// Adds an element with given value, either at the front or at the back of the list
// (depending on which is more efficient according to the underlying implementation)
void push(list *l, T value);

// Deletes the element at given index
void delete_at(list *l, int index);

// Deletes the element at the front of the list, and returns its value
T pop_front(list *l);

// Deletes the element at the back of the list, and returns its value
T pop_back(list *l);

// Deletes the element at the back (resp. front) if push adds at the back (resp. front)
T pop(list *l);

// Displays all the elements of the list
void print_list(list *l);

// Frees the memory allocated for the list
void destroy_list(list *l);

#endif