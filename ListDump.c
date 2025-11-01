#include "List.h"

int CreateDigraph(list_t *list, const char *output_file_path)
{
    assert(list);
    assert(output_file_path);

    FILE *output_file = fopen(output_file_path, "w");
    assert(output_file);

    fprintf(output_file, "digraph structs\n{\nrankdir = LR;\n\n\n");
    
    fprintf(output_file, "label%lu[shape=record, style=\"rounded, filled\", fillcolor=\"#f0a8a8ff\", label=\"{phys: %lu | val: %lg | {n: %lld | p: %lld} }\"];\n",
                0, 0, list->data[0], (long long int)list->next[0], (long long int)list->prev[0]);
    for (size_t phys_i = 1; phys_i < list->capacity - 1; phys_i++)
    {
        fprintf(output_file, "label%lu[shape=record, style=\"rounded, filled\", fillcolor=\"#f0efa8ff\", label=\"{phys: %lu | val: %lg | {n: %lld | p: %lld} }\"];\n",
                phys_i, phys_i, list->data[phys_i], (long long int)list->next[phys_i], (long long int)list->prev[phys_i]);
    }
    fprintf(output_file, "label%lu[shape=record, style=\"rounded, filled\", fillcolor=\"#f0a8a8ff\", label=\"{phys: %lu | val: %lg | {n: %lld | p: %lld} }\"];\n",
                list->capacity - 1, list->capacity - 1, list->data[list->capacity - 1], (long long int)list->next[list->capacity - 1], (long long int)list->prev[list->capacity - 1]);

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

int MakeTableHTML(list_t *list, FILE *html_file)
{
    assert(list);
    assert(html_file);

    fprintf(html_file, "\t<table border=\"1\" style=\"margin:0px auto;\">\n\t\t<tbody>\n");
    fprintf(html_file, "\t\t\t<tr>\n\t\t\t\t<td>i</td>\n");
    for (size_t i = 0; i < list->capacity; i++)
        fprintf(html_file, "\t\t\t\t<td>%lu</td>\n", i);

    fprintf(html_file, "\t\t\t</tr>\n\t\t\t<tr>\n\t\t\t\t<td>data</td>\n");
    for (size_t i = 0; i < list->capacity; i++)
        fprintf(html_file, "\t\t\t\t<td>%lg</td>\n", list->data[i]);
    
    fprintf(html_file, "\t\t\t</tr>\n\t\t\t<tr>\n\t\t\t\t<td>next</td>\n");
    for (size_t i = 0; i < list->capacity; i++)
        fprintf(html_file, "\t\t\t\t<td>%lld</td>\n", (long long int)list->next[i]);

    fprintf(html_file, "\t\t\t</tr>\n\t\t\t<tr>\n\t\t\t\t<td>prev</td>\n");
    for (size_t i = 0; i < list->capacity; i++)
        fprintf(html_file, "\t\t\t\t<td>%lld</td>\n", (long long int)list->prev[i]);

    fprintf(html_file, "\t\t\t</tr>\n\t\t</tbody>\n\t</table>\n");

    return 0;
}

int ListDumpHTML(list_t *list, const char *dot_file_path, const char *img_dir_path, const char *html_file_path, const char *capture)
{
    assert(list);
    assert(dot_file_path);
    assert(img_dir_path);
    assert(html_file_path);
    assert(capture);

    static size_t dump_call_counter = 0;

    FILE *html_file = NULL;

    if(dump_call_counter == 0)
    {
        html_file = fopen(html_file_path, "w");
        assert(html_file);
        fclose(html_file);
    }

    html_file = fopen(html_file_path, "a");
    assert(html_file);



    CreateDigraph(list, dot_file_path);

    char system_msg[100] = "";
    snprintf(system_msg, 100, "dot %s -Tsvg -o %s/%lu.svg\n", dot_file_path, img_dir_path, dump_call_counter);
    //printf("sys_msg = {%s}\n", system_msg);
    system(system_msg);

    fprintf(html_file, "<pre>\n\t<h2>%s</h2>\n", capture);
    fprintf(html_file, "\t<h3>free=%lu, size=%lu, capacity=%lu</h3>\n", list->free, list->size, list->capacity);
    MakeTableHTML(list, html_file);

    fprintf(html_file, "\t<img  src=\"%s/%lu.svg\" alt=\"%s\" width=\"1200px\"/>\n", img_dir_path,dump_call_counter, capture);

    fprintf(html_file, "\t<hr>\n</pre>\n\n");
    fclose(html_file);

    dump_call_counter++;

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