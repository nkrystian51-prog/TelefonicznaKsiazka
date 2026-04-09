/**
* @file main.c
 * @brief Glowny plik programu obslugujacy interfejs konsolowy.
 * @author Krystian Nowacki, Dawid Piechowski
 * @date 2026-04-02
 */

#include <stdio.h>
#include <stdlib.h>
#include "kontakt.h"

int main() {
    Kontakt* poczatek = NULL;
    Kontakt* koniec = NULL;
    int wybor = -1;
    char bufor[10];

    do {
        printf("\n=== KSIAZKA TELEFONICZNA ===\n");
        printf("1. Dodaj kontakt\n");
        printf("2. Wyswietl kontakty\n");
        printf("0. Zakoncz\n");
        printf("Wybor: ");

        if (fgets(bufor, sizeof(bufor), stdin) != NULL) {
            wybor = atoi(bufor);
        }

        switch (wybor) {
            case 1:
                dodajKontakt(&poczatek, &koniec);
                break;
            case 2:
                wyswietlKontakty(poczatek);
                break;
            case 0:
                printf("Zwalnianie pamieci i wychodzenie z programu...\n");
                break;
            default:
                if (bufor[0] != '0' && bufor[0] != '\n') {
                    printf("Niepoprawny wybor. Wybierz liczbe z menu.\n");
                }
                break;
        }
    } while (wybor != 0);

    // Czyste zwalnianie pamieci przed wyjsciem
    zwolnijPamiec(&poczatek, &koniec);

    return 0;
}