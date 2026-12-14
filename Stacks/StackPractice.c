#include <stdio.h>
#include <stdlib.h>


typedef struct Stack {
    void **collection;
    int top;
    int size;
} Stack;

Stack *create_stack();
int is_empty(Stack *stack);
int is_full(Stack *stack);
void expand(Stack *stack);
void shrink(Stack *stack);
void push(Stack *stack, void *data);
void *pop(Stack *stack);
void *peek(Stack *stack);
void destroy_stack(Stack *stack);
void print_stack(Stack *stack);


Stack *create_stack() {

    Stack *new_stack = malloc(sizeof(Stack));
    if (new_stack == NULL) return NULL;
    new_stack->collection = malloc(sizeof(void *));
    if (new_stack->collection == NULL) {
        free(new_stack);
        return NULL;
    }
    new_stack->top = -1;
    new_stack->size = 1;
    printf("Stack created successfully.\n");
    return new_stack;
}

int is_empty(Stack *stack) {
    return (stack->top == -1);
}

int is_full(Stack *stack) {
    return (stack->top == stack->size - 1);
}

void expand(Stack *stack) {
   
    int temp_size = stack->size * 2;
    void **temp = realloc(stack->collection, temp_size * sizeof(void *));
    if (temp == NULL) return;
    stack->size = temp_size;
    stack->collection = temp;
    return;
}

void shrink(Stack *stack) {
    
    int temp_size = stack->size / 2;
    void **temp = realloc(stack->collection, temp_size * sizeof(void *));
    if (temp == NULL) return;
    stack->size = temp_size;
    stack->collection = temp;
    return;
}

void push(Stack *stack, void *data) {

    if (is_full(stack)) expand(stack);
    stack->top++;
    stack->collection[stack->top] = data;
    return;
}

void *pop(Stack *stack) {

    if (is_empty(stack)) {
        printf("Stack is empty, nothing to pop.\n");
        return NULL;
    }
    void *data = stack->collection[stack->top];
    stack->top--;
    if ((stack->top + 1) <= (stack->size / 4)) shrink(stack);
    return data;
}

void *peek(Stack *stack) {

    if (is_empty(stack)) {
        printf("Stack is empty, nothing to peek at.\n");
        return NULL;
    }
    return (stack->collection[stack->top]);
}

void destroy_stack(Stack *stack) {
    
    free(stack->collection);
    free(stack);
}


int main() {

    Stack *myStack = create_stack();

    double x = 3.4;
    double y = 6.7;
    double z = 4.7;
    double a = 2.45;
    double b = 7.654;

    push(myStack, &x);
    push(myStack, &y);
    push(myStack, &y);

    printf("%lf\n", *(double *)pop(myStack));
    printf("%lf\n", *(double *)pop(myStack));
    printf("%lf\n", *(double *)pop(myStack));

    pop(myStack);
    pop(myStack);
    push(myStack, &z);
    push(myStack, &a);
    push(myStack, &b);
    peek(myStack);

    printf("%lf\n", *(double *)peek(myStack));
    printf("%lf\n", *(double *)peek(myStack));
    printf("%lf\n", *(double *)pop(myStack));
    printf("%lf\n", *(double *)peek(myStack));
    printf("%lf\n", *(double *)pop(myStack));
    printf("%lf\n", *(double *)peek(myStack));
    printf("%lf\n", *(double *)pop(myStack));
    printf("%lf\n", *(double *)peek(myStack));

    destroy_stack(myStack);
}