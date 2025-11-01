#include "List.h"

int main(void)
{
    

    list_t list = {};

    ListInit(&list, 0);

    ListDumpHTML(&list, "output.dot", "./Images", "DumpOutput.html", "After Init");
    printf("%d\n", ListInsertBefore(&list, 0, 111));
    ListDumpHTML(&list, "output.dot", "./Images", "DumpOutput.html", "After InsertBefore");
    printf("%d\n", ListInsertAfter(&list, 0, 1.1));
    ListDumpHTML(&list, "output.dot", "./Images", "DumpOutput.html", "After Insert After 0 (1.1)");
    printf("%d\n", ListInsertAfter(&list, 0, 2.1));
    ListDumpHTML(&list, "output.dot", "./Images", "DumpOutput.html", "After Insert After 0 (2.1)");
    printf("%d\n", ListInsertAfter(&list, 0, 2.1));
    ListDumpHTML(&list, "output.dot", "./Images", "DumpOutput.html", "After Insert After 0 (2.1)");
    printf("%d\n", ListInsertAfter(&list, 0, 2.1));
    ListDumpHTML(&list, "output.dot", "./Images", "DumpOutput.html", "After Insert After 0 (2.1)");
    printf("%d\n", ListInsertAfter(&list, 0, 2.1));
    ListDumpHTML(&list, "output.dot", "./Images", "DumpOutput.html", "After Insert After 0 (2.1)");
    printf("%d\n", ListInsertAfter(&list, 0, 2.1));
    ListDumpHTML(&list, "output.dot", "./Images", "DumpOutput.html", "After Insert After 0 (2.1)");
    printf("%d\n", ListDelete(&list, 1));
    ListDumpHTML(&list, "output.dot", "./Images", "DumpOutput.html", "After Delete");

    ListDestroy(&list);
    return 0;
}