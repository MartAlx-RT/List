#include "List.h"

int main(void)
{
    

    list_t list = {};

    ListInit(&list, 8);

    //list.prev[3] = 5;
    //list.next[5] = 3;
    
    getchar();
    CreateDigraph(&list, "output.dot");
    
    getchar();
    getchar();

    //list.free = 2;

    //ListRealloc(&list, 10);

    ListInsertAfter(&list, 0, 2.6);

    CreateDigraph(&list, "output.dot");
    getchar();

    ListInsertAfter(&list, 0, 5.2);

    getchar();

    CreateDigraph(&list, "output.dot");

    ListDestroy(&list);
    return 0;
}