#ifndef FUNCTIONS_HASH_TABLE_H
#define FUNCTIONS_HASH_TABLE_H

#include "structs_hash_table.h"

HashTable* init_hash_table(tree_k_v_types key, tree_k_v_types val, size_t size);
tree_node* find_element_in_table(HashTable* ht, void* key);
_Bool element_is_in_table(HashTable* ht, void* key);
void insert_to_ht(HashTable* ht, void* key, void* val);
void del_from_ht(HashTable* ht, void* key);
void *decimal(int64_t x);
void *string(uint8_t* x);
void *real(double x);
void free_table(HashTable* ht);

#endif