
#include <stdio.h>
#include <stdlib.h>
// the purpose of this code sample is to demonstrate the linked list structure...
// for code simplicity, I have not placed the malloc statements in try-catch blocks
// best practice for production code would be to include the malloc statements in try-catch blocks.

typedef struct ListNode ListNode;
typedef struct LinkedList LinkedList;

typedef struct ListNode
{
	int data;         //could use void pointer here to handle generic data
	ListNode* prev;
	ListNode* next;
} ListNode;

typedef struct LinkedList
{
	int N;
	ListNode* start;
	ListNode* end;
	// start and end never change.
	// They are dummy nodes.
} LinkedList;

/************/
// function protoyptes
//constructors
ListNode* initNode(int dataValue);
LinkedList* newList();
void freeList(LinkedList *list);
//helper boolean functions
int isEmpty(LinkedList *list);
int isValidIndex(LinkedList *list, int index);
// list operations
ListNode *getNode(LinkedList *list, int index);
void insertAt(LinkedList *list, int index, int data);
int  retrieveAt(LinkedList *list, int index);
void replaceAt(LinkedList *list, int index, int data);
int removeAt(LinkedList *list, int index);
void reverse(LinkedList *list);

// sort
void selectionSort(LinkedList *list);
void ms(LinkedList *list, int start, int end);
void mergeSort(LinkedList *list);
void move(ListNode *nodeToMove, ListNode *newLocation);

//print
void printList(LinkedList *list);

// constructors
ListNode* initNode(int dataValue)
{
	ListNode* node = malloc(sizeof(ListNode));
	node->data = dataValue;
	node->prev = NULL;
	node->next = NULL;
	return node;
}

LinkedList* newList()
{
	LinkedList* list = malloc(sizeof(LinkedList));
	list->N = 0;
	list->start = initNode(0);
	list->end = initNode(0);
	list->start->next = list->end;
	list->end->prev = list->start;
	return list;
}

void freeList(LinkedList *list)
{
	while (!isEmpty(list))
		removeAt(list, 0);
	free(list->start);
	free(list->end);
	free(list);
}

// boolean helpers
int isEmpty(LinkedList *list)
{
	return (list->N == 0);
}

int isValidIndex(LinkedList *list, int index)
{
	return (index >= 0 && index < list->N);
}

// calling getNode with index -1 gives the start dummy node
// also index N gives end dummy ndoe
ListNode *getNode(LinkedList *list, int index)
{
	if (index < -1 || index > list->N)
		return NULL;

	ListNode* current = list->start;

	for (int i = 0; i <= index; i++) {
		current = current->next;
	}
	return current;
}

// list operations
void insertAt(LinkedList *list, int index, int data)
{
	if (index < 0 || index > list->N)
	{
		printf("Invalid index to insert at. \n");
		return;
	}

	ListNode* new_node = initNode(data);
	ListNode* current = list->start;

	if (isEmpty(list)) {
		list->start->next = new_node;
		list->end->prev = new_node;
		new_node->prev = list->start;
		new_node->next = list->end;
		list->N++;
		return;
	}

	for (int i = 0; i <= index; i++) {
		current = current->next;
	}
	new_node->next = current;
	new_node->prev = current->prev;
	new_node->prev->next = new_node;
	current->prev = new_node;
	list->N++;
}


int retrieveAt(LinkedList *list, int index)
{
	if (!isValidIndex(list, index))
	{
		printf("Error: index out of range \n");
		return -1;
	}

	return getNode(list, index)->data;
}

void replaceAt(LinkedList *list, int index, int dataValue)
{
	if (!isValidIndex(list, index))
	{
		printf("Error: index out of range \n");
	}

	getNode(list, index)->data = dataValue;
}

int removeAt(LinkedList *list, int index)
{
	if (!isValidIndex(list, index))
	{
		printf("Error: index out of range \n");
		return -1;
	}

	ListNode *priorNode = getNode(list, index - 1);
	ListNode *temp = priorNode->next;
	int result = priorNode->next->data;
	priorNode->next = priorNode->next->next;
	temp->next->prev = priorNode;
	list->N--;
	free(temp);

	return result;
}

void reverse(LinkedList *list)
{
	ListNode* current = list->start;
	ListNode *temp_new_node = NULL;
	ListNode* original_first = current->next;
	ListNode* original_last = list->end->prev;

	while (current != NULL) {
		temp_new_node = current->next;
		current->next = current->prev;
		current->prev = temp_new_node;
		current = temp_new_node;
	}
	list->start->next = original_last;
	list->end->prev = original_first;
}



// what's wrong with the code below?
void selectionSort(LinkedList *list)
{
	int i, j, k, temp;

	for(i = 0; i < list->N - 1; i++)
	{
		k = i;                       // k keeps tracks of the index of the minimum value
		for(j = i + 1; j < list->N; j++)  // Scan forward from i + 1 and find the minimum value
		{
			if (retrieveAt(list, j) < retrieveAt(list, k))
				k = j;                     // If found an index with smaller array value, record it
		}
		if (k > i)                   // Swap the array values in position k and i
		{
			temp = retrieveAt(list, k);
			replaceAt(list, k,  retrieveAt(list,i));
			replaceAt(list, i, temp);
		}
	}
}


void move(ListNode *nodeToMove, ListNode *newLocation)
{
	// missing code

}


void ms(LinkedList *list, int start, int end)
{
	if (start >= end)
		return;

	// missing code
}


void mergeSort(LinkedList *list)
{
	ms(list, 0, list->N-1);
}



void printList(LinkedList *list)
{
	printf("***********\n");
	ListNode *iterator = list->start;

	for (int i = 0; i < list->N; i++)
	{
		iterator = iterator->next;
		printf("%d \n", iterator->data);
	}
	printf("***********\n");
}


int main()
{
	LinkedList *my = newList();
	insertAt(my, 0, 1);
	insertAt(my, 0, 2);
	insertAt(my, 0, 3);
	insertAt(my, 0, 4);
	insertAt(my, 1, 5);
	printList(my);
	insertAt(my, my->N, 6);
	printList(my);
	insertAt(my, 4, 7);
	printList(my);
	reverse(my);
	printList(my);
	printf("%d\n", retrieveAt(my, 0));
	printf("%d\n", retrieveAt(my, -1));
	printf("%d\n", retrieveAt(my, my->N));
	printf("%d\n", retrieveAt(my, my->N - 1));
	printf("%d\n", retrieveAt(my, 4));
	replaceAt(my, 4, 1000);
	printList(my);
	removeAt(my, 0);
	removeAt(my, 3);
	printList(my);
//	mergeSort(my);
	printList(my);
	freeList(my);

	return 0;
}