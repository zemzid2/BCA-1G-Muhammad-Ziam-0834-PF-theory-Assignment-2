#include<stdio.h>
#define MAX 5

void push(int stack[], int *top, int maxsize);
void pop(int stack[], int *top);
void peek(int stack[], int top);
void display(int stack[], int top);

int main(){
	int stack[MAX];
	int top = -1;
	int choice;
	int maxSize = 5;
	
	while(1){
		
		printf("=== MENU ===\n");
		printf("1. PUSH\n");
		printf("2. POP\n");
		printf("3. PEEK\n");
		printf("4. DISPLAY\n");
		printf("5. EXIT\n\n");
		printf("Enter your choice : ");
		scanf("%d", &choice);
		
		switch (choice){
			
			case 1: {
				push(stack, &top, maxSize);
				
				break;
			}
			case 2: {
				
				pop(stack, &top);
				break;
			}
			case 3: {
				
				peek(stack, top);
				break;
			}
			case 4: {
				
				display(stack, top);
				break;
			}
			case 5: {
				printf("EXITING THE PROGRAM...");
				return 0;
				break;
			}
			default :{
				printf("Invalid Input\n\n");
				break;
			}	
		}
	}
}

void push(int stack[], int *top, int maxSize) {
    int num;
    if (*top >= maxSize - 1) {
        printf("Stack is full\n");
        return;
    }
    printf("Enter a number: ");
    scanf("%d", &num);
    (*top)++;
    stack[*top] = num;
    printf("Number added at stack position %d\n", *top);
}


void pop(int stack[], int *top) {
    if (*top == -1) {
        printf("Stack is empty\n");
        return;
    }
    int temp = stack[*top];
    (*top)--;
    printf("Removed %d\n", temp);
}


void peek(int stack[], int top){
	
	if(top ==-1){
		printf("Stack is empty\n");return;
	}
	else
	printf("top element : %d\nposition : %d\n", stack[top], top);
}
void display(int stack[], int top) {
    if (top == -1) {
        printf("Stack is empty\n");
        return;
    }
    printf("All elements (top to bottom):\n");
    for (int i = top; i >= 0; i--) {
        printf("%d\n", stack[i]);
    }
}

