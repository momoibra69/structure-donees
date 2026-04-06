#include <stdio.h>
#include <string.h>
#include <math.h>
typedef struct
{
    float re;
    float img;
} complexe;
typedef struct
{
    int taille;
    int lmax;
    complexe *tab;
} liste;
complexe saisircomplexe(complexe z)
{
    printf("donnez la partie réelle");
    scanf("%f", &z.re);
    printf("la partie imaginaire");
    scanf("%f", &z.img);
    return z;
}
void affichercomplexe(complexe *z)
{
    printf("c:%2.f+%2.fi\t", z->re, z->img);
}
void creerliste(liste *l, int lmax)
{
    l->taille = 0;
    l->lmax = lmax;
    l->tab = (complexe *)malloc(lmax * sizeof(complexe));
}
void adddebliste(liste *L, complexe c)
{
    int b, i;
    if ((L->lmax) == (L->taille))
    {
        do
        {
            printf("listes saturées donnez une nouvelle taille");
            scanf("%d", &b);
        } while (b <= (L->taille));
        L->tab = (complexe *)realloc(L->tab, b);
        L->lmax = b;
    }
    for (i = (L->taille); i > 0; i--)
        L->tab[i] = L->tab[i - 1];
    L->tab[0] = c;
    (L->taille)++;
}
void afficherliste(liste *L)
{
    int i;
    printf("la taille de la liste est:%d\n la taille maximale est:%d\n", L->taille, L->lmax);
    for (i = 0; i < (L->taille); i++)
        printf("L->tab[%d]=%2.f+%2.fi\t", i, L->tab[i].re, L->tab[i].img);
    printf("\n\n");
}
void supeltliste(liste *L, int pos)
{
    int i;
    for (i = pos; i < (L->taille) - 1; i++)
        L->tab[i] = L->tab[i + 1];
    (L->taille)--;
}
void supoccliste(liste *L, complexe c)
{
    int i;
    for (i = 0; i < (L->taille); i++)
        if (L->tab[i].re == c.re && L->tab[i].img == c.img)
        {
            supeltliste(L, i);
            i--;
        }
}
liste cloner(liste L1)
{
    int i;
    liste L2;
    creerliste(&L2, L1.lmax);
    L2.taille = L1.taille;
    for (i = 0; i < L1.taille; i++)
    {
        L2.tab[i] = L1.tab[i];
    }
    return L2;
}
void trierliste(liste *L)
{
    complexe temp;
    int i, j;
    for (i = 0; i < (L->taille) - 1; i++)
        for (j = 0; j < (L->taille) - i - 1; j++)
            if (sqrt(pow(L->tab[j].re, 2) + pow(L->tab[j].img, 2)) > sqrt(pow(L->tab[j + 1].re, 2) + pow(L->tab[j + 1].img, 2)))
            {
                temp = L->tab[j];
                L->tab[j] = L->tab[j + 1];
                L->tab[j + 1] = temp;
            }
}
void detruireliste(liste *L)
{
    free(L->tab);
    L->taille = 0;
    L->lmax = 0;
}
main()
{
    liste L1, L2;
    complexe c1, c2, c;
    int i, n, b;
    creerliste(&L1, 5);
    printf("donnez le nombre de complexes à ajouter\n");
    scanf("%d", &n);
    for (i = 0; i < n; i++)
    {
        c1 = saisircomplexe(c1);
        adddebliste(&L1, c1);
    }
    printf("\n donnez la taille max de la 2em liste\n");
    scanf("%d", &L2.lmax);
    creerliste(&L2, L2.lmax);
    printf("\ndonnez le nombre de complexes à ajouter\n");
    scanf("%d", &b);
    for (i = 0; i < b; i++)
    {
        c2 = saisircomplexe(c2);
        adddebliste(&L2, c2);
    }
    trierliste(&L1);
    trierliste(&L2);
    printf("\nliste1:\n");
    afficherliste(&L1);
    printf("\nliste2:\n");
    afficherliste(&L2);
    c=saisircomplexe(c);
    supoccliste(&L2,c);
    printf("l'adresse de L1 est %p\n l'adresse de L2 est %p\n", &L1, &L2);
    printf("\nliste2:\n");
    afficherliste(&L2);
    printf("\nliste1:\n");
    afficherliste(&L1);
    detruireliste(&L1);
    printf("\nla liste1 est détruite\n");
    detruireliste(&L2);
    printf("la liste2 est détruite");
}
