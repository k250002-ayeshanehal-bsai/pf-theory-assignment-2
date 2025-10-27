//implementation of stack using 1 d array
//stack follows lifo
//last in first out
//element inserted last comes out first

#include <stdio.h>
#define maxSize 5

//function to push element in the stack:
int push(int stack[], int top) {
    int valuetopush;

    if (top == maxSize - 1) {
        printf("Stack Overflow! Cannot push more elements.\n");
        return top;
    }

    printf("----Enter the value that you want to push into the stack array----\n");
    scanf("%d", &valuetopush);

    top = top + 1;
    stack[top] = valuetopush;
    printf("Element pushed in the stack.\n");
    return top;
}

//function to pop element from stack;
int pop(int stack[], int top) {
    if (top == -1) {
        printf("Stack Underflow! No elements to pop.\n");
        return top;
    }

    printf("Element popped from stack: %d\n", stack[top]);
    top = top - 1;
    return top;
}

//function to view element at top of stack:
void peek(int stack[], int top) {
    if (top == -1) {
        printf("Stack is empty.\n");
    } else {
        printf("Element at top of stack is: %d\n", stack[top]);
    }
}

//function to display all elements in the stack:
void display(int stack[], int top) {
    if (top == -1) {
        printf("Stack is empty.\n");
    } else {
        printf("The elements of the stack are:\n");
        for (int i = top; i >= 0; i--) {
            printf("%d\n", stack[i]);
        }
    }
}

int main() {
    int stack[maxSize];
    int top = -1;
    int userchoice;

    printf("------This is the implementation of stack using 1D array------\n");

    while (1) {
        printf("\nThese are the options of the functions you can perform in the array:\n");
        printf("Enter 1 to push an element in the stack:\n");
        printf("Enter 2 to pop an element from the stack:\n");
        printf("Enter 3 to view the peek (value at top of stack):\n");
        printf("Enter 4 to display the entire stack elements:\n");
        printf("Enter 5 to exit the system:\n");

        printf("Enter your choice of operation:\n");
        scanf("%d", &userchoice);

        switch (userchoice) {
            case 1:
                top = push(stack, top);
                break;
            case 2:
                top = pop(stack, top);
                break;
            case 3:
                peek(stack, top);
                break;
            case 4:
                display(stack, top);
                break;
            case 5:
                printf("Exiting the system...\n");
                return 0;
            default:
                printf("Invalid input. Try again.\n");
        }
    }
}
