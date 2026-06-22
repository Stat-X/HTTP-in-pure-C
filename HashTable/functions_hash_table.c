#include "..\BST\functions_bst.h"
#include "functions_hash_table.h"
#include <stdio.h>
#include <stdlib.h>


static size_t get_bucket_index(const HashTable *ht, void *key);
static uint64_t hash_decimal(int64_t value);
static uint64_t hash_string(const uint8_t *string);



HashTable* init_hash_table(tree_k_v_types key, tree_k_v_types val, size_t size) {

    if (size == 0) {
        fprintf(stderr, "Size can be gt zero only!!!");
        return NULL;
    }

    switch(key) {
        case DECIMAL: case STRING:
            break;
        default:
            fprintf(stderr, "The key type is not supported!");
            return NULL;
    }
    switch(val) {
        case DECIMAL: case REAL: case STRING:
            break;
        default:
            fprintf(stderr, "The value type is not supported!");
            return NULL;
    }

    HashTable* ht = malloc(sizeof(HashTable));

    if (ht == NULL) {
        return NULL;
    }
    
    ht->types.key_t = key;
    ht->types.val_t = val;
    ht->size_of_table = size;
    ht->buckets = calloc(ht->size_of_table, sizeof(*ht->buckets));

    if (ht->buckets == NULL) {
        free(ht);
        return NULL;
    }

    for (size_t i=0; i<ht->size_of_table; i++) {
        ht->buckets[i] = init_tree(key, val);
        if (ht->buckets[i] == NULL) {

            for (size_t j = 0; j<i; j++) {
                free_tree(ht->buckets[j]);
            }

            free(ht->buckets);
            free(ht);
            return NULL;
        }
    }

    return ht;

}


void insert_to_ht(HashTable* ht, void* key, void* val) {
    if (ht == NULL) {
        fprintf(stderr, "HashTable was not initialized!");
        return;
    }

    size_t indx = get_bucket_index(ht, key);

    insert(ht->buckets[indx], key, val);
}


void del_from_ht(HashTable* ht, void* key) {
    if (ht == NULL) {
        fprintf(stderr, "HashTable was not initialized!");
        return;
    }

    size_t indx = get_bucket_index(ht, key);

    del(ht->buckets[indx], key);
}


tree_node* find_element_in_table(HashTable* ht, void* key) {
     if (ht == NULL) {
        fprintf(stderr, "HashTable was not initialized!");
        return NULL;
    }

    size_t indx = get_bucket_index(ht, key);

    return find_element(ht->buckets[indx], key);
}

_Bool element_is_in_table(HashTable* ht, void* key) {
    if (ht == NULL) {
        fprintf(stderr, "HashTable was not initialized!");
        return 0;
    }

    size_t indx = get_bucket_index(ht, key);

    return element_is_in_tree(ht->buckets[indx], key);
}

void free_table(HashTable* ht) {

    if (ht == NULL)
        return;

    for (size_t i = 0; i<ht->size_of_table; i++) {
        free_tree(ht->buckets[i]);
    }
    free(ht->buckets);
    free(ht);
}



static size_t get_bucket_index(
    const HashTable *ht,
    void *key)
{
    uint64_t hash;

    switch (ht->types.key_t) {
        case DECIMAL:
            hash = hash_decimal((int64_t)(intptr_t)key);
            break;

        case STRING:
            hash = hash_string((const uint8_t *)key);
            break;

        default:
            return 0;
    }

    return (size_t)(hash % ht->size_of_table);


    
}


static uint64_t hash_decimal(int64_t value)
{
    uint64_t hash = (uint64_t)value;

    hash ^= hash >> 30;
    hash *= UINT64_C(0xbf58476d1ce4e5b9);
    hash ^= hash >> 27;
    hash *= UINT64_C(0x94d049bb133111eb);
    hash ^= hash >> 31;

    return hash;
}


static uint64_t hash_string(const uint8_t *string)
{
    uint64_t hash = UINT64_C(14695981039346656037);

    while (*string != '\0') {
        hash ^= *string;
        hash *= UINT64_C(1099511628211);
        string++;
    }

    return hash;
}