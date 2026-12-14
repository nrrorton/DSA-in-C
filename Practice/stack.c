#include <stdio.h>
#include <stdlib.h>


typedef struct {
    double *collection;
    int top;
    int capacity;
} Stack;

Stack *new_stack() {

    Stack *new = malloc(sizeof(Stack));
    if (new == NULL) {
        printf("Memory allocation failure.\n");
        return NULL;
    } else {
        new->collection = malloc(sizeof(double));
        if (new->collection == NULL) {
            printf("Memory allocation failure.\n");
            free(new);
            return NULL;
        }
        new->top = -1;
        new->capacity = 1;
        return new;
    }
}

void destroy_stack(Stack *stack) {
    free(stack->collection);
    free(stack);
}

int is_empty(Stack *stack) {
    return (stack->top == -1);
}

int is_full(Stack *stack) {
    return (stack->top == stack->capacity - 1);
}

void push(Stack *stack, double data) {

    if (is_full(stack)) {
        stack->capacity *= 2;
        double *temp = realloc(stack->collection, stack->capacity * sizeof(double));
        if (temp == NULL) {
            printf("Memory reallocation failure.\n");
            return;
        }
        stack->collection = temp;
    }
    stack->top++;
    stack->collection[stack->top] = data;
}

double pop(Stack *stack) {

    if (is_empty(stack)) {
        printf("The stack is empty, nothing to pop.\n");
        return 0.0;
    }


    double data = stack->collection[stack->top];
    stack->top--;

    if ((stack->top + 1) <= (stack->capacity / 4)) {
        stack->capacity /= 2;
        double *temp = realloc(stack->collection, stack->capacity * sizeof(double));
        if (temp == NULL) {
            printf("Memory reallocation failure.\n");
            return 0.0;
        }
        stack->collection = temp;
    }

    return data;
}

double peek(Stack *stack) {

    if (stack->top == -1) {
        printf("The stack is empty, nothing to peek at.\n");
        return 0.0;
    }
    double data = stack->collection[stack->top];
    return data;
}

void print(Stack *stack) {

    if(stack->top == -1) {
        printf("The stack is empty.\n");
        return;
    }

    printf("======\n");
    for (int i = 0; i <= stack->top; i++) {
        printf("%lf \n", stack->collection[i]);
    }
    printf("======\n");
}

int main() {

    Stack *myStack = new_stack();

    push(myStack, 3.4);
    push(myStack, 6.7);
    push(myStack, 6.7);

    print(myStack);
    printf("%lf\n", pop(myStack));
    printf("%lf\n", pop(myStack));
    printf("%lf\n", pop(myStack));

    pop(myStack);
    pop(myStack);
    print(myStack);
    push(myStack, 4.7);
    push(myStack, 2.45);
    push(myStack, 7.654);
    peek(myStack);

    printf("%lf\n", peek(myStack));
    printf("%lf\n", peek(myStack));
    printf("%lf\n", pop(myStack));
    printf("%lf\n", peek(myStack));
    printf("%lf\n", pop(myStack));
    printf("%lf\n", peek(myStack));
    printf("%lf\n", pop(myStack));
    printf("%lf\n", peek(myStack));

    destroy_stack(myStack);

    return 0;
}