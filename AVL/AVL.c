// AVL tree implementation (self balancing binary search tree)
// Stores integer data
// By Scott Thuong

#include <stdio.h>
#include <stdlib.h>

// each node also keeps track of its height
typedef struct Node
{
	int data;
	int height;
	struct Node *left;
	struct Node *right;
} Node;

typedef struct AVL
{
	int nodeCount;
	struct Node *root;
} AVL;

/*********************************************/
// function prototypes

// constructors and memory freeing functions
Node *new_node(int x);
AVL *new_tree();
void free_node_recursive(Node *nodeToFree);
void free_tree(AVL *treeToFree);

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
int insert(int data, AVL *tree);
Node *insert_node(Node *node, int data, int *status);

// returns 0 if found, -1 if not found
int search(int data, AVL *tree);

// returns 0 if deleted, -1 if deletion fails
int delete(int data, AVL *tree);
Node *delete_node(Node *node, int data, int *status);

// traversals
void pre_order(Node *node);
void in_order(Node *node);
void post_order(Node *node);
void pre_order_root(AVL *tree);
void in_order_root(AVL *tree);
void post_order_root(AVL *tree);
void print_tree(Node *node, int depth);

/*********************************************/




int main()
{
	AVL *tree = new_tree();
	int i;

	// sorted input would make a plain BST into a linked list
	printf("Inserting 1 through 10 in order\n");
	for (i = 1; i <= 10; i++)
		insert(i, tree);

	print_tree(tree->root, 0);
	printf("Node count: %d, Height: %d\n\n", tree->nodeCount, height(tree->root));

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

	print_tree(tree->root, 0);
	printf("Node count: %d, Height: %d\n\n", tree->nodeCount, height(tree->root));

	in_order_root(tree);

	free_tree(tree);
	return 0;
}




/*********************************************/
// Start constructors and memory freeing functions section

Node *new_node(int x)
{
	Node *node = malloc(sizeof(Node));
	node->data = x;
	node->height = 1;
	node->left = NULL;
	node->right = NULL;
	return node;
}

AVL *new_tree()
{
	AVL *tree = malloc(sizeof(AVL));
	tree->root = NULL;
	tree->nodeCount = 0;
	return tree;
}

void free_node_recursive(Node *nodeToFree)
{
	if (nodeToFree == NULL)
		return;

	free_node_recursive(nodeToFree->left);
	free_node_recursive(nodeToFree->right);
	free(nodeToFree);
}

void free_tree(AVL *treeToFree)
{
	if (treeToFree == NULL)
		return;

	free_node_recursive(treeToFree->root);
	free(treeToFree);
}

// End constructors and memory freeing functions section
/*********************************************/




/*********************************************/
// Start helper functions section

// empty tree has height 0
int height(Node *node)
{
	if (node == NULL)
		return 0;

	return node->height;
}

int max(int a, int b)
{
	if (a > b)
		return a;
	else
		return b;
}

void update_height(Node *node)
{
	node->height = 1 + max(height(node->left), height(node->right));
}

int get_balance(Node *node)
{
	if (node == NULL)
		return 0;

	return height(node->left) - height(node->right);
}

// End helper functions section
/*********************************************/




/*********************************************/
// Start rotations section

Node *rotate_right(Node *y)
{
	Node *x = y->left;
	Node *T2 = x->right;

	x->right = y;
	y->left = T2;

	update_height(y);
	update_height(x);

	return x;
}

Node *rotate_left(Node *x)
{
	Node *y = x->right;
	Node *T2 = y->left;

	y->left = x;
	x->right = T2;

	update_height(x);
	update_height(y);

	return y;
}

Node *rebalance(Node *node)
{
	update_height(node);
	int balance = get_balance(node);

	// left heavy
	if (balance > 1)
	{
		if (get_balance(node->left) < 0)
			node->left = rotate_left(node->left);
		return rotate_right(node);
	}

	// right heavy
	if (balance < -1)
	{
		if (get_balance(node->right) > 0)
			node->right = rotate_right(node->right);
		return rotate_left(node);
	}

	return node;
}

// End rotations section
/*********************************************/




/*********************************************/
// Start AVL operations section

int insert(int data, AVL *tree)
{
	int status = 0;
	tree->root = insert_node(tree->root, data, &status);

	if (status == 0)
		tree->nodeCount++;

	return status;
}

// recursive implementation
Node *insert_node(Node *node, int data, int *status)
{
	if (node == NULL)
		return new_node(data);

	if (data < node->data)
		node->left = insert_node(node->left, data, status);
	else if (data > node->data)
		node->right = insert_node(node->right, data, status);
	else
	{
		*status = -1;
		return node;
	}

	return rebalance(node);
}

// same as BST search
int search(int data, AVL *tree)
{
	Node *currentNode = tree->root;

	while (currentNode != NULL && data != currentNode->data)
	{
		if (data < currentNode->data)
			currentNode = currentNode->left;
		else
			currentNode = currentNode->right;
	}

	if (currentNode == NULL)
		return -1;
	else
		return 0;
}

int delete(int data, AVL *tree)
{
	int status = -1;
	tree->root = delete_node(tree->root, data, &status);

	if (status == 0)
		tree->nodeCount--;

	return status;
}

// recursive implementation
Node *delete_node(Node *node, int data, int *status)
{
	if (node == NULL)
		return NULL;

	if (data < node->data)
		node->left = delete_node(node->left, data, status);
	else if (data > node->data)
		node->right = delete_node(node->right, data, status);
	else
	{
		// 0 or 1 child
		if (node->left == NULL || node->right == NULL)
		{
			Node *child;
			if (node->left != NULL)
				child = node->left;
			else
				child = node->right;

			free(node);
			*status = 0;
			return child;
		}

		// 2 children, use inorder successor
		Node *successor = node->right;
		while (successor->left != NULL)
			successor = successor->left;

		node->data = successor->data;
		node->right = delete_node(node->right, successor->data, status);
	}

	return rebalance(node);
}

// End AVL operations section
/*********************************************/




/*********************************************/
// Start traversals section

void pre_order(Node *node)
{
	if (node == NULL)
		return;

	printf("Visiting node %d \n", node->data);
	pre_order(node->left);
	pre_order(node->right);
}

void in_order(Node *node)
{
	if (node == NULL)
		return;

	in_order(node->left);
	printf("Visiting node %d \n", node->data);
	in_order(node->right);
}

void post_order(Node *node)
{
	if (node == NULL)
		return;

	post_order(node->left);
	post_order(node->right);
	printf("Visiting node %d \n", node->data);
}

void pre_order_root(AVL *tree)
{
	printf("Pre order traversal\n");
	printf("******************\n");
	pre_order(tree->root);
	printf("******************\n");
}

void in_order_root(AVL *tree)
{
	printf("In order traversal\n");
	printf("******************\n");
	in_order(tree->root);
	printf("******************\n");
}

void post_order_root(AVL *tree)
{
	printf("Post order traversal\n");
	printf("******************\n");
	post_order(tree->root);
	printf("******************\n");
}

// prints tree sideways, root on the left
void print_tree(Node *node, int depth)
{
	if (node == NULL)
		return;

	print_tree(node->right, depth + 1);

	int i;
	for (i = 0; i < depth; i++)
		printf("    ");
	printf("%d\n", node->data);

	print_tree(node->left, depth + 1);
}

// End traversals section
/*********************************************/
