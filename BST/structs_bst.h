#ifndef STRUCTS_BST_H
#define STRUCTS_BST_H

#include <stdint.h>


typedef enum tree_k_v_types {
    DECIMAL,
    STRING,
    REAL
}                                tree_k_v_types;
/*´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´*/
typedef union key_value {
    int64_t decimal;
    uint8_t* string;
    double real;
}                          node_key_value_types;
/*´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´*/
typedef struct node_data {
    node_key_value_types key;
    node_key_value_types val;
}                                     node_data;
/*´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´*/
typedef struct tree_node {
    node_data data;
    struct tree_node *parent;
    struct tree_node *left;
    struct tree_node *right;
}                                     tree_node;
/*´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´*/
typedef struct the_tree_types {
    tree_k_v_types key_t;
    tree_k_v_types val_t;
}                                the_tree_types;
/*´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´*/
typedef struct Tree {
    the_tree_types* the_tree_types;
    tree_node* root;
}                                          Tree;
/*´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´´*/

#endif

