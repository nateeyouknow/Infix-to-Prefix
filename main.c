#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

void pop(char*, int*);
void push(char*, int*, char);
bool isOperator(char something);
void infixToPostFix(char*, char*);
int precedence(char op){
    switch (op) {
        case '^': return 3;
        case '*':
        case '/': return 2;
        case '+':
        case '-': return 1;
        default: return 0;
    }
}
void infixToPreFix(char*,char*);
void infixToPreFix(char* infix, char*prefix){
    char reversed[90000];
    int lengthInfix = 0, lengthPrefix = 0;
    for(int a=0;infix[a]!='\0';a++){
        lengthInfix++;
    }
    for(int a=0;a<lengthInfix;a++){
        if (infix[lengthInfix - 1 - a] == '(')
    reversed[a] = ')';
else if (infix[lengthInfix - 1 - a] == ')')
    reversed[a] = '(';
else
    reversed[a] = infix[lengthInfix - 1 - a];
    }
    char differentPrefix[90000];

    infixToPostFix(reversed, differentPrefix);

    for(int a=0;differentPrefix[a]!='\0';a++){
        lengthPrefix++;
    }
    for(int a=0;a<lengthPrefix;a++){
        prefix[a] = differentPrefix[lengthPrefix-1-a];
    }
}



int main()
{
    char infix[90000];
    char postFixOutput[90000];
    printf("Enter the elements you would like in the stack one by one.\nThe elements should be valid operands and operators.\nEnter blank to stop inputting.\nThis program will give the prefix of the input:\n");
     bool isValid = true;
    while(true){
    bool exitFlag = false;
    scanf("%s", infix);

for (int i = 0; infix[i] != '\0'; i++) {
    if (!isalnum(infix[i]) && !isOperator(infix[i]) && infix[i] != '(' && infix[i] != ')') {
        isValid = false;
        break;
    }
}
if (isValid) break;
else printf("\nInvalid input detected. Please enter a valid infix expression.\n");

}

    infixToPreFix(infix, postFixOutput);
    printf("%s", postFixOutput);
    return 0;

}
void push(char* array, int* top, char pushElement){
(*top)++;
array[*top] = pushElement;
}
void pop(char* array, int* top){
array[(*top)] = 0;
(*top)--;
}

char peek(char* array, int* top){
    if((*top)==-1){
        return -1;
    }
    return array[*top];
}

void infixToPostFix(char* infix, char* postfix){
    int i =0,k=0;
    int top = -1;
    char stack[9000];
    char ch;

    while((ch=infix[i++])!='\0'){
        if(isalnum(ch)){
            postfix[k++] = ch;
        }
        else if(ch=='('){
                    push(stack, &top, '(');
                }
        else if(ch==')'){
            while(peek(stack, &top)!='('){
                    postfix[k++] = stack[top--];
                  }
            pop(stack, &top);
        }
        else {
            while(top!=-1 && precedence(peek(stack,&top))>=precedence(ch)){
                postfix[k++] = stack[top--];
            }
            push(stack, &top, ch);
        }

    }
    while(top!=-1){
    postfix[k++] = stack[top--];
}
    postfix[k] = '\0';
}

bool isOperator(char op){
    switch (op) {
        case '^':
        case '*':
        case '/':
        case '+':
        case '-': return true;
        default: return false;
    }
    return false;
}


