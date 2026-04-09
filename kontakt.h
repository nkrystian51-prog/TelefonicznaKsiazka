/**
* @file kontakt.h
 * @brief Definicje struktur i prototypy funkcji dla ksiazki telefonicznej.
 * @author Krystian Nowacki, Dawid Piechowski
 * @date 2026-04-02
 */

#ifndef KONTAKT_H
#define KONTAKT_H

/**
 * @struct Kontakt
 * @brief Struktura przechowujaca dane pojedynczego kontaktu.
 */
typedef struct Kontakt {
    int id;                /**< Unikalny numer ID kontaktu */
    char nazwisko[50];     /**< Nazwisko */
    char imie[50];         /**< Imie */
    char ulica[50];        /**< Ulica */
    char numer_domu[20];   /**< Numer domu lub mieszkania */
    char kod_pocztowy[15]; /**< Kod pocztowy w formacie XX-XXX */
    char miasto[50];       /**< Miasto */
    char telefon[20];      /**< Numer telefonu (9 cyfr) */

    struct Kontakt* poprzedni; /**< Wskaznik na poprzedni wezel w liscie */
    struct Kontakt* nastepny;  /**< Wskaznik na nastepny wezel w liscie */
} Kontakt;

// Glowne funkcje obslugujace liste
void dodajKontakt(Kontakt** poczatek, Kontakt** koniec);
void wyswietlKontakty(Kontakt* poczatek);
void zwolnijPamiec(Kontakt** poczatek, Kontakt** koniec);

// Funkcje pomocnicze i walidacyjne
void wczytajTekst(char* bufor, int rozmiar);
int sprawdzTelefon(const char* telefon);
int sprawdzKodPocztowy(const char* kod);
void formatujTekst(char* tekst);

#endif // KONTAKT_H