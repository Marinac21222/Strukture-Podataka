#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Definicija strukture za artikl
typedef struct _artikl {
    char naziv[50];
    float kolicina;
    float cijena;
    struct _artikl* next;
} Artikl;
typedef Artikl* ArtiklPos;

// Definicija strukture za račun
typedef struct _racun {
    char datum[11]; // Format YYYY-MM-DD + '\0'
    ArtiklPos artikli; // Pokazivač na dummy glavu artikala
    struct _racun* next;
} Racun;
typedef Racun* RacunPos;

int umetniArtiklSortirano(ArtiklPos head, const char* naziv, float kolicina, float cijena) {
    ArtiklPos novi = (ArtiklPos)malloc(sizeof(Artikl));
    if (novi == NULL) {
        printf("Malloc error\n");
        return -1;
    }
    strcpy(novi->naziv, naziv);
    novi->kolicina = kolicina;
    novi->cijena = cijena;
    novi->next = NULL;

    ArtiklPos trenutni = head;
    while (trenutni->next != NULL && strcmp(trenutni->next->naziv, naziv) < 0) {
        trenutni = trenutni->next;
    }

    novi->next = trenutni->next;
    trenutni->next = novi;

    return 0;
}

int umetniRacunSortirano(RacunPos head, const char* datum, ArtiklPos artikliHead) {
    RacunPos novi = (RacunPos)malloc(sizeof(Racun));
    if (novi == NULL) {
        printf("Malloc error\n");
        return -1;
    }
    strcpy(novi->datum, datum);
    novi->artikli = artikliHead;
    novi->next = NULL;

    RacunPos trenutni = head;
    while (trenutni->next != NULL && strcmp(trenutni->next->datum, datum) < 0) {
        trenutni = trenutni->next;
    }

    novi->next = trenutni->next;
    trenutni->next = novi;

    return 0;
}

int ucitajRacune(RacunPos headRacuna, const char* nazivGlavneDatoteke) {
    FILE* fGlavna = fopen(nazivGlavneDatoteke, "r");
    if (fGlavna == NULL) {
        printf("fopen error\n");
        return -1;
    }

    char linija[256];

    while (fgets(linija, sizeof(linija), fGlavna)) {
        linija[strcspn(linija, "\r\n")] = 0;
        if (strlen(linija) == 0) continue;

        FILE* fRacun = fopen(linija, "r");
        if (fRacun == NULL) {
            printf("fopen error: %s\n", linija);
            continue;
        }

        char datum[11];
        if (fgets(datum, sizeof(datum), fRacun) != NULL) {
            datum[strcspn(datum, "\r\n")] = 0;
        } else {
            fclose(fRacun);
            continue;
        }

    
        ArtiklPos artikliHead = (ArtiklPos)malloc(sizeof(Artikl));
        if (artikliHead == NULL) {
            printf("Malloc error\n");
            fclose(fRacun);
            fclose(fGlavna);
            return -1;
        }
        artikliHead->next = NULL;

        char redArtikla[256];
        while (fgets(redArtikla, sizeof(redArtikla), fRacun)) {
            redArtikla[strcspn(redArtikla, "\r\n")] = 0;
            if (strlen(redArtikla) == 0) continue;

            char naziv[50];
            float kolicina, cijena;

            if (sscanf(redArtikla, " %49[^,], %f, %f", naziv, &kolicina, &cijena) == 3) {
                umetniArtiklSortirano(artikliHead, naziv, kolicina, cijena);
            }
        }

        fclose(fRacun);
        umetniRacunSortirano(headRacuna, datum, artikliHead);
    }

    fclose(fGlavna);
    return 0;
}

int izvrsiUpit(RacunPos headRacuna, const char* trazeniArtikl, const char* datumOd, const char* datumDo) {
    float ukupnaKolicina = 0;
    float ukupnoNovca = 0;
    int pronadjeno = 0;

    RacunPos trenutniRacun = headRacuna->next;
    while (trenutniRacun != NULL) {
        if (strcmp(trenutniRacun->datum, datumOd) >= 0 && strcmp(trenutniRacun->datum, datumDo) <= 0) {
            ArtiklPos trenutniArtikl = trenutniRacun->artikli->next;
            while (trenutniArtikl != NULL) {
                if (strcmp(trenutniArtikl->naziv, trazeniArtikl) == 0) {
                    ukupnaKolicina += trenutniArtikl->kolicina;
                    ukupnoNovca += (trenutniArtikl->kolicina * trenutniArtikl->cijena);
                    pronadjeno = 1;
                }
                trenutniArtikl = trenutniArtikl->next;
            }
        }
        trenutniRacun = trenutniRacun->next;
    }

    printf("\nREZULTATI UPITA\n");
    printf("Artikl: %s\n", trazeniArtikl);
    printf("Razdoblje: od %s do %s\n", datumOd, datumDo);
    if (pronadjeno) {
        printf("Ukupno kupljena kolicina: %.2f\n", ukupnaKolicina);
        printf("Ukupno potroseni novac: %.2f EUR\n", ukupnoNovca);
    } else {
        printf("Zadani artikl nije pronaden u zadanom vremenskom razdoblju.\n");
    }
    printf("\n");

    return 0;
}

int oslobodiMemoriju(RacunPos headRacuna) {
    RacunPos tempRacun = NULL;
    while (headRacuna->next != NULL) {
        tempRacun = headRacuna->next;
        headRacuna->next = tempRacun->next;

        ArtiklPos tempArtikl = NULL;
        while (tempRacun->artikli->next != NULL) {
            tempArtikl = tempRacun->artikli->next;
            tempRacun->artikli->next = tempArtikl->next;
            free(tempArtikl);
        }
        free(tempRacun->artikli);
        free(tempRacun);
    }
    return 0;
}

int main() {
    Racun headRacuna = { .datum = "", .artikli = NULL, .next = NULL };

    if (ucitajRacune(&headRacuna, "Racuni/racuni.txt") != 0) {
        return 1;
    }

    char trazeniArtikl[50];
    char datumOd[11];
    char datumDo[11];

    printf("Unesite naziv artikla za pretragu: ");
    scanf(" %49[^\n]", trazeniArtikl);

    printf("Unesite pocetni datum (YYYY-MM-DD): ");
    scanf(" %10s", datumOd);

    printf("Unesite zavrsni datum (YYYY-MM-DD): ");
    scanf(" %10s", datumDo);

    izvrsiUpit(&headRacuna, trazeniArtikl, datumOd, datumDo);

    oslobodiMemoriju(&headRacuna);

    return 0;
}