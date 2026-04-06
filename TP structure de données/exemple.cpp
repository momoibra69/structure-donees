#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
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

void saisirComplexe(complexe *c)
{
	printf("\nDonner la partie reelle: ");
	scanf("%f", &c->re);
	printf("\nDonner la partie imaginaire: ");
	scanf("%f", &c->img);
}

void afficherComplexe(complexe c)
{
	printf("%.2f+i(%.2f)\n", c.re, c.img);
}

void creerListe(liste *L, int lmax)
{
	L->taille = 0;
	L->lmax = lmax;
	L->tab = (complexe *)malloc(lmax * sizeof(complexe));
}

void insererDebutListe(liste *L, complexe c)
{
	int i;
	if (L->taille == L->lmax)
	{
		L->lmax += 5;
		L->tab = (complexe *)realloc(L->tab, L->lmax);
	}
	for (i = L->taille; i > 0; i--)
		L->tab[i] = L->tab[i - 1];
	L->tab[0] = c;
	L->taille++;
}

void afficherListe(liste L)
{
	int i;
	printf("\nLa taille reel est: %d", L.taille);
	printf("\nLa taille maximal est: %d\n", L.lmax);
	for (i = 0; i < L.taille; i++)
	{
		printf("\nT[%d]= ", i);
		afficherComplexe(L.tab[i]);
	}
}

void supprimerEltListePos(liste *L, int pos)
{
	int i;
	complexe temp;
	for (i = pos; i < L->taille; i++)
	{
		temp = L->tab[pos];
		L->tab[pos] = L->tab[pos + 1];
		L->tab[pos + 1] = temp;
	}
	(L->taille)--;
}

int complexeCmp(complexe c1, complexe c2)
{
	if (c1.re == c2.re)
	{
		if (c1.img == c2.img)
			return 1;
	}
	return 0;
}

void supprimerOccuListe(liste *L, complexe c)
{
	int i;
	for (i = 0; i < L->taille - 1; i++)
		if (complexeCmp(L->tab[i], c) == 1)
		{
			supprimerEltListePos(L, i);
			i--;
		}
}

void clonerListe(liste L, liste *LC)
{
	int i;
	LC->lmax = L.lmax;
	LC->tab = (complexe *)malloc(L.lmax * sizeof(complexe));
	LC->taille = L.taille;
	for (i = 0; i < L.taille; i++)
		LC->tab[i] = L.tab[i];
}

float module(complexe c)
{
	return sqrt(pow(c.re, 2) + pow(c.img, 2));
}

void trierListe(liste L)
{
	int i, j;
	complexe temp;
	for (i = 0; i < L.taille - 1; i++)
	{
		for (j = i + 1; j < L.taille; j++)
		{
			if (module(L.tab[i]) > module(L.tab[j]))
			{
				temp = L.tab[i];
				L.tab[i] = L.tab[j];
				L.tab[j] = temp;
			}
		}
	}
}

void detruireListe(liste *L)
{
	free(L->tab);
	L->tab = NULL;
	L->taille = 0;
	L->lmax = 0;
}

int main()
{
	int i;
	liste L, LC;
	complexe c;
	creerListe(&L, 5);
	for (i = 0; i < 3; i++)
	{
		saisirComplexe(&c);
		insererDebutListe(&L, c);
	}
	afficherListe(L);

	//	saisirComplexe(&c);
	//	supprimerOccuListe(&L, c);

	//	clonerListe(L, &LC);
	//	afficherListe(LC);

	//	trierListe(L);
	//	afficherListe(L);

	getch();
}
