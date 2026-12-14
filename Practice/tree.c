#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    int height;
    struct Node *leftChild;
    struct Node *rightChild;
} Node;

typedef struct Tree {
    int nodeCount;
    struct Node *rootNode;
} Tree;


Tree *initTree();
Node *initNode(int x);

void free_node_recursive(Node *nodeToFree);
void free_tree(Tree *treeToFree);

// helper functions
int height(Node *node);
int max(int a, int b);
void update_height(Node *node);
int get_balance(Node *node);

// rotations
Node *rotate_right(Node *y);
Node *rotate_left(Node *x);
Node *rebalance(Node *node);

// AVL operations
// returns 0 if inserted successfully, -1 if insert failed due to duplication of data
int insert(int data, Tree *tree);
Node *insert_node(Node *node, int data, int *status);

// returns 0 if found, -1 if not found
int search(int data, Tree *tree);

// returns 0 if deleted, -1 if deletion fails
int delete(int data, Tree *tree);
Node *delete_node(Node *node, int data, int *status);

// traversals
void pre_order(Node *node);
void in_order(Node *node);
void post_order(Node *node);
void pre_order_root(Tree *tree);
void in_order_root(Tree *tree);
void post_order_root(Tree *tree);
void print_tree(Node *node, int depth);

int main() {

    Tree *tree = initTree();

    for (int i = 1; i <= 10; i++) {
        insert(i, tree);
    }

    print_tree(tree->rootNode, 0);
    printf("Node count: %d, Height: %d\n\n", tree->nodeCount, height(tree->rootNode));

    in_order_root(tree);
    pre_order_root(tree);
    post_order_root(tree);

    // duplicates
    if (insert(5, tree) == -1)
        printf("Insert of 5 failed, already in tree\n");

    // search
    if (search(7, tree) == 0)
        printf("7 found\n");
    if (search(42, tree) == -1)
        printf("42 not found\n");

    // deletes
    printf("\nDeleting 4, 8, and 1\n");
    delete(4, tree);
    delete(8, tree);
    delete(1, tree);

    if (delete(100, tree) == -1)
        printf("Delete of 100 failed, not in tree\n");

    print_tree(tree->rootNode, 0);
    printf("Node count: %d, Height: %d\n\n", tree->nodeCount, height(tree->rootNode));

    in_order_root(tree);

    free_tree(tree);

    return 0;

}

Tree *initTree() {
    Tree *newTree = malloc(sizeof(Tree));
    if (newTree != NULL) {
        newTree->rootNode = NULL;
        newTree->nodeCount = 0;
        return newTree;
    } else {
        printf("Memory allocation error.\n");
        return NULL;
    }
}

Node *initNode(int x) {
    Node *newNode = malloc(sizeof(Node));
    if (newNode != NULL) {
        newNode->data = x;
        newNode->height = 1;
        newNode->leftChild = NULL;
        newNode->rightChild = NULL;
        return newNode;
    } else {
        printf("Memory allocation error.\n");
        return NULL;
    }
}

void free_node_recursive(Node *node) {
    if (node == NULL)
        return;
    free_node_recursive(node->leftChild);
    free_node_recursive(node->rightChild);
    free(node);
}

void free_tree(Tree *tree) {
    if (tree == NULL)
        return;
    free_node_recursive(tree->rootNode);
    free(tree);
}

void update_height(Node *node) {
    node->height = max(height(node->leftChild), height(node->rightChild)) + 1;
}

int search(int data, Tree *tree) {
    Node *currentNode = tree->rootNode;
    while (currentNode != NULL && data != currentNode->data) {
        if (data < currentNode->data)
            currentNode = currentNode->leftChild;
        else
            currentNode = currentNode->rightChild;
    }
    return (currentNode == NULL ? -1 : 0);
}

int max(int a, int b) {
    return (a > b ? a : b);
}

int height(Node *node) {
    if (node == NULL)
        return 0;
    return node->height;
}

int get_balance(Node *node) {
    if (node == NULL)
        return 0;
    return (height(node->leftChild) - height(node->rightChild));
}

