#ifndef FUNCTIONS_BST_H
#define FUNCTIONS_BST_H



#include "structs_bst.h"


Tree* init_tree(tree_k_v_types key, tree_k_v_types val);
tree_node* find_element(Tree* tree, void* key);
_Bool element_is_in_tree(Tree* tree, void* key);
void insert(Tree* tree, void* key, void* val);
void del(Tree* tree, void* key);
//void print_list(Tree* tree); // i dont need this, because i won't use it
//void print_tree(Tree* tree);
void *decimal(int64_t x);
void *string(uint8_t* x);
void *real(double x);
void free_tree(Tree* tree);


#endif
