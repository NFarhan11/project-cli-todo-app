#include "todo.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/*TODO*/

void init_list(TodoList *list);
void free_list(TodoList *list);

static void resize_if_needed(TodoList *list);

void add_todo(TodoList *list, const char *title);
void delete_todo(TodoList *list, int id);
void list_todos(const TodoList *list);