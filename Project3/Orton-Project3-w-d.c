/* 
Building a queue using dummy nodes, only mildly annoyed that
copying over from my without dummy code altered my curly brace placement.
*/

#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    struct Node *next;
    void *data;
} Node;

typedef struct LinkQueue {
    Node *front_dummy;
    Node *rear;
} LinkQueue;

LinkQueue *newQueue();
int is_empty(LinkQueue *queue);
int is_one_element(LinkQueue *queue);
void enqueue(LinkQueue *queue, void *data);
void *dequeue(LinkQueue *queue);
void destroyQueue(LinkQueue *queue);
void *peek(LinkQueue *queue);
// Print method to match your testing
void printIntQueue(LinkQueue *queue);

LinkQueue *newQueue() {

    LinkQueue *queue = malloc(sizeof(LinkQueue));
    if (queue == NULL)
    {
        printf("Memory allocation fail.\n");
        return NULL;
    }
    else
    {
        Node *dummy = malloc(sizeof(Node));
        if (dummy == NULL) {
            printf("Dummy node memory allocation failure.\n");
            free(queue);
            return NULL;
        }
        dummy->next = NULL;
        queue->front_dummy = dummy;
        queue->rear = dummy;
        printf("New Queue Created!\n");
        return queue;
    }
}

int is_empty(LinkQueue *queue) {
    return (queue->front_dummy->next == NULL);
}

int is_one_element(LinkQueue *queue) {
    return (queue->front_dummy->next == queue->rear);
}

// Enqueue is definitely much more simple and clean this way.
void enqueue(LinkQueue *queue, void *data) {

    Node *new_node = malloc(sizeof(Node));
    if (new_node == NULL)
    {
        printf("New Node memory allocation fail.\n");
        return;
    }
    new_node->data = data;
    new_node->next = NULL;
    
    queue->rear->next = new_node;
    queue->rear = new_node;
    return;
}

void *dequeue(LinkQueue *queue) {

    if (is_empty(queue))
    {
        printf("Queue is empty, nothing to remove.\n");
        return NULL;
    }
    void *data = queue->front_dummy->next->data;
    Node *temp = queue->front_dummy->next;

    // Still seems like there's this one edge case I can't avoid...
    if (is_one_element(queue)) {
        queue->rear = queue->front_dummy;
    }

    queue->front_dummy->next = temp->next;
    free(temp);
    return data;
}

void *peek(LinkQueue *queue) {

    if (is_empty(queue)) {
        printf("Queue has no elements, nothing to peek at.\n");
        return NULL;
    }
    return (queue->front_dummy->next->data);
}

void destroyQueue(LinkQueue *queue) {

    while (!is_empty(queue))
    {
        dequeue(queue);
    }
    free(queue->front_dummy);
    free(queue);
}

// Print method to match your tests
void printIntQueue(LinkQueue *queue) {

    Node *iterator = queue->front_dummy->next;

    printf("=====\n");
    while (iterator != NULL)
    {
        printf("%d \n", *((int *)iterator->data));
        iterator = iterator->next;
    }
    printf("=====\n");
}

int main() {

    LinkQueue *myQueue = newQueue();

    int a = 5;
    int b = 7;
    int c = 9;
    int d = 1;

    enqueue(myQueue, &a);
    enqueue(myQueue, &b);
    enqueue(myQueue, &c);
    enqueue(myQueue, &d);

    printIntQueue(myQueue);

    printf("%d \n", *((int *)dequeue(myQueue)));
    printf("%d \n", *((int *)dequeue(myQueue)));
    printf("%d \n", *((int *)dequeue(myQueue)));

    printIntQueue(myQueue);

    printf("%d \n", *((int *)dequeue(myQueue)));

    dequeue(myQueue);
    dequeue(myQueue);

    char x = 'x';
    char y = 'y';
    char z = 'z';

    enqueue(myQueue, &x);
    enqueue(myQueue, &y);
    enqueue(myQueue, &z);

    printf("%c \n", *((char *)dequeue(myQueue)));
    printf("%c \n", *((char *)dequeue(myQueue)));
    printf("%c \n", *((char *)dequeue(myQueue)));

    printf("%p\n", myQueue->front_dummy);

    dequeue(myQueue);
    dequeue(myQueue);

    destroyQueue(myQueue);

    return 0;
}