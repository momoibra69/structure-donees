#include <stdio.h>
void hexa(int x)
{
    if (x < 10)
        printf("x");
    else if (x < 16)
        switch (x)
        {
        case 10:
            printf("A");
            break;
        case 11:
            printf("B");
            break;
        case 12:
            printf("C");
            break;
        case 13:
            printf("D");
            break;
        case 14:
            printf("E");
            break;
        case 15:
            printf("F");
            break;
        }
}
void hexadecimale(int x)
{
    if (x < 16)
        hexa(x);
    else
    {
        hexa(x / 16);
        hexa(x % 16);
    }
}
main()
{
    int a;
    printf("donnez un nombre");
    scanf("%d", &a);
    hexadecimale(a);
}