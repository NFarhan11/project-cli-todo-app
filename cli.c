#include "todo.h"
#include "stdio.h"
#include "string.h"
#include "stdlib.h"

/*
Implement command loop:
> add Buy milk
> list
> delete 1
> exit

Required parsing:
- read full line (fgets)
- detect command
- extract argument
*/
void start_cli(TodoList *list)
{
    char input[256];

    while (1)
    {
        printf("> ");

        // read full line
        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            break;
        }

        // change \n to \0 from fgets
        input[strcspn(input, "\n")] = '\0';

        printf("You typed: %s\n", input);

        // Detect command
        if (strncmp(input, "add ", 4) == 0)
        {
            char *title = input + 4;
            add_todo(list, title);
            printf("[ADD CMD]\n");
        }
        else if (strncmp(input, "list", 4) == 0)
        {
            list_todos(list);
            printf("[LIST CMD]\n");
        }
        else if (strncmp(input, "delete ", 7) == 0)
        {
            int id = atoi(input + 7);
            delete_todo(list, id);
            printf("[DELETE CMD]\n");
        }
        else if (strncmp(input, "exit", 4) == 0)
        {
            printf("[EXIT CMD]\n");
            break;
        }
        else
        {
            printf("[UNKNOWN CMD]\n");
        }
    }
}