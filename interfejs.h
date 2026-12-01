#ifndef INTERFEJS_H
#define INTERFEJS_H

#include <stdbool.h>
#include "talia.h"
#include "logika.h"

/* Wyswietlanie w konsoli */
void wyczysc_ekran(void);
void wyswietl_menu_glowne(void);
void rysuj_reke(const char *etykieta, const Reka *reka, bool ukryj_druga_karte);
void wyswietl_stol(const Gracz *gracz, const Reka *krupier, bool tura_gracza);
void wyswietl_wynik_rundy(WynikRundy wynik, int zmiana_zetonow);

/* Bezpieczne pobieranie danych od uzytkownika */
int wczytaj_liczbe_z_zakresu(const char *komunikat, int min, int max);
void wczytaj_nazwe_gracza(char *bufor, int rozmiar);
AkcjaGracza pobierz_akcje_gracza(bool mozna_double);

/* Raporty i zapis do plikow (historia.txt, rekordy.csv) */
void dopisz_do_historii(const char *nazwa_pliku, const Gracz *gracz, const Reka *krupier, WynikRundy wynik);
void zapisz_i_wyswietl_rekordy(const char *nazwa_pliku, const Gracz *gracz);

#endif
