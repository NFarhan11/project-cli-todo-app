#include "todo.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void init_list(TodoList *list)
{
    // allocate memory space for 4 Todo
    list->items = malloc(sizeof(Todo) * list->capacity);
    list->size = 0;
    list->capacity = 4;

    if (list->items == NULL)
    {
        printf("Memory allocation failed!");
        // exit whole program, instead of just this function
        exit(1);
    }
};
// void free_list(TodoList *list);

// static void resize_if_needed(TodoList *list);

void add_todo(TodoList *list, const char *title)
{
    // need resize

    Todo todo;

    todo.id = list->size + 1;
    todo.completed = 0;

    strncpy(todo.title, title, sizeof(todo.title) - 1);
    todo.title[sizeof(todo.title) - 1] = '\0';

    list->items[list->size] = todo;
    list->size++;

    printf("%s", title);
};

// void delete_todo(TodoList *list, int id);
// void list_todos(const TodoList *list);