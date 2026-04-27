#include "list.h"
#include "datatype.h"

#include <stdio.h>
#include <stdlib.h>

#define INIT_SIZE 16

typedef struct SListImpl {
    T * data;
    int size;
    int capacity;
} ListImpl;

void print_implementation_type() {
    printf("Dynamic array\n");
}

list create_empty_list() {
    ListImpl * li = malloc(sizeof(ListImpl));
    li->data = malloc(INIT_SIZE * sizeof(T));
    li->size = 0;
    li->capacity = INIT_SIZE;
    return (list) { .impl = li };
}

int length(list * l) {
    return l->impl->size;
}

T get(list * l, int index) {
    return l->impl->data[index];
}

void set(list * l, int index, T value) {
    l->impl->data[index] = value;
}

static void resize(list *l) {
    if (l->impl->size < l->impl->capacity)
        return;

    int new_capacity = 2 * l->impl->capacity;
    T * new_bank = malloc(new_capacity * sizeof(T));
    for (int i = 0; i < l->impl->size; i++) {
        new_bank[i] = l->impl->data[i];
    }
    free(l->impl->data);
    l->impl->capacity = new_capacity;
    l->impl->data = new_bank;
}

void push_back(list *l, T value) {
    resize(l);
    set(l, l->impl->size, value);
    l->impl->size++;
}

static void shift_right(list *l, int index_start) {
    for (int i = l->impl->size; i > index_start; i--) {
        l->impl->data[i] = l->impl->data[i - 1];
    }
}

static void shift_left(list *l, int index_start) {
    for (int i = index_start; i < l->impl->size - 1; i++) {
        l->impl->data[i] = l->impl->data[i + 1];
    }
}

void push_front(list *l, T value) {
    resize(l);
    shift_right(l, 0);
    set(l, 0, value);
    l->impl->size++;
}

void push(list *l, T value) {
    push_back(l, value);
}

void delete_at(list *l, int index) {
    shift_left(l, index);
    l->impl->size--;
}

T pop_front(list *l) {
    T val = get(l, 0);
    delete_at(l, 0);
    return val;
}

T pop_back(list *l) {
    T val = get(l, l->impl->size - 1);
    l->impl->size--;
    return val;
}

T pop(list *l) {
    return pop_back(l);
}

void print_list(list *l) {
    printf("[ ");
    for (int i = 0; i < l->impl->size - 1; i++) {
        print_T(l->impl->data[i]);
        printf(", ");
    }
    if (l->impl->size != 0) {
        print_T(l->impl->data[l->impl->size - 1]);
        printf(" ");
    }
    printf("]\n");
}

void destroy_list(list *l) {
    free(l->impl->data);
    l->impl->size = 0;
    l->impl->capacity = 0;
}