#include <stdio.h>
void rechdic(int *T, int d, int f, int v)
{
    int m;
    m = (f + d ) / 2;
    if (f < d)
        printf("pas de valeur");
    else if (T[m] == v)
        printf("la valeur se trouve au milieu %d", m);
    else if (T[m] > v)
        rechdic(T, d, m-1, v);
    //if (T[m] < v)
    else
        rechdic(T, m+1, f, v);
}
main()
{
    int T[7];
    int v, i;
    for (i = 0; i < 7; i++)
    {
        printf("les elements");
        scanf("%d", &T[i]);
    }
    printf("quel valeur recherchez vous\n?");
    scanf("%d", &v);
    rechdic(T, 0, 6, v);
}
