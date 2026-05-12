#include "storage.h"
#include "stdio.h"
#include "string.h"
#include "stdlib.h"

/*
FILE -> READ LINE -> PARSE LINE -> CREATE ToDo -> INSERT into ToDoList
*/
int load_from_file(TodoList *list, const char *filename)
{
    FILE *fptr;

    fptr = fopen(filename, "r");

    if (fptr == NULL)
    {
        return 1;
    }

    char buffer[100];

    while (fgets(buffer, sizeof(buffer), fptr))
    {
        // tokenize the string (parsing)
        char *id_str = strtok(buffer, "|");
        char *title = strtok(NULL, "|");
        char *completed_str = strtok(NULL, "|");
        if (!id_str || !title || !completed_str)
        {
            continue;
        }

        // create Todo object
        Todo todo;
        todo.id = atoi(id_str);
        strncpy(todo.title, title, sizeof(todo.title) - 1); // size -1 to free a capacity for null terminator
        todo.title[sizeof(todo.title) - 1] = '\0';          // manually ensure null termination `\0`
        todo.completed = atoi(completed_str);

        // print Todo
        printf("%d\n", todo.id);
        printf("%s\n", todo.title);
        printf("%d\n", todo.completed);

        // append to TodoList
        if (list->size >= list->capacity)
        {
            // resize needed

            // close safely
            fclose(fptr);
            return 2;
        }
        list->items[list->size] = todo;
        list->size++;
    }

    fclose(fptr);

    return 0;
};

int save_to_file(const TodoList *list, const char *filename)
{

    FILE *fptr;

    fptr = fopen(filename, "w");

    if (fptr == NULL)
    {
        return 1;
    }

    for (int i = 0; i < list->size; i++)
    {
        Todo *todo = &list->items[i];
        fprintf(
            fptr,
            "%d|%s|%d\n",
            todo->id,
            todo->title,
            todo->completed);
    }

    fclose(fptr);

    return 0;
};
