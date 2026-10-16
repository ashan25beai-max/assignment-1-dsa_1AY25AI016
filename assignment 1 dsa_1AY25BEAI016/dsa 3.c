```c
#include <stdio.h>

typedef struct {
    int degree;
    float coef[101];
} polynomial;

/* Function to read a polynomial */
polynomial readPolynomial()
{
    polynomial p;
    int i;

    printf("Enter degree of polynomial: ");
    scanf("%d", &p.degree);

    printf("Enter coefficients from x^%d to x^0:\n", p.degree);

    for (i = 0; i <= p.degree; i++)
    {
        scanf("%f", &p.coef[i]);
    }

    return p;
}

/* Function to add two polynomials */
polynomial add(polynomial a, polynomial b)
{
    polynomial c;
    int i, exp;

    c.degree = (a.degree > b.degree) ? a.degree : b.degree;

    for (i = 0; i <= c.degree; i++)
    {
        exp = c.degree - i;

        c.coef[i] = 0;

        if (exp <= a.degree)
            c.coef[i] += a.coef[a.degree - exp];

        if (exp <= b.degree)
            c.coef[i] += b.coef[b.degree - exp];
    }

    /* Remove leading zero coefficients */
    while (c.degree > 0 && c.coef[0] == 0)
    {
        for (i = 0; i < c.degree; i++)
            c.coef[i] = c.coef[i + 1];

        c.degree--;
    }

    return c;
}

/* Function to display a polynomial */
void display(polynomial p)
{
    int i, exp, first = 1;
    float value;

    for (i = 0; i <= p.degree; i++)
    {
        value = p.coef[i];
        exp = p.degree - i;

        if (value == 0)
            continue;

        if (!first)
        {
            if (value > 0)
                printf(" + ");
            else
                printf(" - ");
        }
        else if (value < 0)
        {
            printf("-");
        }

        if (value < 0)
            value = -value;

        if (exp == 0)
        {
            printf("%g", value);
        }
        else if (exp == 1)
        {
            if (value != 1)
                printf("%gx", value);
            else
                printf("x");
        }
        else
        {
            if (value != 1)
                printf("%gx^%d", value, exp);
            else
                printf("x^%d", exp);
        }

        first = 0;
    }

    if (first)
        printf("0");

    printf("\n");
}

int main()
{
    polynomial a, b, c;

    printf("Enter first polynomial:\n");
    a = readPolynomial();

    printf("\nEnter second polynomial:\n");
    b = readPolynomial();

    c = add(a, b);

    printf("\nFirst polynomial: ");
    display(a);

    printf("Second polynomial: ");
    display(b);

    printf("Sum of polynomials: ");
    display(c);

    return 0;
}
```

