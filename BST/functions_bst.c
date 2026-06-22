#include "functions_bst.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

static tree_node* _new_node(Tree* tree, void* key, void* val);
static void _insert_for_same_keys(tree_node *node, tree_k_v_types val_type, void* val);
static void _insert_value(Tree* tree,tree_node* node, tree_k_v_types key_type,tree_k_v_types val_type,void* key, void* val);
static tree_node* _find_element(tree_node* node, tree_k_v_types key_type, void* key);
static void _free(tree_node* node);
static tree_node *_find_the_bigest_left(tree_node *node);
static tree_node *_find_the_smallest_right(tree_node *node);
static _Bool _has_no_chldrn(tree_node *node);
static _Bool is_root(tree_node* node);
static _Bool _has_one_chld(tree_node *node);


Tree* init_tree(tree_k_v_types key, tree_k_v_types val) {
    switch(key) {
        case DECIMAL: case STRING:
            break;
        default: 
            fprintf(stderr, "\n%s", "The key type ist not supported!");
            return NULL;
    }

    switch(val) {
        case DECIMAL: case STRING: case REAL:
            break;
        default: 
            fprintf(stderr, "\n%s", "The value type ist not supported!");
            return NULL;
    }

    Tree* tree = malloc(sizeof *tree);
    if (tree == NULL) {
        return NULL;
    }

    tree->the_tree_types = malloc(sizeof *tree->the_tree_types);
    if (tree->the_tree_types == NULL) {
        free(tree);
        return NULL;
    }

    tree->the_tree_types->key_t = key;
    tree->the_tree_types->val_t = val;
    tree->root = NULL;

    return tree;
}


void insert(Tree* tree, void* key, void* val) {
    if (tree->root == NULL) {
        tree->root = _new_node(tree, key, val);
        return;
    }

    tree_node* node = tree->root;
    tree_k_v_types key_type = tree->the_tree_types->key_t;
    tree_k_v_types val_type = tree->the_tree_types->val_t;

    _insert_value(tree, node, key_type, val_type, key, val);

}


static tree_node* _new_node(Tree* tree, void* key, void* val) {

    tree_k_v_types key_type = tree->the_tree_types->key_t;
    tree_k_v_types val_type = tree->the_tree_types->val_t;

    tree_node* node = (tree_node*)malloc(sizeof(tree_node));

    switch (key_type) {
        case DECIMAL:
            node->data.key.decimal = (int64_t)key;
            break;
        case STRING:
            node->data.key.string = (uint8_t*)key;
            break;
        }
    
    switch (val_type) {
        case DECIMAL:
            node->data.val.decimal = (int64_t)val;
            break;
        case STRING:
            node->data.val.string = (uint8_t*)val;
            break;
        case REAL:
            node->data.val.real = *(double*)val;
            free((double*)val);
            break;
        }
    
    node ->   left = NULL;
    node ->  right = NULL;
    node -> parent = NULL;

    return node;
     
} 


static void _insert_value(
    Tree* tree,
    tree_node* node, 
    tree_k_v_types key_type,
    tree_k_v_types val_type,
    void* key, void* val) {
    
    switch(key_type) {

        case DECIMAL: {
            int64_t key_to_insert = (int64_t)key;
            if (key_to_insert > node->data.key.decimal) {

                if (node->right == NULL) {
                    node->right = _new_node(tree, key, val);
                    node->right->parent = node;
                    return;
                } else {
                        _insert_value(tree, node->right, key_type, val_type, key, val);
                        return;
                       }
            } 

            else if (key_to_insert < node->data.key.decimal) {
                
                if (node->left == NULL) {
                    node->left = _new_node(tree, key, val);
                    node->left->parent = node;
                    return;
                } else {
                        _insert_value(tree, node->left, key_type, val_type, key, val);
                        return;
                       }

            } else {
                     _insert_for_same_keys(node, val_type, val);
                     return;
                   }
            break;
        }
        
        case STRING: {
            uint8_t* key_to_insert = (uint8_t*)key;
            uint8_t* node_str_key = node->data.key.string;

            if (strcmp((const char*)key_to_insert, (const char*)node_str_key)>0) {

                if (node->right == NULL) {
                    node->right = _new_node(tree, key, val);
                    node->right->parent = node;
                    return;
                } else {
                        _insert_value(tree, node->right, key_type, val_type, key, val);
                        return;
                       }
            } 

            else if (strcmp((const char*)key_to_insert, (const char*)node_str_key)<0) {
                
                if (node->left == NULL) {
                    node->left = _new_node(tree, key, val);
                    node->left->parent = node;
                    return;
                } else {
                        _insert_value(tree, node->left, key_type, val_type, key, val);
                        return;
                       }

            } else {
                     _insert_for_same_keys(node, val_type, val);
                     return;
                   }

            break; 
          }
            
        }

}

static void _insert_for_same_keys(tree_node *node, tree_k_v_types val_type, void* val) {
    switch (val_type) {
        case DECIMAL:
            node->data.val.decimal = (int64_t)val;
            break;
        case STRING:
            node->data.val.string = (uint8_t*)val;
            break;
        case REAL:
            node->data.val.real = *(double*)val;
            free((double*)val);
            break;
        }
}

tree_node* find_element(Tree* tree, void* key) {
    if (tree->root == NULL) {
        //fprintf(stderr, "\n NO ELEMENTS IN THE TREE");
        return NULL;
    }

    tree_node* node = tree->root;
    tree_k_v_types key_type = tree->the_tree_types->key_t;

    return  _find_element(node, key_type, key);
}

