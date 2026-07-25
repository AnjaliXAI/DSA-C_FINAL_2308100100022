#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 200

char opStack[MAX];
int opTop = -1;

int valStack[MAX];
int valTop = -1;

char postfix[MAX][20];
int postSize = 0;

int precedence(char ch)
{
    if(ch=='+' || ch=='-')
        return 1;

    if(ch=='*' || ch=='/')
        return 2;

    return 0;
}

void pushOp(char ch)
{
    opStack[++opTop]=ch;
}

char popOp()
{
    return opStack[opTop--];
}

char peekOp()
{
    return opStack[opTop];
}

void pushVal(int x)
{
    valStack[++valTop]=x;
}

int popVal()
{
    return valStack[valTop--];
}

int infixToPostfix(char input[])
{
    char *token=strtok(input," ");

    while(token!=NULL)
    {
        if(isdigit(token[0]))
        {
            strcpy(postfix[postSize++],token);
        }

        else if(token[0]=='(')
        {
            pushOp('(');
        }

        else if(token[0]==')')
        {
            while(opTop!=-1 && peekOp()!='(')
            {
                char temp[2];
                temp[0]=popOp();
                temp[1]='\0';
                strcpy(postfix[postSize++],temp);
            }

            if(opTop==-1)
                return 0;

            popOp();
        }

        else
        {
            while(opTop!=-1 &&
                  peekOp()!='(' &&
                  precedence(peekOp())>=precedence(token[0]))
            {
                char temp[2];
                temp[0]=popOp();
                temp[1]='\0';
                strcpy(postfix[postSize++],temp);
            }

            pushOp(token[0]);
        }

        token=strtok(NULL," ");
    }

    while(opTop!=-1)
    {
        if(peekOp()=='(')
            return 0;

        char temp[2];
        temp[0]=popOp();
        temp[1]='\0';
        strcpy(postfix[postSize++],temp);
    }

    return 1;
}

int evaluate()
{
    for(int i=0;i<postSize;i++)
    {
        if(isdigit(postfix[i][0]))
        {
            pushVal(atoi(postfix[i]));
        }

        else
        {
            int b=popVal();
            int a=popVal();

            switch(postfix[i][0])
            {
                case '+':
                    pushVal(a+b);
                    break;

                case '-':
                    pushVal(a-b);
                    break;

                case '*':
                    pushVal(a*b);
                    break;

                case '/':
                    if(b==0)
                    {
                        printf("ERROR:DIV_BY_ZERO\n");
                        return 0;
                    }

                    pushVal(a/b);
                    break;
            }
        }
    }

    printf("%d\n",popVal());
    return 1;
}

int main()
{
    char expr[201];

    fgets(expr,sizeof(expr),stdin);

    expr[strcspn(expr,"\n")]='\0';

    if(!infixToPostfix(expr))
    {
        printf("ERROR:UNBALANCED\n");
        return 0;
    }

    evaluate();

    return 0;
}