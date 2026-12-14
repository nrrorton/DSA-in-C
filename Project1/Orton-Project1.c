
// Starting with an ArrStack of size 1, I'm expanding the array allocation 
// in the push function when it's declared that the array is full (using the 
// isFull function). I'm simply doubling the size of the memory allocation 
// each time. I feel this can cause issues when the size starts to grow "large" 
// as each large size will obviously just then double in size. I'm certain 
// there are tradeoffs here worth considering, this was my choice for now. 

#include <stdio.h>
#include <stdlib.h>

typedef struct ArrStack {
    double *stack;
    int top;
    int size;
} ArrStack;


ArrStack *newStack() {

    ArrStack *new = malloc(sizeof(ArrStack));
    if (new == NULL) {
        printf("Memory allocation failure.\n");
        return NULL;
    } else {
        new->stack = malloc(sizeof(double));
        if (new->stack == NULL) {
            printf("Memory allocation failure.\n");
            free(new);
            return NULL;
        }
        new->top = -1;
        new->size = 1;
        return new;
    }
}


void destroyStack(ArrStack *stack) {
    free(stack->stack);
    free(stack);
}

int isEmpty(ArrStack *stack) {
    return (stack->top == -1);
}

int isFull(ArrStack *stack) {
    return (stack->top == stack->size - 1);
}


void push(ArrStack *stack, double data) {

    if (isFull(stack)) {
        // If stack is full, double the size
        stack->size *= 2;
        // Realloc docs suggest using temp variable
        double *temp = realloc(stack->stack, stack->size * sizeof(double));
        if (temp == NULL) {
            printf("Memory reallocation failure.\n");
            return;
        }
        stack->stack = temp;
    }
    
    stack->top++;
    stack->stack[stack->top] = data;
}


double pop(ArrStack *stack) {

    if (isEmpty(stack)) {
        printf("The stack is empty, nothing to pop.\n");
        return 0.0;
    }

    double data = stack->stack[stack->top];
    stack->top--;
    return data;
}


double peek(ArrStack *stack) {

    if (stack->top == -1) {
        printf("The stack is empty, nothing to peek at.\n");
        return 0.0;
    }

    double data = stack->stack[stack->top];
    return data;
}


void print(ArrStack *stack) {

    if (stack->top == -1) {
        printf("The stack is empty.\n");
        return;
    }

    printf("======\n");
    for (int i = 0; i <= stack->top; i++) {
        printf("%lf \n", stack->stack[i]);
    }
    printf("======\n");
}


int main() {

    ArrStack *myStack = newStack();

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

    destroyStack(myStack);
}