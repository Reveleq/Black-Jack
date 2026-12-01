#ifndef LOGIKA_H
#define LOGIKA_H

#include <stdbool.h>
#include "talia.h"

typedef enum {
    WYNIK_WYGRANA_GRACZA,
    WYNIK_BLACKJACK_GRACZA,
    WYNIK_WYGRANA_KRUPIERA,
    WYNIK_REMIS
} WynikRundy;

typedef enum {
    AKCJA_HIT = 1,
    AKCJA_STAND = 2,
    AKCJA_DOUBLE = 3
} AkcjaGracza;

/* Obliczanie punktow i sprawdzanie stanow */
int wartosc_karty(Karta karta);
int oblicz_punkty(const Reka *reka);
bool czy_blackjack(const Reka *reka);
bool czy_fura(const Reka *reka);
bool czy_mozna_double(const Gracz *gracz);

/* Przebieg rozgrywki i rozliczenie zetonow */
void rozdaj_poczatkowe_karty(Talia *talia, Gracz *gracz, Reka *krupier);
void wykonaj_ruch_gracza(Talia *talia, Gracz *gracz, AkcjaGracza akcja);
void tura_krupiera(Talia *talia, Reka *krupier);
WynikRundy rozstrzygnij_runde(Gracz *gracz, const Reka *krupier);

#endif
