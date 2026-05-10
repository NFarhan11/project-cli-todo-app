#include "todo.h"
#include "stdio.h"
#include "string.h"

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
void start_cli()
{
    char input[256];

    while (1)
    {
        printf("> ");

        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            break;
        }

        printf("You typed: %s", input);

        if (strncmp(input, "add ", 4) == 0)
        {
            printf("ADD CMD\n");
        }
        else if (strncmp(input, "list", 4) == 0)
        {
            printf("LIST CMD\n");
        }
        else if (strncmp(input, "exit", 4) == 0)
        {
            break;
        }
        else
        {
            printf("Unknown CMD\n");
        }
    }
}