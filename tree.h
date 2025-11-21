size_t TWINS = 0;

Node *root = NULL;

void search (uint64_t cube) {
    if(root == NULL) {
        root = create_node(cube);
        return;
    }

    Node *currentNode = root;
    Node *parrent = root;
    while(currentNode != NULL) {
        if(currentNode->value == cube) {
            TWINS += currentNode->count * 2;
            currentNode->count++;
            return;
        } else if(currentNode->value > cube) {
            parrent = currentNode;
            currentNode = currentNode->less;
        } else {
            parrent = currentNode;
            currentNode = currentNode->more;
        }
    }
    add_node(parrent, cube);
}

void print_tree(const Node* node, int depth) {
    if (!node) return;

    printf("%llu (%zu)\n",
           (unsigned long long)node->value,
           node->count);

    print_tree(node->less, depth + 1);
    printf("\t");

    print_tree(node->more, depth + 1);
    printf("\t");
}

void print_tree_from_root() {
    print_tree(root, 0);
}