_Bool element_is_in_tree(Tree* tree, void* key) {
    return find_element(tree, key) != NULL;
}

static tree_node* _find_element(tree_node* node, tree_k_v_types key_type, void* key) {

     switch (key_type) {
        case DECIMAL: {
            int64_t key_to_find = (int64_t)key;
            int64_t node_key = node->data.key.decimal;

            if (node_key == key_to_find) {
                return node;
            } else {
                if (key_to_find > node_key) {
                    if (node->right == NULL) {
                        fprintf(stderr, "\n NO SUCH ELEMENT IN THE TREE");
                        return NULL;
                    } else {
                        return _find_element(node->right, key_type, key);
                    }
                }
                if (key_to_find < node_key) {
                    if (node->left == NULL) {
                        fprintf(stderr, "\n NO SUCH ELEMENT IN THE TREE");
                        return NULL;
                    } else {
                        return _find_element(node->left, key_type, key);
                    }
                }
            }
            break;
        }

        case STRING:{
            uint8_t* key_to_find = (uint8_t*)key;
            uint8_t* node_key = node->data.key.string;

            if (strcmp(key_to_find, node_key) == 0) {
                return node;
            } else {
                if (strcmp((const char*)key_to_find, (const char*)node_key) > 0) {
                    if (node->right == NULL) {
                        fprintf(stderr, "\n NO SUCH ELEMENT IN THE TREE");
                        return NULL;
                    } else {
                        return _find_element(node->right, key_type, key);
                    }
                }
                if (strcmp((const char*)key_to_find, (const char*)node_key) < 0) {
                    if (node->left == NULL) {
                        fprintf(stderr, "\n NO SUCH ELEMENT IN THE TREE");
                        return NULL;
                    } else {
                        return _find_element(node->left, key_type, key);
                    }
                }

            }

            break;
        }
    }

    return NULL;
    
}

void *decimal(int64_t x) {
    return (void*)x;
}

void *string(uint8_t* x) {
    return (void*)x;
}

void *real(double x) {
    double *f = (double*)malloc(sizeof(double));
    *f = x;
    return (void*)f;
}

void free_tree(Tree* tree) {

    if (tree == NULL)
        return;

    tree_node *node = tree->root;
    _free(node);
    free(tree->the_tree_types);
    free(tree);
}

static void _free(tree_node* node) {

    if (node == NULL)
        return;
    
    _free(node->right);
    _free(node->left);

    free(node);
}


void del(Tree* tree, void* key) {

    if (tree == NULL) {
        fprintf(stderr, "ERROR");
        return;
    }

    tree_node* node_to_del = find_element(tree, key);

    if (node_to_del == NULL) {
        fprintf(stderr, "ERROR");
        return;
    }
       
    if (_has_no_chldrn(node_to_del)) {
        if (!is_root(node_to_del)) {
            tree_node* father = node_to_del->parent;
            if (father->left == node_to_del) {
                father->left = NULL;
                free(node_to_del);
                return;
            } else {
                father->right = NULL;
                free(node_to_del);
                return;
            }
        } else {
            tree->root = NULL;
            free(node_to_del);
            return;
        }
    }


    if (_has_one_chld(node_to_del)) {
        if (!is_root(node_to_del)) {
            tree_node* father_of_deleted = node_to_del->parent;
            tree_node* child_of_deleted = (node_to_del->left != NULL) ? node_to_del->left : node_to_del->right;
            if (father_of_deleted->left == node_to_del) {
                father_of_deleted->left = child_of_deleted;
                child_of_deleted->parent = father_of_deleted;
                free(node_to_del);
                return;
            } else {
                father_of_deleted->right = child_of_deleted;
                child_of_deleted->parent = father_of_deleted;
                free(node_to_del);
                return;
            }
        } else {
            if (node_to_del->left != NULL) {
                tree->root = node_to_del->left ;
                node_to_del->left->parent = NULL;
                free(node_to_del);
                return;
            } else {
                tree->root = node_to_del->right;
                node_to_del->right->parent = NULL;
                free(node_to_del);
                return;
            }
        }
    }


    tree_node *candidate = _find_the_bigest_left(node_to_del);
    node_to_del->data = candidate->data;
    if (candidate->left != NULL) { //candidate->left is a candidate child
        candidate->left->parent = candidate->parent;
        if (candidate->parent->left == candidate) {
            candidate->parent->left = candidate->left;
        } else {candidate->parent->right = candidate->left;}
    } else {
        if (candidate->parent->left == candidate) {
            candidate->parent->left = NULL;
        } else {
            candidate->parent->right = NULL;
        }
    }

    free(candidate);
    return;


}




static tree_node *_find_the_bigest_left(tree_node* node) {

    if (node->left != NULL) {

        node = node->left;

        while (node->right != NULL) {
            node = node->right;
        }
        
        return node;
    } 

    return NULL;
}


static tree_node *_find_the_smallest_right(tree_node* node) {

    if (node->right != NULL) {

        node = node->right;

        while (node->left != NULL) {
            node = node->left;
        }
        
        return node;
    } 

    return NULL;

}

static _Bool _has_no_chldrn(tree_node *node) {
    return (node->right == NULL && node->left == NULL);
}

static _Bool _has_one_chld(tree_node *node) {
    return (node->right == NULL) != (node->left == NULL);
}

static _Bool _has_both_chldrn(tree_node *node) {
    return(node->left != NULL && node->right != NULL);
}

static _Bool is_root(tree_node* node) {
    return node->parent == NULL;
}

