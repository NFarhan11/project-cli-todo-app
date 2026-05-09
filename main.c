#include "todo.h"
#include "storage.h"
#include "cli.h"

int main()
{
    TodoList list;

    init_list(&list);
    // load_from_file(&list, "todo.txt");
    load_from_file(&list, "todo.txt");

    start_cli(&list);

    // save_to_file(&list, "todo.txt");
    // free_list(&list);

    return 0;
}