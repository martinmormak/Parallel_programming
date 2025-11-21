#include <stdint.h>
#include <stdlib.h>

typedef struct Node {
    uint64_t value;
    size_t count;

    struct Node* less;   
    struct Node* more;   
} Node;


Node* create_node(uint64_t value) {
    Node* node = (Node*)malloc(sizeof(Node));
    if (!node) return NULL;

    node->value = value;
    node->count = 1;
    node->less = NULL;
    node->more = NULL;

    return node;
}


void add_node(Node* parrent, uint64_t value){
    if(value == parrent->value) return;
    
    if (value < parrent->value) parrent->less = create_node(value);
    else                        parrent->more = create_node(value);
}

void free_tree(Node* root) {
    if (root == NULL) return;       

    free_tree(root->less);
    free_tree(root->more);

    free(root);
}