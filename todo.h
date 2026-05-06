#ifndef TODO_H
#define TODO_H

typedef struct {
    int id;
    char title[128];
    int completed;
} Todo;

typedef struct {
    Todo *items;
    int size;
    int capacity;
} TodoList;

void init_list(TodoList *list);
void free_list(TodoList *list);

void add_todo(TodoList *list, const char *title);
void delete_todo(TodoList *list, int id);
void list_todos(const TodoList *list);

#endif