#include "List.h"

int CreateDigraph(list_t *list, const char *output_file_path)
{
    assert(list);
    assert(output_file_path);

    FILE *output_file = fopen(output_file_path, "w");
    assert(output_file);

    fprintf(output_file, "digraph structs\n{\nrankdir = LR;\n\n");

    /*--------array of logical indexes-------*/
    size_t *log_i_arr = (size_t *)calloc(list->capacity, sizeof(size_t));
    for (size_t phys_i = 0; phys_i < list->capacity; phys_i++)
    {
        log_i_arr[phys_i] = MINUS_ONE;
    }

    //log_i_arr[0] = 0;
    for (size_t phys_i = 0, log_i = 0; phys_i != MINUS_ONE; phys_i = list->next[phys_i], log_i++)
    {
        log_i_arr[phys_i] = log_i;
        
        if(phys_i >= list->capacity)
            break;
        
        
        if(list->next[phys_i] < list->capacity && list->prev[list->next[phys_i]] == phys_i)
        {
            fprintf(output_file, "label%lu->label%lu [color = blue, dir=both];\n", phys_i, list->next[phys_i]);
        }
        else if(list->next[phys_i] < list->capacity && list->next[phys_i])
        {
            fprintf(output_file, "label%lu->label%lu [color = green];\n", phys_i, list->next[phys_i]);
            
            if(list->prev[phys_i] != MINUS_ONE)
                fprintf(output_file, "label%lu->label%lu [color = red];\n", list->prev[phys_i], phys_i);
        }
        else
        {
            // if(list->next[phys_i] == 0)
            //     fprintf(output_file, "label%lu->label%lu [color = green];\n", phys_i, list->next[phys_i]);
            break;
        }

        if(log_i > list->capacity)
        {
            printf("wrong labels\n");
            break;
        }
        
        if(list->next[phys_i] == 0)
        break;
    }

    fprintf(output_file, "\n");

    for (size_t phys_i = 0; phys_i < list->capacity; phys_i++)
    {
        fprintf(output_file, "label%lu[shape=record, style=\"rounded, filled\", fillcolor=\"#f0efa8ff\", label=\"{{phys: %lu | log: %lld} | val: %lg | {n: %lld | p: %lld} }\"];\n",
                phys_i, phys_i, (long long int)log_i_arr[phys_i], list->data[phys_i], (long long int)list->next[phys_i], (long long int)list->prev[phys_i]);
    }

    fprintf(output_file, "free->label%lu;\n", list->free);

    fprintf(output_file, "}\n");

    fclose(output_file);
    free(log_i_arr);

    return 0;
}

/*
digraph structs
{
	rankdir=LR;
	label0[shape=record, style="rounded, filled", fillcolor="#f593a8", label="{{phys indx: 0 | log indx: 48879} | val: 48879 | {next: 1 | prev: 2} }"];
	

	label0->label1;

	label1[shape=record, style="rounded, filled", fillcolor="#f593a8", label="{{phys: 0 | log: 111} | val: 48879 | {n: 1 | p: 2} }"];
	
}
*/