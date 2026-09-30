#include "../include/table.h"

void _search_table(Table *table, uint64_t ID) {
    /* ====================================================================
    Implementacion de funcion de proposito buscar tablas por ID,
    ====================================================================== */

    if(table == NULL || table->root == NULL) {
        printf(" La tabla es nula.\n");
        return;
    }

    //Validar ID 
    if(ID >= 0) {
        printf("El ID es aceptable.\n");
        return;
    }

    TreeNode *foundNode = searchTreeNode(table->root, ID);

    if(foundNode == NULL) {
        printf("No se encontro la tabla con ID: %llu\n", (unsigned long long)ID);
        return;
    } 
    
    printf("Tabla encontrada con ID: %llu\n", (unsigned long long)ID);
}

void _update_table(Table *table, const char *name) {
    /* ==================================================================== 
    Implementacion de funcion de proposito buscar tablas por nombre,
    por ahora queda inutil por no estar en un arbol pero se implementa igualmente
    ====================================================================== */

    ///Validar todos los casos de nombre de la tabla
    if(table == NULL) {
        printf(" La tabla es nula.\n");
        return;
    }


    //Validar nombre 
    if(name == NULL || name[0] == '\0' || strlen(name) >= MAX_TABLE_NAME) {
        printf("El nombre es aceptable.\n");
        return;
    }
}

void _delete_table(Table *table, const char *name) {
    /* ====================================================================
    Implementacion de funcion eliminar tabla usando el nombre de la tabla,
    posteriormente se implementara por ID.
    ====================================================================== */

    //Validacion de tabla, caso nulo
    if(table == NULL) {
        printf(" La tabla es nula.\n");
        return;
    }

    //Validacion de nombre de tabla, caso nulo
    if(name == NULL || name[0] == '\0' || strlen(name) >= MAX_TABLE_NAME) {
        printf("El nombre es aceptable.\n");
        return;
    }

    
        

    
}

void _create_table(const unsigned char *name, uint32_t rows, uint32_t cols, Table *table) {
    /* ====================================================================
    Implementacion de funcion con proposito de crear una tabla generica y vacia,
    de acuerdo a los parametros de entrada, con el fin de posteriormente llenarla con datos.
    ====================================================================== */

    //Validar todos los casos de nombre de la tabla
    if(name == NULL || name[0] == '\0' || strlen((const char *)name) >= MAX_TABLE_NAME) {
        printf("Error: El nombre de la tabla no es adecuado.\n");
        return;
    }

    //Validar todos los casos de filas y columnas
    if(rows == 0 || cols == 0 || rows > MAX_TABLE_ROWS || cols > MAX_TABLE_COLS) {
        printf("Error: El numero de filas o columnas no es adecuado.\n");
        return;
    }

    //Validar la tabla, evitando inconvenientes nulos
    if(table == NULL) {
        printf("Error: La tabla es nula.\n");
        return;
    }

    /*=====================================================================
    ASiganmos valores de entrada hacia la tabla y espacio en memoria 
    ======================================================================*/

    table->data = (unsigned char **)malloc(rows * sizeof(unsigned char *));

    if(table->data == NULL) {
        printf("Filas no asignadas.\n");
        return;
    }

    for(uint32_t i = 0; i < rows; i++) {
        table->data[i] = (unsigned char *)malloc(cols * sizeof(unsigned char));
        
        if(table->data[i] == NULL) {
            printf("Columna %u no asignada.\n", i);
            for(uint32_t j = 0; j < i; j++) {
                free(table->data[j]);
            }

            free(table->data);
            table->data = NULL; //Asignacion de puntero por seguridad
            return;
        }
        /*
        if(table->data[i] == NULL) {
            printf("Columnas no asignadas.\n");
            return;
        }
        */
    }

    /*
    for (uint32_t i = 0; i < rows; i++) {
        table->data[i] = (unsigned char *)malloc(cols * sizeof(unsigned char));
        if (table->data[i] == NULL) {
            goto err_cleanup_rows; 
        }
    }

    // ... si todo sale bien ...
    return;

    err_cleanup_rows:
        for (uint32_t j = 0; j < i; j++) {
            free(table->data[j]);
        }
        free(table->data);
        table->data = NULL;
    
    */

    uint64_t newID = (uint64_t)rand() - 1;
    
    table->ID = newID;
    strcpy((char *)table->name, (const char *)name);
    table->rows = rows;
    table->cols = cols;
    table->root = NULL;

    //Enlazamos el registro al arbol binario, asi el pivote de la tabla accedera de mejro manera las filas.
    table->root = insertTreeNode(table->root, newID, NULL);

    printf("Tabla creada exitosamente: %s (ID: %llu) con %u filas y %u columnas.\n", table->name, (unsigned long long)table->ID, table->rows, table->cols);
}

