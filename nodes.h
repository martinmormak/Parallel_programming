#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>

typedef struct Node
{
    uint64_t value;
    size_t count;

    pthread_mutex_t lock;

    struct Node *less;
    struct Node *more;
} Node;

Node *root = NULL;

void increment_value(Node *node)
{
    if (node == NULL)
        return;
    pthread_mutex_lock(&node->lock);
    node->count++;
    pthread_mutex_unlock(&node->lock);
}

Node *create_node(uint64_t value)
{
    Node *node = (Node *)malloc(sizeof(Node));
    if (!node)
        return NULL;

    node->value = value;
    node->count = 1;
    pthread_mutex_init(&node->lock, NULL);
    node->less = NULL;
    node->more = NULL;

    return node;
}

bool search_tree(uint64_t value)
{
    if (root == NULL)
    {
        root = create_node(value);
        return true;
    }

    Node *current = root;
    Node *parent = NULL;

    while (current != NULL)
    {
        parent = current;

        if (value == current->value)
        {
            increment_value(current);
            return true;
        }
        else if (value < current->value)
        {
            current = current->less;
        }
        else
        {
            current = current->more;
        }
    }


    if (value < parent->value) parent->less = create_node(value);
    else parent->more = create_node(value);

    return false;
}

bool search_tree_with_mirror(uint64_t value)
{

    Node *current = root;
    

    while (current != NULL)
    {
        if (value == current->value)
        {
            increment_value(current);
            return true;
        }
        else if (value < current->value)
        {
            current = current->less;
        }
        else
        {
            current = current->more;
        }
    }

    return false;
}

size_t free_tree(Node *root)
{
    if (root == NULL)
        return 0;

    size_t left_count = free_tree(root->less);
    size_t right_count = free_tree(root->more);

    free(root);

    return 1 + left_count + right_count;
}

size_t get_duplicate_pairs(Node *node)
{
    if (node == NULL)
        return 0;

    size_t N = node->count;
    size_t duplicates = N * (N - 1);

    return duplicates + get_duplicate_pairs(node->less) + get_duplicate_pairs(node->more);
}

void print_tree(const Node *node, int depth)
{
    if (!node)
        return;

    printf("%llu (%zu)\n",
           (unsigned long long)node->value,
           node->count);

    print_tree(node->less, depth + 1);
    printf("\t");

    print_tree(node->more, depth + 1);
    printf("\t");
}

void print_tree_from_root()
{
    print_tree(root, 0);
}