#include "List.h"

list_err_t ListVerify(list_t *list)
{
    if(list == NULL)
        return LIST_NULLPTR;
    
    if(list->data == NULL)
        return LIST_DATA_NULLPTR;
    
    if(list->next == NULL)
        return LIST_NEXT_NULLPTR;
    
    if(list->prev == NULL)
        return LIST_PREV_NULLPTR;
    
    if (list->capacity  < 2 + list->size    ||
        list->capacity  < 2 + list->next[0] ||
        list->capacity  < 2 + list->prev[0] ||
        list->capacity  < 2 + list->free)
        return LIST_WRONG_SIZES;

    if(!isnan(list->data[0]))
        return LIST_LEFT_ATTACK;
    
    if(!isnan(list->data[list->capacity - 1]))
        return LIST_RIGHT_ATTACK;

    size_t phys_i = list->next[0];
    for (size_t log_i = 0; phys_i != MINUS_ONE; phys_i = list->next[log_i], log_i++)
    {
        if(phys_i > list->capacity || log_i > list->capacity)
            return LIST_WRONG_NEXT_SEQ;
    }

    return LIST_NO_ERR;
}

list_err_t ListInit(list_t *list, size_t init_size)
{
    if(list == NULL)
        return LIST_NULLPTR;

    if(init_size == 0)
        init_size++;
    
    list->capacity = init_size + 2;

    list->data = (double *)calloc(list->capacity, sizeof(double));
    if(list->data == NULL)
        return LIST_DATA_NULLPTR;
    
    list->next = (size_t *)calloc(list->capacity, sizeof(double));
    if(list->next == NULL)
        return LIST_NEXT_NULLPTR;
    
    list->prev = (size_t *)calloc(list->capacity, sizeof(double));
    if(list->prev == NULL)
        return LIST_PREV_NULLPTR;

    list->size = 0;

    list->data[0] = NAN;
    list->data[list->capacity - 1] = NAN;

    list->next[0] = list->prev[0] = 0;
    

    for (size_t i = 1; i < list->capacity; i++)
    {
        list->next[i] = i + 1;
        list->prev[i] = MINUS_ONE;
    }

    //list->prev[1] = 0;

    list->next[list->capacity - 2] = MINUS_ONE;
    list->next[list->capacity - 1] = MINUS_ONE;
    list->free = 1;


    return ListVerify(list);
}

list_err_t ListRealloc(list_t *list, size_t new_capacity)
{
    list_err_t list_err = ListVerify(list);
    if(list_err)
        return list_err;
    
    if(new_capacity < 2)
        new_capacity = 3;

    else if(new_capacity < list->capacity)
        new_capacity++;

    list->data = (double *)realloc(list->data, sizeof(double) * new_capacity);
    if(list->data == NULL)
        return LIST_DATA_NULLPTR;
    
    list->next[list->capacity - 2] = list->capacity - 1;
    
    list->next = (size_t *)realloc(list->next, sizeof(size_t) * new_capacity * 2);
    if(list->data == NULL)
        return LIST_NEXT_NULLPTR;
    
    list->prev = (size_t *)realloc(list->prev, sizeof(size_t) * new_capacity * 2);
    if(list->data == NULL)
        return LIST_PREV_NULLPTR;

    for (size_t i = list->capacity - 1; i < new_capacity; i++)
    {
        list->data[i] = 0;
        list->next[i] = i + 1;
        list->prev[i] = MINUS_ONE;
    }

    list->data[new_capacity - 1] = NAN;
    list->next[new_capacity - 2] = MINUS_ONE;
    list->next[new_capacity - 1] = MINUS_ONE;

    if(list->free == MINUS_ONE || new_capacity < list->capacity)
        list->free = new_capacity - 2;

    list->capacity = new_capacity;

    return ListVerify(list);
}

list_err_t ListInsertBefore(list_t *list, size_t ins_pos, double insert_val)
{
    list_err_t list_err = ListVerify(list);
    if(list_err)
        return list_err;
    
    if(2 + ins_pos >= list->capacity)
        list_err = ListRealloc(list, ins_pos + 2);
    
    else if(2 + list->size >= list->capacity || list->free == MINUS_ONE)
        list_err = ListRealloc(list, 2 * (list->capacity + 2));

    if(list_err)
        return list_err;

    const size_t new_free = list->next[list->free];

    list->data[list->free] = insert_val;
    list->next[list->free] = ins_pos;
    list->prev[list->free] = list->prev[ins_pos];
    list->next[list->prev[ins_pos]] = list->free;
    list->prev[ins_pos] = list->free;

    list->free = new_free;

    return LIST_NO_ERR;
}

list_err_t ListInsertAfter(list_t *list, size_t ins_pos, double insert_val)
{
    list_err_t list_err = ListVerify(list);
    if(list_err)
        return list_err;
    
    if(2 + ins_pos >= list->capacity)
        list_err = ListRealloc(list, ins_pos + 2);
    
    else if(2 + list->size >= list->capacity || list->free == MINUS_ONE)
        list_err = ListRealloc(list, 2 * (list->capacity + 2));

    if(list_err)
        return list_err;

    list->data[list->free] = insert_val;
    
    //list->next[list->prev[ins_pos]] = ins_pos;
    const size_t new_free = list->next[list->free];

    list->prev[list->next[ins_pos]] = list->free;
    list->next[list->free] = list->next[ins_pos];
    list->prev[list->free] = ins_pos;
    list->next[ins_pos] = list->free;
    list->free = new_free;

    return ListVerify(list);
}

list_err_t ListDelete(list_t *list, size_t del_pos)
{
    list_err_t list_err = ListVerify(list);
    if(list_err)
        return list_err;

    if(del_pos > list->capacity)
        return LIST_DELETE_FROM_EMPTY;

    list->data[del_pos] = 0;
    list->next[list->prev[del_pos]] = list->next[del_pos];
    list->prev[list->next[del_pos]] = list->prev[del_pos];

    list->prev[del_pos] = MINUS_ONE;
    list->next[del_pos] = list->free;
    list->free = del_pos;

    return ListVerify(list);
}

list_err_t ListDestroy(list_t *list)
{
    list_err_t list_err = ListVerify(list);

    if(list_err == LIST_NULLPTR)
        return LIST_NULLPTR;
    
    if(list_err != LIST_DATA_NULLPTR)
    {
        free(list->data);
        list->data = NULL;
    }

    if(list_err != LIST_NEXT_NULLPTR)
    {
        free(list->next);
        list->next = NULL;
    }

    if(list_err != LIST_PREV_NULLPTR)
    {
        free(list->prev);
        list->prev = NULL;
    }

    list->capacity = list->size = 0;
    list->free = MINUS_ONE;

    return list_err;
}
