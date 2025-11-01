#include "List.h"

int main(void)
{
    

    list_t list = {};

    ListInit(&list, 8);

    //list.prev[3] = 5;
    //list.next[5] = 3;

    CreateDigraph(&list, "output.dot");

    //list.free = 2;

    //ListRealloc(&list, 10);

    ListInsertAfter(&list, 0, 2.6);

    ListInsertAfter(&list, 0, 5.2);

    

    ListInsertBefore(&list, 0, 8.0);

    //CreateDigraph(&list, "output.dot");
    ListDumpHTML(&list, "output.dot", "./Images", "DumpOutput.html", "inserted, inserted");
    getchar();

    ListDelete(&list, 1);

    ListDumpHTML(&list, "output.dot", "./Images", "DumpOutput.html", "deleted");

    ListInsertBefore(&list, 3, 52.52);

    ListDumpHTML(&list, "output.dot", "./Images", "DumpOutput.html", "Inserted before 3");
    // CreateDigraph(&list, "output.dot");
    // getchar();

    ListDestroy(&list);
    return 0;
}