#pragma once
#include <stdio.h>
#include <stdint.h>

#include "Tree.h"

#define MAX_TABLE_NAME 256
#define MAX_TABLE_ROWS 100
#define MAX_TABLE_COLS 100

typedef struct {
    uint64_t ID;
    unsigned char name[MAX_TABLE_NAME];
    uint32_t rows;
    uint32_t cols;
    unsigned char **data;

    TreeNode *root; 
} Table;

//Creamos una tabla generica vacia con el fin de posteriormente llenarla con datos
void _create_table(const unsigned char *name, uint32_t rows, uint32_t cols, Table *table);
void _delete_table(Table *table, const char *name);
void _update_table(Table *table, const char *name);
void _search_table(Table *table, uint64_t ID);

void CREATE(void (*callback)(const unsigned char *name, uint32_t rows, uint32_t cols), const unsigned char *name, uint32_t rows, uint32_t cols);
void DELETE(void (*callback)(Table *table, const char *name), Table *table, const char *name);
void UPDATE(void (*callback)(Table *table, const char *name), Table *table, const char *name);
void SEARCH(void (*callback)(Table *table, uint64_t ID), Table *table, uint64_t ID);

//Funciones auxiliares para la manipulacion de tablas
void _print_table(const Table *table);
void _free_table(Table *table);