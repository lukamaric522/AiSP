#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct Cvor {
    int podatak;
    struct Cvor* sljedeci;
};

struct Cvor* vrh = NULL;
struct Cvor* pocetak = NULL;
struct Cvor* kraj = NULL;

void push() {
    struct Cvor* novi = malloc(sizeof(struct Cvor));

    if (novi == NULL) {
        printf("Greska pri alokaciji memorije!\n");
        return;
    }

    novi->podatak = rand() % 91 + 10;
    novi->sljedeci = vrh;
    vrh = novi;

    printf("Dodani broj na stog: %d\n", novi->podatak);
}

void pop() {
    if (vrh == NULL) {
        printf("Stog je prazan!\n");
        return;
    }

    struct Cvor* temp = vrh;

    printf("Uklonjeni broj sa stoga: %d\n", vrh->podatak);

    vrh = vrh->sljedeci;
    free(temp);
}

void ispisStoga() {
    struct Cvor* temp = vrh;

    if (vrh == NULL) {
        printf("Stog je prazan!\n");
        return;
    }

    printf("Stog: ");

    while (temp != NULL) {
        printf("%d ", temp->podatak);
        temp = temp->sljedeci;
    }

    printf("\n");
}

void enqueue() {
    struct Cvor* novi = malloc(sizeof(struct Cvor));

    if (novi == NULL) {
        printf("Greska pri alokaciji memorije!\n");
        return;
    }

    novi->podatak = rand() % 91 + 10;
    novi->sljedeci = NULL;

    if (pocetak == NULL) {
        pocetak = novi;
        kraj = novi;
    }
    else {
        kraj->sljedeci = novi;
        kraj = novi;
    }

    printf("Dodani broj u red: %d\n", novi->podatak);
}

void dequeue() {
    if (pocetak == NULL) {
        printf("Red je prazan!\n");
        return;
    }

    struct Cvor* temp = pocetak;

    printf("Uklonjeni broj iz reda: %d\n", pocetak->podatak);

    pocetak = pocetak->sljedeci;

    if (pocetak == NULL) {
        kraj = NULL;
    }

    free(temp);
}

void ispisReda() {
    struct Cvor* temp = pocetak;

    if (pocetak == NULL) {
        printf("Red je prazan!\n");
        return;
    }

    printf("Red: ");

    while (temp != NULL) {
        printf("%d ", temp->podatak);
        temp = temp->sljedeci;
    }

    printf("\n");
}

int main() {
    int izbor, podizbor;

    srand(time(NULL));

    do {
        printf("\n========== GLAVNI IZBORNIK ==========\n");
        printf("1. Rad sa stogom\n");
        printf("2. Rad sa redom\n");
        printf("0. Izlaz iz programa\n");
        printf("Odabir: ");
        scanf("%d", &izbor);

        switch (izbor) {
        case 1:
            do {
                printf("\n---------- STOG ----------\n");
                printf("1. PUSH\n");
                printf("2. POP\n");
                printf("3. Ispis stoga\n");
                printf("0. Povratak\n");
                printf("Odabir: ");
                scanf("%d", &podizbor);

                switch (podizbor) {
                case 1:
                    push();
                    break;
                case 2:
                    pop();
                    break;
                case 3:
                    ispisStoga();
                    break;
                case 0:
                    break;
                default:
                    printf("Neispravan odabir!\n");
                }
            } while (podizbor != 0);
            break;

        case 2:
            do {
                printf("\n---------- RED ----------\n");
                printf("1. ENQUEUE\n");
                printf("2. DEQUEUE\n");
                printf("3. Ispis reda\n");
                printf("0. Povratak\n");
                printf("Odabir: ");
                scanf("%d", &podizbor);

                switch (podizbor) {
                case 1:
                    enqueue();
                    break;
                case 2:
                    dequeue();
                    break;
                case 3:
                    ispisReda();
                    break;
                case 0:
                    break;
                default:
                    printf("Neispravan odabir!\n");
                }
            } while (podizbor != 0);
            break;

        case 0:
            printf("Kraj programa!\n");
            break;

        default:
            printf("Neispravan odabir!\n");
        }

    } while (izbor != 0);

    while (vrh != NULL) {
        struct Cvor* temp = vrh;
        vrh = vrh->sljedeci;
        free(temp);
    }

    while (pocetak != NULL) {
        struct Cvor* temp = pocetak;
        pocetak = pocetak->sljedeci;
        free(temp);
    }

    return 0;
}
