#include "list.h"
#include "datatype.h"

#include <stdio.h>
#include <stdlib.h>

typedef struct s_cell {
    T value;
    struct s_cell * next;
} t_cell;

typedef struct SListImpl {

    t_cell * head;
    t_cell * tail;
    int size;

} ListImpl;

void print_implementation_type() {
    printf("Linked list\n");
}

static t_cell * create_cell(T value) {
    t_cell * cell = malloc(sizeof(t_cell));
    cell->value = value;
    cell->next = NULL;
    return cell;
}

list create_empty_list() {
    list l;
    l.impl = malloc(sizeof(ListImpl));
    l.impl->head = NULL;
    l.impl->tail = NULL;
    l.impl->size = 0;
    return l;
}

int length(list * l) {
    return l->impl->size;
}

static t_cell * get_cell_aux(t_cell * cell, int index) {
    if (index <= 0 || cell == NULL)
        return cell;
    return get_cell_aux(cell->next, index - 1);
}

static t_cell * get_cell(list * l, int index) {
   return get_cell_aux(l->impl->head, index);
}

T get(list * l, int index) {
    t_cell * cell = get_cell(l, index);
    return cell->value;
}

void set(list * l, int index, T value) {
    t_cell * cell = get_cell(l, index);
    cell->value = value;
}

void push_back(list *l, T value) {
    t_cell * new_cell = create_cell(value);
    if (l->impl->size == 0) {
        l->impl->head = new_cell;
    }
    else {
        t_cell * cell = get_cell(l, l->impl->size - 1);
        cell->next = new_cell;
    }
    l->impl->tail = new_cell;
    l->impl->size++;
}

void push_front(list *l, T value) {
    t_cell * new_cell = create_cell(value);
    new_cell->next = l->impl->head;
    l->impl->head = new_cell;
    if (l->impl->size == 0) {
        l->impl->tail = new_cell;
    }
    l->impl->size++;
}

void push(list *l, T value) {
    push_front(l, value);
}

void delete_at(list *l, int index) {
    if (index >= l->impl->size)
        return;
    t_cell * prev = NULL;
    t_cell * cell = NULL;
    if (index == 0) {
        cell = l->impl->head;
        l->impl->head = cell->next;
    }
    else {
        prev = get_cell(l, index - 1);
        cell = prev->next;
        prev->next = cell->next;
    }
    free(cell);
    if (index == l->impl->size - 1)
        l->impl->tail = prev;
    l->impl->size--;
}

T pop_front(list *l) {
    T value = get(l, 0);
    delete_at(l, 0);
    return value;
}

T pop_back(list *l) {
    T value = get(l, l->impl->size - 1);
    delete_at(l, l->impl->size - 1);
    return value;
}

T pop(list *l) {
    return pop_front(l);
}

static void print_aux(t_cell * cell) {
    print_T(cell->value);
    if (cell->next != NULL) {
        printf(", ");
        print_aux(cell->next);
    }
}

void print_list(list *l) {
    printf("[ ");
    if (l->impl->head != NULL)
        print_aux(l->impl->head);
    printf(" ]\n");
}

static void destroy_cell(t_cell * cell) {
    if (cell == NULL)
        return;
    t_cell * next = cell->next;
    free(cell);
    destroy_cell(next);
}

void destroy_list(list *l) {
    destroy_cell(l->impl->head);
    l->impl->head = NULL;
    l->impl->tail = NULL;
    l->impl->size = 0;
}