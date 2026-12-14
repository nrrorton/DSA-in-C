

// Demonstrates queue abstract data structure with underlying array
// Array is fixed size (adjust MAX below)
// In this implementation, front is always the 0 slot in the Array
// rear index is updated
// note that rear + 1 gives the number of elements in the queue

// Can you complete the missing code in enqueue?


#include <stdio.h>
#include <stdlib.h>
#define MAX 10

typedef struct ArrQueue {
	char arr[MAX]; // max stack size is 100;
	int rear;
} ArrQueue;

//initialize queue
ArrQueue *newQueue()
{
	ArrQueue *new = malloc(sizeof(ArrQueue));
	if (new != NULL)
	{
		new->rear = -1; //-1 signifies empty queue
		return new;
	}
	else
	{
		printf("Memory allocation for stack failed!");
		return NULL;
	}
}

//destroy queue - free memory
void destroyQueue(ArrQueue *this)
{
	free(this);
}

int isEmpty(ArrQueue *this)
{
	return (this->rear == -1);
}

int isFull(ArrQueue *this)
{
	return (this->rear == (MAX - 1));
}


void enqueue(ArrQueue *this, char data)
{
	if(isFull(this))
	{
		printf("Queue full, enqueue failed!");
		return;
	}

	this->rear++;
	this->arr[this->rear] = data;
}

char dequeue(ArrQueue *this)
{
	if(isEmpty(this))
	{
		printf("Empty queue, dequeue failed!\n");
		return '\0';
	}

	char data = this->arr[0];

	for (int i = 0; i < this->rear; i++) {
		this->arr[i] = this->arr[i+1];
	}
	this->rear--;


	return data;
}

char peek(ArrQueue *this)
{
	if(isEmpty(this))
	{
		printf("Empty stack, peek failed!\n");
		return '\0';
	}

	char data = this->arr[0];
	return data;
}

void print(ArrQueue *this)
{
	if(isEmpty(this))
	{
		printf("Empty queue, nothing to print\n");
		return;
	}

	printf("*****\n");
	for (int i = 0; i <= this->rear; i++)
	{
		printf("%c \n", this->arr[i]);
	}
	printf("*****\n");
}

int main()
{
	//testing
	ArrQueue *myQueue = newQueue();

	enqueue(myQueue, 'a');
	enqueue(myQueue, 'b');
	enqueue(myQueue, 'c');
	enqueue(myQueue, 'x');
	enqueue(myQueue, 'y');
	enqueue(myQueue, 'z');
	printf("The character %c\n is first in line \n", peek(myQueue));
	printf("The line looks like: \n");
	print(myQueue);
	printf("%c dequeued \n", dequeue(myQueue));
	printf("%c dequeued \n", dequeue(myQueue));
	printf("Now character %c\n is first in line \n", peek(myQueue));
	printf("The line looks like: \n");
	print(myQueue);
	printf("%c dequeued \n", dequeue(myQueue));
	printf("%c dequeued \n", dequeue(myQueue));
	printf("%c dequeued \n", dequeue(myQueue));
	printf("%c dequeued \n", dequeue(myQueue));
	dequeue(myQueue);
	dequeue(myQueue);

	enqueue(myQueue, '1');
	enqueue(myQueue, '2');
	enqueue(myQueue, '3');
	print(myQueue);
	printf("%c dequeued \n", dequeue(myQueue));
	printf("%c dequeued \n", dequeue(myQueue));
	printf("%c dequeued \n", dequeue(myQueue));
	dequeue(myQueue);
	
	destroyQueue(myQueue);
	return 0;
}