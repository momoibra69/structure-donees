#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct lon
{
    int val;
    lon *svt;
} maillon;
typedef maillon *PILE;
PILE initPile()
{
    return NULL;
}
int Pilevide(PILE p)
{
    if (p == NULL)
        return 1;
    return 0;
}
int sommet(PILE p, int *x)
{
    if (p == NULL)
        return 0;
    *x = p->val;
    return 1;
}
maillon *creermaillon(int x)
{
    maillon *m;
    m = (maillon *)malloc(sizeof(maillon));
    if (m != NULL)
    {
        m->val = x;
        m->svt = NULL;
    }
    return m;
}
int empiler(PILE *p, int x)
{
    maillon *m;
    m = creermaillon(x);
    if (m != 0)
    {
        m->svt = *p;
        *p = m;
    }
    return 1;
}
int depiler(PILE *p)
{
    maillon *m;
    if (p == NULL)
        return 0;
    m = *p;
    *p = (*p)->svt;
    free(m);
    return 1;
}
char *creerchaine(int c)
{
    int i;
    char *ch;
    ch = (char *)malloc(c * sizeof(char));
    for (i = 0; i < c; i++)
    {
        printf("donnez un caractère\n");
        scanf("%c", &ch[i]);
    }
    return ch;
}
int selectint(char ch)
{
    int e;
    if (ch >= 48 && ch <= 57)
    {
        e = 'ch' - 48;
        return e;
    }
    return -1;
}
int selectop(char ch, int x, int y)
{
    int s;
    if (ch = '*')
        s = x * y;
    else if (ch = '/')
        s = x / y;
    else if (ch = '+')
        s = x + y;
    s = x - y;
    return s;
}
int evaluer(char *ch)
{
    int n, i = 0, x, y, s;
    PILE p;
    p = initPile();
    n = strlen(ch);
    for (i = 0; i < n; i++)
    {
        if (selectint(ch[i]) != -1)
            empiler(&p, selectint(ch[i]));
        sommet(p, &x);
        depiler(&p);
        sommet(p, &y);
        depiler(&p);
        s = selectop(ch[i], x, y);
        empiler(&p, s);
    }
    sommet(p, &n);
    return n;
}
main()
{
    char *ch;
    PILE p;
    int i, s, x, n;
    p = initPile();
    ch = creerchaine(7);
    printf("la solution est : %d", evaluer(ch));

    /* printf("donnez le nombre d'entier � ajouter");
     scanf("%d", &n);
     for (i = 0; i < n; i++)
     {
         printf("donnez l'�l�ment � empiler\n");
         scanf("%d", &s);
         empiler(&p, s);
     }
     printf("les �l�ments de la pile sont: ");
     for (i = 0; i < n; i++)
     {
         sommet(p, &x);
         depiler(&p);
         printf("%d\t", x);
     }*/
}
