/* 
Building a queue without using dummy nodes
*/

#include <stdio.h>
#include <stdlib.h>


typedef struct Node {
    struct Node *next;
    void *data;
} Node;

typedef struct LinkQueue {
    Node *front;
    Node *rear;
} LinkQueue;

LinkQueue *newQueue();
int is_empty(LinkQueue *queue);
int is_one_element(LinkQueue *queue);
void enqueue(LinkQueue *queue, void *data);
void *dequeue(LinkQueue *queue);
void *peek(LinkQueue *queue);
void destroyQueue(LinkQueue *queue);
// Print method to match your testing
void printIntQueue(LinkQueue *queue);


LinkQueue *newQueue() {

    LinkQueue *queue = malloc(sizeof(LinkQueue));
    if (queue == NULL) {
        printf("Memory allocation fail.\n");
        return NULL;
    } else {
        queue->front = NULL;
        queue->rear = NULL;
        return queue;
    }
}

int is_empty(LinkQueue *queue) {
    return (queue->front == NULL);
}

int is_one_element(LinkQueue *queue) {
    return (queue->front == queue->rear);
}


void enqueue(LinkQueue *queue, void *data) {

    Node *new_node = malloc(sizeof(Node));
    if (new_node == NULL) {
        printf("New Node memory allocation fail.\n");
        return;
    }
    new_node->data = data;
    new_node->next = NULL;

    // Handling the empty queue case, assigning rear = front
    if (is_empty(queue)) {
        queue->rear = new_node;
        queue->front = new_node;
    } else {
        queue->rear->next = new_node;
        queue->rear = new_node;
    }
    return;
}


void *dequeue(LinkQueue *queue) {

    if (is_empty(queue)) {
        printf("Queue is empty, nothing to remove.\n");
        return NULL;
    }
    void *data = queue->front->data;
    Node *temp = queue->front;

    // AH! Trickiest part for me! Was trying to free queue->front and then
    // set it to NULL causing a segmentation fault. The joys of programming....
    if (is_one_element(queue)) {
        queue->front = NULL;
        queue->rear = NULL;
        return data;
    } else {
        queue->front = temp->next;
    }
    
    free(temp);
    return data;
}

void *peek(LinkQueue *queue) {

    if (is_empty(queue)) {
        printf("Queue is empty, nothing to peek at.\n");
        return NULL;
    }
    return (queue->front->data);
}


void destroyQueue(LinkQueue *queue) {

    while (!is_empty(queue)) {
        dequeue(queue);
    }
    free(queue);
    printf("Memory freed successfully.\n");
}

// Print method to match your tests
void printIntQueue(LinkQueue *queue) {

    Node *iterator = queue->front;

    printf("=====\n");
    while (iterator != NULL) {
        printf("%d \n", *((int*) iterator->data));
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

    printf("%p \n", myQueue->front);

    dequeue(myQueue);
    dequeue(myQueue);

    destroyQueue(myQueue);

    return 0;
}