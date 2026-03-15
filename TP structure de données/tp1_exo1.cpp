#include <stdio.h>
#include <stdlib.h>

int PGCD(int a, int b)
{
    if (a == b)
        return a;
    else if (a < b)
        return PGCD(b, a);
    return PGCD(a - b, b);
}

main()
{
    int a, b;
    printf("Entrez deux nombres: ");
    scanf("%d %d", &a, &b);
    printf("Le PGCD de %d et %d est %d\n", a, b, PGCD(a, b));
}