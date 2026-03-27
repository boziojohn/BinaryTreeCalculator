/*Ioannis Bozionelos
AM:2022202300157
dit23157@uop.gr

Ioannis Vasiligiannis
AM:2022202300133
dit23133@uop.gr
*/


#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 200		//The mathematical's expression max lenght

// Define the structure for a binary tree node
typedef struct Node {
    char *data;
    struct Node *left;		// Pointer to the left child
    struct Node *right;		// Pointer to the right child
} Node;

// Function to create a new node with given data
Node *createNode(char *data) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (newNode != NULL) {
        newNode->left = NULL;
        newNode->right = NULL;
        newNode->data = strdup(data); // Store data as a string
    }
    return newNode;
}

// Function prototypes
int read_text(char str[], int size, int flag);
int isSymbol(char x);
int isDigit(char x);
Node *buildTree(char *expression);
int calculateExpression(Node *root);
void printPostfix(Node *root);
void printPrefix(Node *root);
void printTree(Node *root, int space);
void freeTree(Node *root);
char *infixToPostfix(char *exp);
int prec(char c);

int main(void) {
    printf("Welcome to our program! The user will enter a mathematical expression (up to 200 characters) with integers and operations (+, -, *, /, mod) and the program will provide a menu of choices and validate and calculate the result for the user. Let’s get started!\n\n");
    printf("MENU:\n1. Enter Expression\n2. Calculate Expression\n3. Display Infix Form\n4. Display Postfix Form\n5. Print Binary Tree\n0. Exit\n\n");

    int answer = -1;
    char input[100];
    Node *root = NULL;

    while (1) {
		// Loop to get valid menu input
        do {
            printf("Select a NUMBER between 0 and 5 (no letters or special characters), according to the desirable function:\n");
            read_text(input, 100, 1);

            int isValid = 1;
            for (int i = 0; i < strlen(input); i++) {
                if (!isdigit(input[i])) {
                    isValid = 0;
                    break;
                }
            }

            if (isValid) {
                answer = atoi(input);
            } else {
                answer = -1;
            }
        } while (answer < 0 || answer > 5);

		// Handle menu options based on input
        switch (answer) {
            case 0:						// Exit the program
                printf("Program termination is complete!\n");
                if (root != NULL) {
                    freeTree(root);
                    root = NULL;
                }
                exit(EXIT_SUCCESS);
                break;
            case 1: {					// Enter a mathematical expression and build a binary tree
                printf("Enter the mathematical expression you wish to input:\n");
                char par[MAX_LENGTH] = {0};
                read_text(par, sizeof(par), 1);
                root = buildTree(par);
                if (root != NULL) 
					printf("The desired binary tree has been created!\n");
				break;
            }
            case 2:						// Calculate and display the result of the expression
                if (root == NULL) {
                    printf("The tree is empty!\n");
                } else {
                    printf("The result of the expression is: %d\n", calculateExpression(root));
                }
                break;
            case 3:						// Display prefix (infix traversal) representation of the expression
                if (root == NULL) {
                    printf("The tree is empty!\n");
                } else {
                    printf("Prefix form: ");
                    printPrefix(root);
                    printf("\n");
                }
                break;
            case 4:						// Display postfix (post-order traversal) representation of the expression
                if (root == NULL) {
                    printf("The tree is empty!\n");
                } else {
                    printf("Postfix form: ");
                    printPostfix(root);
                    printf("\n");
                }
                break;
            case 5:						// Print a visual representation of the binary tree
                if (root == NULL) {
                    printf("The tree is empty!\n");
                } else {
                    printf("Binary tree:\n");
                    printTree(root, 0);
                }
                break;
        }
    }
    return 0;
}



// Function to read input string securely and validate its length
int read_text(char str[], int size, int flag) {
    int len;
    if (fgets(str, size, stdin) == NULL) {
        printf("Error: fgets() failed\n");
        exit(EXIT_FAILURE);
    }
    len = strlen(str);
    if (len > 0) {
        if (flag && (str[len - 1] == '\n')) {
            str[len - 1] = '\0';
            len--;
        }
    } else {
        printf("Error: No input\n");
        exit(EXIT_FAILURE);
    }
    return len;
}



// Function to check if a character is a mathematical operator
int isSymbol(char x) {
    return (x == '+' || x == '-' || x == '*' || x == '/' || x == '%');
}



// Function to check if a character is a digit
int isDigit(char x) {
    return (x >= '0' && x <= '9');
}



// Function to determine operator precedence
int prec(char c) {
    if (c == '/' || c == '*' || c == '%')
        return 2;
    else if (c == '+' || c == '-')
        return 1;
    else
        return -1;
}




