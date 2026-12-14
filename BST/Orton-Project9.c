#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// the purpose of this code sample is to demonstrate the linked binary tree structure...
// for code simplicity, I have not placed the malloc statements in try-catch blocks
// best practice for production code would be to include the malloc statements in try-catch blocks.

// binary tree structs
typedef struct TreeNode
{
	char data;
	struct TreeNode *parent;
	struct TreeNode *leftChild;
	struct TreeNode *rightChild;
} TreeNode;

typedef struct BinaryTree
{
	int nodeCount;
	TreeNode *rootNode;
} BinaryTree;

TreeNode *newNode(char x)
{
	TreeNode *node = malloc(sizeof(TreeNode));
	node->data = x;
	node->parent = NULL;
	node->rightChild = NULL;
	node->leftChild = NULL;
	return node;
}

BinaryTree *newTree()
{
	BinaryTree *tree = malloc(sizeof(BinaryTree));
	tree->rootNode = NULL;
	tree->nodeCount = 0;

	return tree;
}
////////////////////////////

char postfix[100];
int length;
BinaryTree *exprTree;


void getUserInput();
void buildExpressionTree();
void postOrderTraversal();
void preOrderTraversal();
void inOrderTraversal();
void freeMemory();

int isLetter(char ch);

int main()
{
	getUserInput();
	buildExpressionTree();

	//printf("%c", exprTree->rootNode->data);
	//printf("%c", exprTree->rootNode->leftChild->data);
	//printf("%c", exprTree->rootNode->rightChild->data);
	//printf("%c", exprTree->rootNode->rightChild->leftChild->data);
	//printf("%c", exprTree->rootNode->rightChild->rightChild->data);
	//printf("%c", exprTree->rootNode->rightChild->leftChild->parent->data);
	printf("Post Order Traversal: ");
	postOrderTraversal(exprTree->rootNode); printf("\n");
	printf("Pre Order Traversal: ");
	preOrderTraversal(exprTree->rootNode); printf("\n");
	printf("In Order Traversal: ");
	inOrderTraversal(exprTree->rootNode); printf("\n");

	freeMemory(exprTree->rootNode);
	printf("Memory free success");

	return 0;
}

void buildExpressionTree()
{
	TreeNode *stack[100];
	int top = -1;

	char currentToken;
	TreeNode *val1, *val2;

	exprTree = newTree();

	// process each char
	for (int i = 0; i < length; i++) {

		currentToken = postfix[i];
		
		if (isLetter(currentToken)) {
			TreeNode *newVar = newNode(currentToken);
			top++;
			stack[top] = newVar;
		} else {
			TreeNode *newOp = newNode(currentToken);
			val1 = stack[top];
			top--;
			val2 = stack[top];
			top--;

			newOp->leftChild = val2;
			newOp->rightChild = val1;
			val1->parent = newOp;
			val2->parent = newOp;

			top++;
			stack[top] = newOp;
		}
	}

	exprTree->nodeCount = length;
	exprTree->rootNode = stack[0];

}

void postOrderTraversal(TreeNode *node)
{
	if (node == NULL) return;

	postOrderTraversal(node->leftChild);
	postOrderTraversal(node->rightChild);
	printf("%c", node->data);
}

void preOrderTraversal(TreeNode *node)
{
	if (node == NULL) return;

	printf("%c", node->data);
	preOrderTraversal(node->leftChild);
	preOrderTraversal(node->rightChild);

}

void inOrderTraversal(TreeNode *node)
{
	if (node == NULL)
		return;


	inOrderTraversal(node->leftChild);
	printf("%c", node->data);
	/* Playing around with the parentheses problem, not getting even close...
	if (node->data == '+' || node->data == '-')
		printf("(%c%c%c)", node->leftChild->data, node->data, node->rightChild->data);
	else
		printf("%c", node->data);
	*/
	inOrderTraversal(node->rightChild);

}

void freeMemory(TreeNode *node)
{
	if (node == NULL) return;

	// Using postorder traversal so we free the root last.
	freeMemory(node->leftChild);
	freeMemory(node->rightChild);
	printf("Freed dummyNode %c\n", node->data);
	free(node);
	exprTree->nodeCount--;
	printf("Node Count: %d\n", exprTree->nodeCount);
	
	// Feels a bit clunky, but, it works. Probably doing this in main would be better.
	if (exprTree->nodeCount <= 0)
		free(exprTree);
}


void getUserInput()
{
	printf("Supported operations: +,*,-,/ \n");
	printf("Enter a postfix expression in variables a,b,c,d:\n");
	fgets(postfix, sizeof(postfix), stdin); // Read string with spaces

	// Remove trailing newline character from fgets if present
	postfix[strcspn(postfix, "\n")] = '\0';

	length = strlen(postfix); // Calculate length

	printf("You entered: \"%s\"\n", postfix);
	printf("Length of the string: %d\n", length);
}

int isLetter(char ch)
{
	if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z'))
	{
		return 1;
	}
	else
	{
		return 0;
	}
}