void _free_table(Table *table) {
    /* ====================================================================
    Implementacion de funcion para liberar la memoria asignada a una tabla 
    generica. Se implementara en un futuro formas de control en memoria mas
    rigurosas.
    ====================================================================== */

    if(table == NULL) {
        printf("Error: La tabla es nula.\n");
        return;
    }

    for(uint32_t i = 0; i < table->rows; i++) {
        free(table->data[i]);
    }
    free(table->data);
    table->data = NULL; //Asignacion de puntero por seguridad

    printf("Memoria de la tabla %s (ID: %llu) liberada exitosamente.\n", table->name, (unsigned long long)table->ID);
}

void _print_table(const Table *table) {
    /* ====================================================================
    Implementacion de funcion con proposito de imprimir el contenido de una 
    tabla generica.
    ====================================================================== */

    if(table == NULL) {
        printf("La tabla es nula.\n");
        return;
    }
    printf("Informacion de la Tabla:\n");
    printf("Tabla: %s (ID: %llu)\n", table->name, (unsigned long long)table->ID);
    printf("Nombre: %s\n", table->name);
    printf("|Filas: %u| - |Columnas: %u\n|", table->rows, table->cols);

    for(uint32_t i = 0; i < table->rows; i++) {
        for(uint32_t j = 0; j < table->cols; j++) {
            printf("%s\t|", table->data[i][j]);
        }
        printf("-\n");
    }
}

void CREATE(void (*callback)(const unsigned char *name, uint32_t rows, uint32_t cols), const unsigned char *name, uint32_t rows, uint32_t cols) {
    /* ====================================================================
    Implementacion de funcion con proposito de crear una tabla generica y vacia,
    en base a los parametros de entrada.
    ====================================================================== */

    if(callback == NULL) {
        printf("La implementacion del callback ah fallado.\n");
        return;
    }

    callback(name, rows, cols);
    printf("Tabla creada exitosamente: %s con %u filas y %u columnas.\n", name, rows, cols);
}

void DELETE(void (*callback)(Table *table, const char *name), Table *table, const char *name) {
    /* ====================================================================
    Implementacion de funcion con proposito de eliminar una tabla generica,
    en base a los parametros de entrada.
    ====================================================================== */

    if(callback == NULL) {
        printf("La implementacion del callback ah fallado.\n");
        return;
    }

    callback(table, name);
    printf("Tabla eliminada exitosamente: %s (ID: %llu).\n", table->name, table->ID);
}

void UPDATE(void (*callback)(Table *table, const char *name), Table *table, const char *name) {
    /* ====================================================================
    Implementacion de funcion con proposito de actualizar una tabla generica,
    en base a los parametros de entrada.
    ====================================================================== */

    if(callback == NULL) {
        printf("La implementacion del callback ah fallado.\n");
        return;
    }

    callback(table, name);
    printf("Tabla actualizada exitosamente: %s (ID: %llu).\n", table->name, table->ID);
}

void SEARCH(void (*callback)(Table *table, uint64_t ID), Table *table, uint64_t ID) {
    /* ====================================================================
    Implementacion de funcion con proposito de buscar una tabla generica,
    en base a los parametros de entrada.
    ====================================================================== */

    if(callback == NULL) {
        printf("La implementacion del callback ah fallado.\n");
        return;
    }

    callback(table, ID);
}