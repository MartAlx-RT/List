#include "List.h"

int CreateDigraph(list_t *list, const char *output_file_path)
{
    assert(list);
    assert(output_file_path);

    FILE *output_file = fopen(output_file_path, "w");
    assert(output_file);

    fprintf(output_file, "digraph structs\n{\nrankdir = LR;\n\n");

    /*--------array of logical indexes-------*/
    
    fprintf(output_file, "\n");

    for (size_t phys_i = 0; phys_i < list->capacity; phys_i++)
    {
        fprintf(output_file, "label%lu[shape=record, style=\"rounded, filled\", fillcolor=\"#f0efa8ff\", label=\"{phys: %lu | val: %lg | {n: %lld | p: %lld} }\"];\n",
                phys_i, phys_i, list->data[phys_i], (long long int)list->next[phys_i], (long long int)list->prev[phys_i]);
    }

    for (size_t phys_i = 0; phys_i < list->capacity; phys_i++)
    {
        if(list->next[phys_i] == MINUS_ONE)
        {
            if(list->prev[phys_i] < list->capacity)
                fprintf(output_file, "label%lu->label%lu [color=red];\n", phys_i, list->prev[phys_i]);
            else
                continue;
        }
        else if(list->prev[phys_i] == MINUS_ONE)
        {
            if(list->next[phys_i] < list->capacity)
                fprintf(output_file, "label%lu->label%lu [color=green];\n", phys_i, list->next[phys_i]);
            else
                continue;
        }
        else if(list->next[phys_i] < list->capacity && list->prev[phys_i] < list->capacity)
        {
            if(list->next[list->prev[phys_i]] == phys_i)
                fprintf(output_file, "label%lu->label%lu [color=purple, dir=both];\n", phys_i, list->next[phys_i]);
            
            else
            {
                fprintf(output_file, "label%lu->label%lu [color=red];\n", phys_i, list->prev[phys_i]);
                fprintf(output_file, "label%lu->label%lu [color=green];\n", phys_i, list->next[phys_i]);
            }
        }
        else
            break;
    }

    fprintf(output_file, "free->label%lu;\n", list->free);

    fprintf(output_file, "}\n");

    fclose(output_file);
    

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