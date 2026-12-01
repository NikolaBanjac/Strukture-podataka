#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAZIV 64			/* najveca duljina naziva artikla */
#define MAX_DATOTEKA 256		/* najveca duljina imena datoteke racuna */

struct Artikl;
typedef struct Artikl* PozicijaA;
struct Artikl {
	char naziv[MAX_NAZIV];
	int kolicina;
	float cijena;
	PozicijaA next;
};

struct Racun;
typedef struct Racun* PozicijaR;
struct Racun {
	char datum[11];
	struct Artikl artikli; /* head liste artikala */
	PozicijaR next;
};

PozicijaR noviRacun(char* datum);
PozicijaA noviArtikl(char* naziv, int kolicina, float cijena);
int insertSortedRacun(PozicijaR head, PozicijaR novi);
int insertSortedArtikl(PozicijaA head, PozicijaA novi);
int citajRacun(char* imeDatoteke, PozicijaR head);
int citajRacune(char* imeDatoteke, PozicijaR head);
int upit(PozicijaR head, char* naziv, char* od, char* doDatuma);
int ispisi(PozicijaR head);
int oslobodi(PozicijaR head);

int main()
{

	struct Racun Head = { .datum = { 0 }, .artikli = { .naziv = { 0 }, .kolicina = 0, .cijena = 0, .next = NULL }, .next = NULL };
	char naziv[MAX_NAZIV] = { 0 };
	char od[11] = { 0 };
	char doDatuma[11] = { 0 };

	if (citajRacune("racuni.txt", &Head) != 0)
		return 1;
	
	ispisi(&Head);

	printf("Naziv artikla: ");
	scanf(" %63[^\n]", naziv);
	printf("Od datuma (YYYY-MM-DD): ");
	scanf("%10s", od);
	printf("Do datuma (YYYY-MM-DD): ");
	scanf("%10s", doDatuma);

	upit(&Head, naziv, od, doDatuma);

	oslobodi(&Head);
	return 0;
}

PozicijaR noviRacun(char* datum)
{
	PozicijaR q = (PozicijaR)malloc(sizeof(struct Racun));
	if (q == NULL)
		return NULL;
	strcpy(q->datum, datum);
	q->artikli.naziv[0] = '\0';
	q->artikli.kolicina = 0;
	q->artikli.cijena = 0;
	q->artikli.next = NULL;
	q->next = NULL;
	return q;
}

PozicijaA noviArtikl(char* naziv, int kolicina, float cijena)
{
	PozicijaA q = (PozicijaA)malloc(sizeof(struct Artikl));
	if (q == NULL)
		return NULL;
	strcpy(q->naziv, naziv);
	q->kolicina = kolicina;
	q->cijena = cijena;
	q->next = NULL;
	return q;
}

int insertSortedRacun(PozicijaR head, PozicijaR novi)
{
	PozicijaR prev = head;		/* pomicemo se dok je sljedeci racun stariji od novog */
	while (prev->next != NULL && strcmp(prev->next->datum, novi->datum) < 0)
		prev = prev->next;		/* umetni novi iza prev */
	novi->next = prev->next;
	prev->next = novi;
	return 0;
}

/* artikli sortirani po nazivu */
int insertSortedArtikl(PozicijaA head, PozicijaA novi)
{
	PozicijaA prev = head;		/* pomicemo se dok je sljedeci racun stariji od novog */
	while (prev->next != NULL && strcmp(prev->next->naziv, novi->naziv) < 0)
		prev = prev->next;
	novi->next = prev->next;
	prev->next = novi;
	return 0;
}

int citajRacun(char* imeDatoteke, PozicijaR head)  /* Cita jednu datoteku racuna: prvi redak datum, ostali redci artikli */
{
	FILE* fp = fopen(imeDatoteke, "r");
	char datum[11] = { 0 };
	char naziv[MAX_NAZIV] = { 0 };
	int kolicina = 0;
	float cijena = 0;
	PozicijaR r = NULL;
	PozicijaA a = NULL;

	if (fp == NULL) {
		printf("Ne mogu otvoriti %s\n", imeDatoteke);
		return -1;
	}
	if (fscanf(fp, "%10s", datum) != 1) {
		fclose(fp);
		return -1;
	}
	r = noviRacun(datum);
	if (r == NULL) {
		fclose(fp);
		return -1;
	}
	while (fscanf(fp, " %63[^,], %d, %f", naziv, &kolicina, &cijena) == 3) {
		a = noviArtikl(naziv, kolicina, cijena);
		if (a == NULL)
			break;
		insertSortedArtikl(&r->artikli, a);
	}
	fclose(fp);
	insertSortedRacun(head, r);		/* kad je racun gotov, umetni ga u glavnu listu po datumu */
	return 0;
}

int citajRacune(char* imeDatoteke, PozicijaR head)
{
	FILE* fp = fopen(imeDatoteke, "r");
	char imeRacuna[MAX_DATOTEKA] = { 0 };

	if (fp == NULL) {
		printf("Ne mogu otvoriti %s\n", imeDatoteke);
		return -1;
	}
	while (fscanf(fp, "%255s", imeRacuna) == 1)
		citajRacun(imeRacuna, head);
	fclose(fp);
	return 0;
}

int upit(PozicijaR head, char* naziv, char* od, char* doDatuma)
{
	PozicijaR r = head->next;
	PozicijaA a = NULL;
	float ukupno = 0;
	int kolicina = 0;

	while (r != NULL && strcmp(r->datum, doDatuma) <= 0) {		/* racun je unutar razdoblja */
		if (strcmp(r->datum, od) >= 0) {
			a = r->artikli.next;		/* artikli su sortirani po nazivu pa stajemo cim naziv postane veci od trazenog */
			while (a != NULL && strcmp(a->naziv, naziv) <= 0) {
				if (strcmp(a->naziv, naziv) == 0) {
					ukupno += a->kolicina * a->cijena;
					kolicina += a->kolicina;
				}
				a = a->next;
			}
		}
		r = r->next;
	}
	printf("Artikl %s, %s do %s: potroseno %.2f, kupljeno kolicina %d\n", naziv, od, doDatuma, ukupno, kolicina);
	return 0;
}

int ispisi(PozicijaR head)
{
	PozicijaR r = head->next;
	PozicijaA a = NULL;
	while (r != NULL) {
		printf("%s\n", r->datum);
		for (a = r->artikli.next; a != NULL; a = a->next)
			printf("   %s, %d, %.2f\n", a->naziv, a->kolicina, a->cijena);
		r = r->next;
	}
	return 0;
}

int oslobodi(PozicijaR head)
{
	PozicijaR r = NULL;
	PozicijaA a = NULL;
	while (head->next != NULL) {
		r = head->next;
		head->next = r->next;
		while (r->artikli.next != NULL) {
			a = r->artikli.next;
			r->artikli.next = a->next;
			free(a);
		}
		free(r);
	}
	return 0;
}