int insert(int data, Tree *tree) {
    int status = 0;
    tree->rootNode = insert_node(tree->rootNode, data, &status);
    if (status == 0)
        tree->nodeCount++;
    return status;
}

Node *insert_node(Node *node, int data, int *status) {
    if (node == NULL)
        return initNode(data);

    if (data < node->data) {
        node->leftChild = insert_node(node->leftChild, data, status);
    } else if (data > node->data) {
        node->rightChild = insert_node(node->rightChild, data, status);
    } else {
        *status = -1;
        return node;
    }
    return rebalance(node);
}

int delete(int data, Tree *tree) {
    int status = -1;
    tree->rootNode = delete_node(tree->rootNode, data, &status);

    if (status == 0)
        tree->nodeCount--;
    return status;
}

Node *delete_node(Node *node, int data, int *status) {
    if (node == NULL)
        return NULL;

    if (data < node->data) 
        node->leftChild = delete_node(node->leftChild, data, status);
    else if (data > node->data)
        node->rightChild = delete_node(node->rightChild, data, status);
    else {
        if (node->leftChild == NULL || node->rightChild == NULL) {
            Node *child;
            if (node->leftChild != NULL)
                child = node->leftChild;
            else
                child = node->rightChild;
            free(node);
            *status = 0;
            return child;
        }
        Node *successor = node->rightChild;
        while (successor->leftChild != NULL)
            successor = successor->leftChild;
        node->data = successor->data;
        node->rightChild = delete_node(node->rightChild, successor->data, status);
    }
    return rebalance(node);
}

Node *rebalance(Node *node) {
    update_height(node);
    int balance = get_balance(node);

    if (balance > 1) {
        if (get_balance(node->leftChild) < 0) {
            node->leftChild = rotate_left(node->leftChild);
        } return rotate_right(node);
    } 

    if (balance < -1) {
        if (get_balance(node->rightChild) > 0) {
            node->rightChild = rotate_right(node->rightChild);
        } return rotate_left(node);
    }
    return node;
}

Node *rotate_left(Node *node) {
    Node *y = node->rightChild;
    Node *T2 = y->leftChild;

    y->leftChild = node;
    node->rightChild = T2;

    update_height(node);
    update_height(y);

    return y;
}

Node *rotate_right(Node *node) {
    Node *y = node->leftChild;
    Node *T2 = y->rightChild;

    y->rightChild = node;
    node->leftChild = T2;

    update_height(node);
    update_height(y);

    return y;
}

void print_tree(Node *node, int depth)
{
    if (node == NULL)
        return;

    print_tree(node->rightChild, depth + 1);

    int i;
    for (i = 0; i < depth; i++)
        printf("    ");
    printf("%d\n", node->data);

    print_tree(node->leftChild, depth + 1);
}

void pre_order(Node *node) {
    if (node == NULL)
        return;
    printf("Visiting node %d\n", node->data);
    pre_order(node->leftChild);
    pre_order(node->rightChild);
}

void in_order(Node *node) {
    if (node == NULL)
        return;
    in_order(node->leftChild);
    printf("Visitng node %d\n", node->data);
    in_order(node->rightChild);
}

void post_order(Node *node) {
    if (node == NULL)
        return;
    post_order(node->leftChild);
    post_order(node->rightChild);
    printf("Visiting node %d\n", node->data);
}

void pre_order_root(Tree *tree) {
    if (tree == NULL)
        return;
    printf("Pre-order traversal\n");
    printf("*******************\n");
    pre_order(tree->rootNode);
    printf("*******************\n");
}

void in_order_root(Tree *tree) {
    if (tree == NULL)
        return;
    printf("In-order traversal\n");
    printf("*******************\n");
    in_order(tree->rootNode);
    printf("*******************\n");
}

void post_order_root(Tree *tree) {
    if (tree == NULL)
        return;
    printf("Post-order traversal\n");
    printf("*******************\n");
    post_order(tree->rootNode);
    printf("*******************\n");
}
