#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Cvor {
    int podatak;
    int prioritet;
    struct Cvor* sljedeci;
} Cvor;

typedef struct {
    Cvor* vrh;
    int broj;
    int max;
} Stog;

typedef struct {
    Cvor* pocetak;
} Red;

void ispisStoga(Stog* s) {
    if (s->vrh == NULL) {
        printf("Stog je prazan!\n");
        return;
    }

    Cvor* p = s->vrh;

    printf("Trenutni stog: ");

    do {
        printf("%d ", p->podatak);
        p = p->sljedeci;
    } while (p != s->vrh);

    printf("\nBroj elemenata: %d/%d\n", s->broj, s->max);
}

void push(Stog* s) {
    if (s->broj == s->max) {
        printf("Stog je pun!\n");
        ispisStoga(s);
        return;
    }

    Cvor* novi = malloc(sizeof(Cvor));

    if (novi == NULL) {
        printf("Greska pri alokaciji!\n");
        return;
    }

    novi->podatak = rand() % 91 + 10;
    novi->prioritet = 0;

    if (s->vrh == NULL) {
        novi->sljedeci = novi;
    }
    else {
        Cvor* zadnji = s->vrh;

        while (zadnji->sljedeci != s->vrh)
            zadnji = zadnji->sljedeci;

        novi->sljedeci = s->vrh;
        zadnji->sljedeci = novi;
    }

    s->vrh = novi;
    s->broj++;

    printf("PUSH: dodan je element %d\n", novi->podatak);
    ispisStoga(s);
}

void pop(Stog* s) {
    if (s->vrh == NULL) {
        printf("Stog je prazan!\n");
        return;
    }

    Cvor* brisi = s->vrh;
    int vrijednost = brisi->podatak;

    if (s->vrh->sljedeci == s->vrh) {
        s->vrh = NULL;
    }
    else {
        Cvor* zadnji = s->vrh;

        while (zadnji->sljedeci != s->vrh)
            zadnji = zadnji->sljedeci;

        s->vrh = s->vrh->sljedeci;
        zadnji->sljedeci = s->vrh;
    }

    free(brisi);
    s->broj--;

    printf("POP: uklonjen je element %d\n", vrijednost);
    ispisStoga(s);
}

void oslobodiStog(Stog* s) {
    while (s->vrh != NULL)
        pop(s);
}

void ispisReda(Red* r) {
    if (r->pocetak == NULL) {
        printf("Red je prazan!\n");
        return;
    }

    Cvor* p = r->pocetak;

    printf("Trenutni red:\n");

    while (p != NULL) {
        printf("[%d | Prioritet: %d] -> ",
            p->podatak, p->prioritet);

        p = p->sljedeci;
    }

    printf("NULL\n");
}

void insert(Red* r) {
    Cvor* novi = malloc(sizeof(Cvor));

    if (novi == NULL) {
        printf("Greska pri alokaciji!\n");
        return;
    }

    novi->podatak = rand() % 91 + 10;
    novi->prioritet = rand() % 5 + 1;
    novi->sljedeci = NULL;

    if (r->pocetak == NULL ||
        novi->prioritet > r->pocetak->prioritet) {

        novi->sljedeci = r->pocetak;
        r->pocetak = novi;

    }
    else {
        Cvor* p = r->pocetak;

        while (p->sljedeci != NULL &&
            p->sljedeci->prioritet >= novi->prioritet) {
            p = p->sljedeci;
        }

        novi->sljedeci = p->sljedeci;
        p->sljedeci = novi;
    }

    printf("INSERT: dodan je element %d s prioritetom %d\n",
        novi->podatak, novi->prioritet);

    ispisReda(r);
}

void removeElement(Red* r) {
    if (r->pocetak == NULL) {
        printf("Red je prazan!\n");
        return;
    }

    Cvor* brisi = r->pocetak;

    printf("REMOVE: uklonjen je element %d s prioritetom %d\n",
        brisi->podatak, brisi->prioritet);

    r->pocetak = r->pocetak->sljedeci;

    free(brisi);

    ispisReda(r);
}

void oslobodiRed(Red* r) {
    while (r->pocetak != NULL) {
        Cvor* brisi = r->pocetak;
        r->pocetak = r->pocetak->sljedeci;
        free(brisi);
    }
}

int main() {
    srand(time(NULL));

    Stog s;
    Red r;

    s.vrh = NULL;
    s.broj = 0;
    s.max = 0;

    r.pocetak = NULL;

    int izbor, operacija;

    do {
        printf("\n========== GLAVNI IZBORNIK ==========\n");
        printf("1. Cirkularni stog\n");
        printf("2. Red s prioritetom\n");
        printf("0. Izlaz\n");
        printf("Odabir: ");
        scanf("%d", &izbor);

        if (izbor == 1) {
            printf("\nUnesite maksimalan broj elemenata stoga: ");
            scanf("%d", &s.max);

            if (s.max <= 0) {
                printf("Kapacitet mora biti pozitivan!\n");
                s.max = 0;
                continue;
            }

            s.vrh = NULL;
            s.broj = 0;

            do {
                printf("\n========== CIRKULARNI STOG ==========\n");
                printf("1. PUSH - dodavanje elementa\n");
                printf("2. POP - uklanjanje elementa\n");
                printf("3. ISPIS stoga\n");
                printf("0. Povratak\n");
                printf("Odabir: ");
                scanf("%d", &operacija);

                switch (operacija) {
                case 1:
                    push(&s);
                    break;

                case 2:
                    pop(&s);
                    break;

                case 3:
                    ispisStoga(&s);
                    break;

                case 0:
                    break;

                default:
                    printf("Neispravan odabir!\n");
                }

            } while (operacija != 0);

            oslobodiStog(&s);
            s.max = 0;
        }

        else if (izbor == 2) {
            r.pocetak = NULL;

            do {
                printf("\n========== RED S PRIORITETOM ==========\n");
                printf("1. INSERT - dodavanje elementa\n");
                printf("2. REMOVE - uklanjanje elementa\n");
                printf("3. ISPIS reda\n");
                printf("0. Povratak\n");
                printf("Odabir: ");
                scanf("%d", &operacija);

                switch (operacija) {
                case 1:
                    insert(&r);
                    break;

                case 2:
                    removeElement(&r);
                    break;

                case 3:
                    ispisReda(&r);
                    break;

                case 0:
                    break;

                default:
                    printf("Neispravan odabir!\n");
                }

            } while (operacija != 0);

            oslobodiRed(&r);
        }

        else if (izbor != 0) {
            printf("Neispravan odabir!\n");
        }

    } while (izbor != 0);

    printf("\nKraj programa!\n");

    return 0;
}
