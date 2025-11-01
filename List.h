#pragma once

#include <stdio.h>
#include <stdlib.h>
#include "ErrWrgMsg.h"
#include <assert.h>
#include <math.h>
#include <string.h>

#define _LIST_OK_OR_LEAVE(list_err) \
    if(list_err) return list_err

static const size_t MINUS_ONE = (size_t)-1;

typedef struct
{
    double *data;
    size_t *next;
    size_t *prev;

    //size_t head;
    //size_t tail;
    size_t free;

    size_t size;
    size_t capacity;

} list_t;

typedef enum
{
    LIST_NULLPTR = -1,
    LIST_NO_ERR,
    LIST_DATA_NULLPTR,
    LIST_NEXT_NULLPTR,
    LIST_PREV_NULLPTR,
    LIST_LEFT_ATTACK,
    LIST_RIGHT_ATTACK,
    LIST_WRONG_SIZES,
    LIST_WRONG_NEXT_SEQ,
    LIST_DELETE_FROM_EMPTY,
    LIST_DELETE_ZERO_EL,
    INSERT_BEFORE_TO_EMPTY,
    LIST_OVERFLOW

} list_err_t;

int CreateDigraph(list_t *list, const char *output_file_path);
list_err_t ListVerify(list_t *list);
list_err_t ListInit(list_t *list, size_t init_capacity);
list_err_t ListRealloc(list_t *list, size_t new_capacity);
list_err_t ListInsertBefore(list_t *list, size_t ins_pos, double ins_val);
list_err_t ListInsertAfter(list_t *list, size_t ins_pos, double ins_val);
// list_err_t ListInsert(list_t *list, size_t insert_place, double val);

void ListDestroy(list_t *list);
list_err_t ListDelete(list_t *list, size_t del_pos);
int ListDumpHTML(list_t *list, const char *dot_file_path, const char *img_dir_path, const char *html_file_path, const char *capture);
