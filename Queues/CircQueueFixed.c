

// Demonstrates queue abstract data structure with underlying array
// Array is fixed size (adjust MAX below)
// circular queue implementation
// we keep track of size and front, rear is inferred from front

#include <stdio.h>
#include <stdlib.h>
#define MAX 10

typedef struct ArrQueue {
	char arr[MAX]; // max stack size is 100;
	int size;
	int front;
} ArrQueue;

//initialize queue
ArrQueue *newQueue()
{
	ArrQueue *new = malloc(sizeof(ArrQueue));
	if (new != NULL)
	{
		new->size = 0;
		new->front = 0;
		return new;
	}
	else
	{
		printf("Memory allocation for stack failed!");
		return NULL;
	}
}


int rear(ArrQueue *this)
{
	return (this->front + this->size - 1) % MAX;
}

//destroy queue - free memory
void destroyQueue(ArrQueue *this)
{
	free(this);
}

int isEmpty(ArrQueue *this)
{
	return (this->size == 0);
}

int isFull(ArrQueue *this)
{
	return (this->size == MAX);
}


void enqueue(ArrQueue *this, char data)
{
	if(isFull(this))
	{
		printf("Queue full, enqueue failed! \n");
		return;
	}

	int new_index = (rear(this) + 1) % MAX;
	this->arr[new_index] = data;
	this->size++;
}

char dequeue(ArrQueue *this)
{
	if(isEmpty(this))
	{
		printf("Empty queue, dequeue failed!\n");
		return '\0';
	}

	char data = this->arr[this->front];
	this->front = (this->front + 1) % MAX;
	this->size--;
	return data;
}

char peek(ArrQueue *this)
{
	if(isEmpty(this))
	{
		printf("Empty queue, peek failed!\n");
		return '\0';
	}

	char data = this->arr[this->front];
	return data;
}


void print(ArrQueue *this)
{
	if(isEmpty(this))
	{
		printf("Empty queue, nothing to print\n");
		return;
	}

	/*
	printf("*****\n");
	int index = this->front;
	for (int i = 0; i < this->size; i++)
	{
		printf("%c \n", this->arr[index]);
		index = (index + 1) % MAX;
	}
	printf("*****\n");*/
}

int main()
{
	//testing
	ArrQueue *myQueue = newQueue();

	
	enqueue(myQueue, 'a');
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	enqueue(myQueue, 'b');
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	enqueue(myQueue, 'c');
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	enqueue(myQueue, 'x');
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	enqueue(myQueue, 'y');
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	enqueue(myQueue, 'z');
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	enqueue(myQueue, 't');
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));

	print(myQueue);


	printf("%c dequeued \n", dequeue(myQueue));
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	printf("%c dequeued \n", dequeue(myQueue));
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	printf("%c dequeued \n", dequeue(myQueue));
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	printf("%c dequeued \n", dequeue(myQueue));
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	print(myQueue);
	enqueue(myQueue, 't');
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	enqueue(myQueue, 'u');
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	print(myQueue);
	enqueue(myQueue, 'v');
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	print(myQueue);
	printf("%c dequeued \n", dequeue(myQueue));
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	printf("%c dequeued \n", dequeue(myQueue));
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	printf("%c dequeued \n", dequeue(myQueue));
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	printf("%c dequeued \n", dequeue(myQueue));
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	print(myQueue);
	printf("%c dequeued \n", dequeue(myQueue));
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	dequeue(myQueue);

	//enque 6 things again
	enqueue(myQueue, 'a');
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	enqueue(myQueue, 'b');
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	enqueue(myQueue, 'c');
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	enqueue(myQueue, 'x');
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	enqueue(myQueue, 'y');
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	enqueue(myQueue, 'z');
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	print(myQueue);
	
	enqueue(myQueue, 'l');
	printf("%c dequeued \n", dequeue(myQueue));
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	printf("%c dequeued \n", dequeue(myQueue));
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	printf("%c dequeued \n", dequeue(myQueue));
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	printf("%c dequeued \n", dequeue(myQueue));
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	print(myQueue);
	
	enqueue(myQueue, '1');
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	enqueue(myQueue, '2');
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	enqueue(myQueue, '3');
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	enqueue(myQueue, '4');
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	print(myQueue);
	
	printf("%c dequeued \n", dequeue(myQueue));
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	printf("%c dequeued \n", dequeue(myQueue));
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	printf("%c dequeued \n", dequeue(myQueue));
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	printf("%c dequeued \n", dequeue(myQueue));
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	printf("%c dequeued \n", dequeue(myQueue));
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	printf("%c dequeued \n", dequeue(myQueue));
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	
	printf("%c dequeued \n", dequeue(myQueue));
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	
	//enque 6 things again
	enqueue(myQueue, 'a');
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	enqueue(myQueue, 'b');
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	enqueue(myQueue, 'c');
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	enqueue(myQueue, 'x');
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	enqueue(myQueue, 'y');
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	enqueue(myQueue, 'z');
	printf("size: %d, front: %d, rear  %d \n", myQueue->size, myQueue->front, rear(myQueue));
	print(myQueue);
	
	return 0;
}