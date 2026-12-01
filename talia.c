#include "talia.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void inicjalizuj_talie(Talia *talia) {
    int indeks = 0;

    for (int t = 0; t < LICZBA_TALII; t++) {
        for (int k = KIER; k <= PIK; k++) {
            for (int f = DWOJKA; f <= AS; f++) {
                talia->karty[indeks].kolor = (Kolor)k;
                talia->karty[indeks].figura = (Figura)f;
                indeks++;
            }
        }
    }
    talia->indeks_aktualny = 0;
}

void tasuj_talie(Talia *talia) {
    /* Algorytm Fishera-Yatesa */
    for (int i = ROZMIAR_TALII - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Karta temp = talia->karty[i];
        talia->karty[i] = talia->karty[j];
        talia->karty[j] = temp;
    }
    talia->indeks_aktualny = 0;
}

Karta dobierz_karte(Talia *talia) {
    /* Automatyczne przetasowanie, gdy w bucie zostanie mniej niz 15 kart */
    if (talia->indeks_aktualny >= ROZMIAR_TALII - 15) {
        tasuj_talie(talia);
    }
    return talia->karty[talia->indeks_aktualny++];
}

void wyczysc_reke(Reka *reka) {
    reka->liczba_kart = 0;
    reka->stawka = 0;
    reka->czy_podwojona = false;
}

void dodaj_karte_do_reki(Reka *reka, Karta karta) {
    if (reka->liczba_kart < MAKS_KART_W_RECE) {
        reka->karty[reka->liczba_kart] = karta;
        reka->liczba_kart++;
    }
}

bool wczytaj_profil(Gracz *gracz, const char *nazwa_pliku) {
    FILE *plik = fopen(nazwa_pliku, "r");
    if (plik == NULL) {
        return false;
    }

    if (fgets(gracz->nazwa, MAKS_NAZWA, plik) == NULL) {
        fclose(plik);
        return false;
    }

    /* Usuniecie znaku nowej linii z konca nazwy */
    size_t dlugosc = strlen(gracz->nazwa);
    if (dlugosc > 0 && gracz->nazwa[dlugosc - 1] == '\n') {
        gracz->nazwa[dlugosc - 1] = '\0';
    }

    if (fscanf(plik, "%d %d %d %d",
               &gracz->zetony,
               &gracz->wygrane,
               &gracz->przegrane,
               &gracz->remisy) != 4) {
        fclose(plik);
        return false;
    }

    fclose(plik);
    wyczysc_reke(&gracz->reka);
    return true;
}

bool zapisz_profil(const Gracz *gracz, const char *nazwa_pliku) {
    FILE *plik = fopen(nazwa_pliku, "w");
    if (plik == NULL) {
        return false;
    }

    fprintf(plik, "%s\n%d %d %d %d\n",
            gracz->nazwa,
            gracz->zetony,
            gracz->wygrane,
            gracz->przegrane,
            gracz->remisy);

    fclose(plik);
    return true;
}
