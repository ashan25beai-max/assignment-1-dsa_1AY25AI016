
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct
{
    char *data;
    int top, capacity;
} Stack;

void init(Stack *s)
{
    s->top = -1;
    s->capacity = 4;
    s->data = (char *)malloc(4 * sizeof(char));
}

void push(Stack *s, char x)
{
    if (s->top == s->capacity - 1)
    {
        int old = s->capacity;
        s->capacity = s->capacity * 2;
        s->data = (char *)realloc(s->data,
                                  s->capacity * sizeof(char));

        printf("Stack grew from %d to %d\n",
               old, s->capacity);
    }

    s->data[++s->top] = x;
}

char pop(Stack *s)
{
    return s->data[s->top--];
}

int prec(char x)
{
    if (x == '+' || x == '-')
        return 1;

    if (x == '*' || x == '/' || x == '%')
        return 2;

    return 0;
}

void display(Stack *s)
{
    int i;

    printf("Stack: ");

    for (i = 0; i <= s->top; i++)
        printf("%c ", s->data[i]);

    printf("\n");
}

int balanced(char exp[])
{
    int i, count = 0;

    for (i = 0; exp[i] != '\0'; i++)
    {
        if (exp[i] == '(')
            count++;

        else if (exp[i] == ')')
        {
            count--;

            if (count < 0)
                return 0;
        }
    }

    return count == 0;
}

void convert(char exp[], char post[])
{
    Stack s;
    int i, j = 0;
    char x;

    init(&s);

    for (i = 0; exp[i] != '\0'; i++)
    {
        x = exp[i];

        if (isdigit(x))
            post[j++] = x;

        else if (x == '(')
            push(&s, x);

        else if (x == ')')
        {
            while (s.top != -1 && s.data[s.top] != '(')
                post[j++] = pop(&s);

            pop(&s);
        }

        else
        {
            while (s.top != -1 && s.data[s.top] != '(' &&
                   prec(s.data[s.top]) >= prec(x))
                post[j++] = pop(&s);

            push(&s, x);
        }

        printf("\nToken: %c\n", x);
        display(&s);
    }

    while (s.top != -1)
        post[j++] = pop(&s);

    post[j] = '\0';

    free(s.data);
}

int evaluate(char post[])
{
    int s[100], top = -1;
    int i, j, a, b, r;
    char x;

    for (i = 0; post[i] != '\0'; i++)
    {
        x = post[i];

        if (isdigit(x))
            s[++top] = x - '0';

        else
        {
            if (top < 1)
            {
                printf("Invalid expression!\n");
                return 0;
            }

            b = s[top--];
            a = s[top--];

            switch (x)
            {
                case '+': r = a + b; break;
                case '-': r = a - b; break;
                case '*': r = a * b; break;

                case '/':
                    if (b == 0)
                    {
                        printf("Division by zero!\n");
                        return 0;
                    }
                    r = a / b;
                    break;

                case '%':
                    if (b == 0)
                    {
                        printf("Division by zero!\n");
                        return 0;
                    }
                    r = a % b;
                    break;

                default:
                    printf("Invalid operator!\n");
                    return 0;
            }

            s[++top] = r;
        }

        printf("Token: %c\nStack: ", x);

        for (j = 0; j <= top; j++)
            printf("%d ", s[j]);

        printf("\n");
    }

    if (top != 0)
    {
        printf("Invalid expression!\n");
        return 0;
    }

    return s[top];
}

int main()
{
    char exp[100], post[100];
    int result;

    printf("Enter infix expression: ");
    scanf("%99s", exp);

    if (!balanced(exp))
    {
        printf("Unbalanced input. Expression rejected.\n");
        return 0;
    }

    convert(exp, post);

    printf("\nPostfix expression: ");

    {
        int i;
        for (i = 0; post[i] != '\0'; i++)
            printf("%c ", post[i]);
    }

    printf("\n\nEvaluation:\n");

    result = evaluate(post);

    printf("\nResult = %d\n", result);

    return 0;
}

