#include <stdint.h>
#include <stdlib.h>

typedef struct Node {
    uint64_t value;
    size_t count;

    struct Node* less;   
    struct Node* more;   
} Node;

void increment_value(Node* node){
    if(node == NULL) return;
    node->count++;
}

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

    if(value == parrent->value){
        increment_value(parrent);
        return;
    } 

    Node* node;
    if(value < parrent->value) node = parrent->less;
    else node = parrent->more;

    if(node == NULL) node = create_node(value);
    else add_node(node, value);
}

void free_tree(Node* root) {
    if (root == NULL) return;       

    free_tree(root->less);
    free_tree(root->more);

    free(root);
}

size_t get_duplicate_pairs(Node* node) {
    if (node == NULL) return 0;

    size_t N = node->count;
    size_t duplicates = N * (N - 1);

    return duplicates
         + get_duplicate_pairs(node->less)
         + get_duplicate_pairs(node->more);
}