// Convert an infix expression to postfix notation
char *infixToPostfix(char *exp) {
    int len = strlen(exp);
    char *result = (char *)malloc((len + 1) * sizeof(char));
    char stack[len];
    int j = 0;
    int top = -1;

    for (int i = 0; i < len; i++) {
        char c = exp[i];
        if (isdigit(c)) {
            // Append consecutive digits to result
            while (isdigit(c)) {
                result[j++] = c;
                i++;
                c = exp[i];
            }
            result[j++] = ' ';
            i--;
        } else if (c == '(') {
            stack[++top] = '(';
        } else if (c == ')') {
            while (top != -1 && stack[top] != '(') {
                result[j++] = stack[top--];
                result[j++] = ' ';
            }
            top--;
        } else if (isSymbol(c)) {
            // Handle operator precedence and stack operators
            while (top != -1 && prec(c) <= prec(stack[top])) {
                result[j++] = stack[top--];
                result[j++] = ' ';
            }
            stack[++top] = c;
        }
    }
    while (top != -1) {
        result[j++] = stack[top--];
        result[j++] = ' ';
    }
    result[j] = '\0';
    return result;
}



// Function to build a binary tree from a postfix expression
Node *buildTree(char *expression) {
    char postfix[MAX_LENGTH];
    strcpy(postfix, infixToPostfix(expression));// Convert infix to postfix

    Node *stack[MAX_LENGTH];
    int top = -1;

    int i = 0;
    while (postfix[i] != '\0') {
        if (isspace(postfix[i])) {
            i++;
            continue;// Skip spaces
        }

        if (isdigit(postfix[i])) {
            // Create a node for the number and push to stack
            char numBuffer[20];
            int numIndex = 0;

            while (isdigit(postfix[i])) {
                numBuffer[numIndex++] = postfix[i++];
            }
            numBuffer[numIndex] = '\0';

            stack[++top] = createNode(numBuffer);
        } else if (isSymbol(postfix[i])) {
            // Create a node for the operator
            Node *newNode = createNode((char[]){postfix[i], '\0'});//This line creates a new node for an operator (+, -, *, /, %) found in the postfix expression.

            if (top < 1) {
                printf("Error: Insufficient operands for operator '%c'.\n", postfix[i]);
                return NULL;
            }

            newNode->right = stack[top--];
            newNode->left = stack[top--];

            stack[++top] = newNode;
            i++;
        } else {
            printf("Error: Invalid character '%c' in expression.\n", postfix[i]);
            return NULL;
        }
    }

    // Ensure the stack contains only the root node at the end
    if (top != 0) {
        printf("Error: Invalid postfix expression.\n");
        return NULL;
    }

    return stack[top];
}



// Function to evaluate the expression represented by the tree
int calculateExpression(Node *root) {
    if (root == NULL) {
        printf("Empty\n");
        return -1;
    }

    if (isdigit(root->data[0])) {
        return atoi(root->data);// Convert leaf node value to integer
    }

    int leftValue = calculateExpression(root->left);
    int rightValue = calculateExpression(root->right);

    // Perform the appropriate operation based on the operator
    switch (root->data[0]) {
        case '+':
            return leftValue + rightValue;
        case '-':
            return leftValue - rightValue;
        case '*':
            return leftValue * rightValue;
        case '/':
            return leftValue / rightValue;
        case '%':
            return leftValue % rightValue;
    }
    return 0;
}



// Function to print postfix (post-order) traversal of the tree
void printPostfix(Node *root) {
    if (root == NULL) return;

    printPostfix(root->left);
    printPostfix(root->right);
    printf("%s ", root->data);
}



// Function to print prefix (pre-order) traversal of the tree
void printPrefix(Node *root) {
    if (root == NULL) return;

    printf("%s ", root->data);
    printPrefix(root->left);
    printPrefix(root->right);
}



// Function to visually print the binary tree(Note:The binary tree is printed horizontally not vertically)
void printTree(Node *root, int space) {
    if (root == NULL) return;

    space += 10;

    printTree(root->right, space);

    printf("\n");
    for (int i = 10; i < space; i++) {
        printf(" ");
    }
    printf("%s\n", root->data);

    printTree(root->left, space);
}



// Function to free memory allocated for the binary tree
void freeTree(Node *root) {
    if (root == NULL) return;
    freeTree(root->left);		 // Free left subtree
    freeTree(root->right);		 // Free right subtree
    free(root->data);			 // Free node data
    free(root);					 // Free node itself
}
