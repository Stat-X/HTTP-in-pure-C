#ifndef STRUCT_HASH_TABLE_H
#define STRUCT_HASH_TABLE_H


#include <stddef.h>
#include "..\BST\functions_bst.h"


typedef struct HashTable {
    the_tree_types types;
    size_t size_of_table;
    Tree **buckets;
} HashTable;

#endif