/**
 * @file kontakt.c
 * @brief Implementacja logiki oraz walidacji danych (1. kamien milowy).
 * @author Krystian Nowacki, Dawid Piechowski
 * @date 2026-04-02
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "kontakt.h"

// Funkcje pomocnicze i walidacyjne

void wczytajTekst(char* bufor, int rozmiar) {
    if (fgets(bufor, rozmiar, stdin) != NULL) {
        bufor[strcspn(bufor, "\n")] = 0; // Usuniecie znaku entera z konca
    }
}

int sprawdzTelefon(const char* telefon) {
    if (strlen(telefon) != 9) return 0; // Wymagane dokladnie 9 znakow
    for (int i = 0; i < 9; i++) {
        if (!isdigit((unsigned char)telefon[i])) return 0; // Kazdy znak musi byc cyfra
    }
    return 1;
}

int sprawdzKodPocztowy(const char* kod) {
    if (strlen(kod) != 6) return 0; // Format XX-XXX ma 6 znakow

    // Sprawdzenie, czy struktura to "cyfra cyfra myslnik cyfra cyfra cyfra"
    if (isdigit((unsigned char)kod[0]) && isdigit((unsigned char)kod[1]) && kod[2] == '-' &&
        isdigit((unsigned char)kod[3]) && isdigit((unsigned char)kod[4]) && isdigit((unsigned char)kod[5])) {
        return 1;
    }
    return 0;
}

void formatujTekst(char* tekst) {
    if (tekst[0] != '\0') {
        // Jawne rzutowanie rozwiazuje problem ostrzezen "narrowing conversion"
        tekst[0] = (char)toupper((unsigned char)tekst[0]);

        for (int i = 1; tekst[i] != '\0'; i++) {
            tekst[i] = (char)tolower((unsigned char)tekst[i]);
        }
    }
}

// Glowne funkcje operujace na liscie

void dodajKontakt(Kontakt** poczatek, Kontakt** koniec) {
    Kontakt* nowy = (Kontakt*)malloc(sizeof(Kontakt));
    if (nowy == NULL) {
        printf("Blad: Nie mozna zaalokowac pamieci.\n");
        return;
    }

    // Automatyczne generowanie ID
    nowy->id = (*koniec == NULL) ? 1 : (*koniec)->id + 1;
    printf("\n*** Tworzenie nowego wpisu (ID: %d) ***\n", nowy->id);

    // Wymagane imie i jego formatowanie
    do {
        printf("Imie: ");
        wczytajTekst(nowy->imie, sizeof(nowy->imie));
    } while (strlen(nowy->imie) == 0);
    formatujTekst(nowy->imie);

    // Wymagane nazwisko i jego formatowanie
    do {
        printf("Nazwisko: ");
        wczytajTekst(nowy->nazwisko, sizeof(nowy->nazwisko));
    } while (strlen(nowy->nazwisko) == 0);
    formatujTekst(nowy->nazwisko);

    // Pobranie danych adresowych
    do { printf("Ulica: "); wczytajTekst(nowy->ulica, sizeof(nowy->ulica)); } while(strlen(nowy->ulica) == 0);
    do { printf("Nr domu/mieszkania: "); wczytajTekst(nowy->numer_domu, sizeof(nowy->numer_domu)); } while(strlen(nowy->numer_domu) == 0);

    do { printf("Miasto: "); wczytajTekst(nowy->miasto, sizeof(nowy->miasto)); } while(strlen(nowy->miasto) == 0);
    formatujTekst(nowy->miasto);

    // Walidacja kodu pocztowego
    do {
        printf("Kod pocztowy (format XX-XXX): ");
        wczytajTekst(nowy->kod_pocztowy, sizeof(nowy->kod_pocztowy));
        if (!sprawdzKodPocztowy(nowy->kod_pocztowy)) {
            printf("  Bledny format. Podaj prawidlowy kod, np. 25-314.\n");
        }
    } while (!sprawdzKodPocztowy(nowy->kod_pocztowy));

    // Walidacja numeru telefonu
    do {
        printf("Telefon (dokladnie 9 cyfr): ");
        wczytajTekst(nowy->telefon, sizeof(nowy->telefon));
        if (!sprawdzTelefon(nowy->telefon)) {
            printf("  Blad. Wpisz ciag 9 cyfr bez spacji i innych znakow.\n");
        }
    } while (!sprawdzTelefon(nowy->telefon));

    // Podpiecie wezla do listy dwukierunkowej
    nowy->nastepny = NULL;
    nowy->poprzedni = *koniec;

    if (*poczatek == NULL) {
        *poczatek = nowy;
    } else {
        (*koniec)->nastepny = nowy;
    }
    *koniec = nowy;

    printf("\nGotowe. Kontakt dodany do bazy pamieci.\n");
}

void wyswietlKontakty(Kontakt* poczatek) {
    if (poczatek == NULL) {
        printf("\nLista kontaktow jest obecnie pusta.\n");
        return;
    }

    Kontakt* obecny = poczatek;
    printf("\n%-4s | %-20s | %-15s | %-15s\n", "ID", "Imie i Nazwisko", "Miasto", "Telefon");
    printf("------------------------------------------------------------------\n");
    while (obecny != NULL) {
        printf("%-4d | %-9s %-10s | %-15s | %-15s\n",
               obecny->id, obecny->imie, obecny->nazwisko, obecny->miasto, obecny->telefon);
        obecny = obecny->nastepny;
    }
}

void zwolnijPamiec(Kontakt** poczatek, Kontakt** koniec) {
    Kontakt* obecny = *poczatek;
    while (obecny != NULL) {
        Kontakt* do_usuniecia = obecny;
        obecny = obecny->nastepny;
        free(do_usuniecia);
    }
    *poczatek = NULL;
    *koniec = NULL;
}