#include "todo.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void init_list(TodoList *list)
{
    list->size = 0;
    list->capacity = 4;
    // allocate memory space for 4 Todo
    list->items = malloc(sizeof(Todo) * list->capacity);

    if (list->items == NULL)
    {
        printf("Memory allocation failed!");
        // exit whole program, instead of just this function
        exit(1);
    }
};

void free_list(TodoList *list)
{
    free(list->items);
    list->items = NULL;
    list->size = 0;
    list->capacity = 0;
};

/*
Check if we still have space, if yes do nothing.
If no, allocate bigger memory.
*/
static void resize_if_needed(TodoList *list)
{

    // if size < capacity no need to resize
    if (list->size < list->capacity)
    {
        return;
    }

    // reallocate bigger memory (doubling is a good strategy)
    int new_capacity = list->capacity * 2;

    // best practice: assign new pointer
    Todo *temp = realloc(list->items, new_capacity * sizeof(Todo));

    // check if fail
    if (temp == NULL)
    {
        // original pointer will still be preserved
        exit(1);
    }

    // replace Todo pointer and Todo capacity
    list->items = temp;
    list->capacity = new_capacity;
};

void add_todo(TodoList *list, const char *title)
{
    resize_if_needed(list);

    Todo todo;

    todo.id = list->size + 1;
    todo.completed = 0;

    strncpy(todo.title, title, sizeof(todo.title) - 1);
    todo.title[sizeof(todo.title) - 1] = '\0';

    list->items[list->size] = todo;
    list->size++;

    printf("ADDED: %s\n", title);
};

/*
DELETE a Todo by overwrite the Todo with later Todo
SHIFT Left
DECREASE Size
*/
void delete_todo(TodoList *list, int id)
{
    for (int i = 0; i < list->size; i++)
    {
        if (list->items[i].id == id)
        {
            /*
            list->size - 1 to not iterate on last index
            because we will remove that last index later.
            */
            for (int j = i; j < list->size - 1; j++)
            {
                list->items[j] = list->items[j + 1];
            }

            list->size--;

            /*
            still on the current i iteration, renumber the
            id of the remaining items
            */
            for (int k = i; k < list->size; k++)
            {
                list->items[k].id = k + 1;
            }

            printf("DELETED: id %d\n", id);
        }
    }
};

void list_todos(const TodoList *list)
{
    for (int i = 0; i < list->size; i++)
    {
        Todo todo;
        todo = list->items[i];
        printf("%d|", todo.id);
        printf("%s|", todo.title);
        printf("%d\n", todo.completed);
    }

    printf("size: %d, capacity: %d\n", list->size, list->capacity);
};