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


Node* add_node(Node* parent, uint64_t value) {
    if (parent == NULL) {
        return create_node(value);
    }

    if (value == parent->value) {
        increment_value(parent);
        return parent;
    }

    if (value < parent->value) {
        if (parent->less == NULL) {
            parent->less = create_node(value);
        } else {
            parent->less = add_node(parent->less, value);
        }
    } else {
        if (parent->more == NULL) {
            parent->more = create_node(value);
        } else {
            parent->more = add_node(parent->more, value);
        }
    }

    return parent;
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