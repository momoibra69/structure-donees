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
void afficher(PILE p)
{
    maillon *m;
    m = p;
    while (m != NULL)
    {
        printf("%d ", m->val);
        m = m->svt;
    }
}
int selectop(char ch, int x, int y)
{
    if (ch == '+')
        return x + y;
    if (ch == '-')
        return x - y;
    if (ch == '*')
        return x * y;
    if (ch == '/')
        return x / y;
    return 0;
}

int evaluer(char *ch)
{
    int n, i, x, y, s;
    PILE p;
    p = initPile();
    n = strlen(ch);

    for (i = 0; i < n; i++)
    {
        if (ch[i] == ' ' || ch[i] == '\n')
            continue;
        else if (ch[i] >= '0' && ch[i] <= '9')
        {
            empiler(&p, ch[i] - '0');
        }
        else if (ch[i] == '+' || ch[i] == '-' || ch[i] == '*' || ch[i] == '/')
        {
            sommet(p, &y);
            depiler(&p);
            sommet(p, &x);
            depiler(&p);
            s = selectop(ch[i], x, y);
            empiler(&p, s);
        }
    }

    sommet(p, &s);
    return s;
}

main()
{
    char ch[50];
    printf("Entrez l'expression en notation polonaise inversee : ");
    fgets(ch, 50, stdin);
    printf("La solution est : %d\n", evaluer(ch));
}
