#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

void pushoperation(int stack[], int n, int *pTop) {
    char option;
    int again;

    if (*pTop == n - 1) {
        printf("Stack Overflow.\n");
        return;
    }

    printf("Do you want to enter an element(Y/N): ");
    scanf(" %c", &option);
    option = toupper(option);

    while (option == 'Y' && *pTop < n - 1) {
        (*pTop)++;
        printf("Enter the element in Stack: ");
        while (scanf("%d", &stack[*pTop]) != 1) {
            printf("Invalid input.\nEnter again: ");
            while (getchar() != '\n');
        }

        if (*pTop == n - 1) {
            printf("Stack Overflow.\n");
            break;
        }

        printf("Do you want to push more elements(Y/N): ");
        scanf(" %c", &option);
        option = toupper(option);
    }
}

void popoperation(int stack[], int n, int *pTop) {
    printf("----Performing Pop Operation---\n");
    if (*pTop == -1) {
        printf("Stack underflow.\n");
    } else {
        printf("Popped element: %d\n", stack[*pTop]);
        stack[*pTop] = 0;
        (*pTop)--;
    }
}

void peekoperation(int stack[], int n, int *pTop) {
    printf("----Performing peek operation-----\n");
    if (*pTop == -1) {
        printf("Stack is empty.\n");
    } else {
        printf("Top element: %d\n", stack[*pTop]);
    }
    printf("---------\n");
}

void displaystack(int stack[], int n) {
    printf("---Stack---\n");
    if (stack[0] == 0 && n == 0) {
        printf("Stack is empty.\n");
    } else {
        for (int i = n - 1; i >= 0; i--) {
            if (stack[i] != 0) {
                printf("%d\n", stack[i]);
                printf("---------\n");
            }
        }
    }
}

void mainmenu(int stack[], int n, int *pTop) {
    int option = 0;
    printf("------Main Menu----\n");
    printf("Choose an option\n1.PUSH: Insert an element into the stack\n2.POP: Remove the top element from the stack\n3.PEEK: Display the top element without removing it\n4.DISPLAY: Show all elements currently in the stack\n");
    
    while (scanf("%d", &option) != 1) {
        printf("Invalid input.\nEnter again: ");
        while (getchar() != '\n');
    }

    switch (option) {
        case 1:
            pushoperation(stack, n, pTop);
            break;
        case 2:
            popoperation(stack, n, pTop);
            break;
        case 3:
            peekoperation(stack, n, pTop);
            break;
        case 4:
            displaystack(stack, n);
            break;
        default:
            printf("Invalid option.\n");
            break;
    }
}

int main() {
    int n = 0, bytes = 0, again = 1, top = -1;
    int *pTop = &top;

    printf("How many bytes do you want your stack to be: ");
    while (scanf("%d", &bytes) != 1) {
        printf("Invalid input.\nEnter again: ");
        while (getchar() != '\n');
    }

    n = bytes / sizeof(int);
    int *stack = calloc(n, sizeof(int));
    if (stack == NULL) {
        printf("Allocation failed.\n");
        return 1;
    }

    do {
        mainmenu(stack, n, pTop);
        printf("1.Return to Main Menu\n0.Exit\n");
        while (scanf("%d", &again) != 1 || (again != 0 && again != 1)) {
            printf("Invalid input.\nEnter again: ");
            while (getchar() != '\n');
        }
    } while (again);

    free(stack);
    stack = NULL;
    return 0;
}
