#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "talia.h"
#include "logika.h"
#include "interfejs.h"

#define PLIK_PROFIL "profil.txt"
#define PLIK_HISTORIA "historia.txt"
#define PLIK_REKORDY "rekordy.csv"
#define STARTOWE_ZETONY 1000

static void rozegraj_runde(Talia *talia, Gracz *gracz) {
    if (gracz->zetony <= 0) {
        printf("\nBrak zetonow na koncie! Przyznano pakiet ratunkowy: 500 zetonow.\n");
        gracz->zetony = 500;
    }

    int zetony_przed_runda = gracz->zetony;
    int stawka = wczytaj_liczbe_z_zakresu("\nPodaj stawke zakladu", 1, gracz->zetony);

    gracz->zetony -= stawka;
    gracz->reka.stawka = stawka;

    Reka krupier;
    rozdaj_poczatkowe_karty(talia, gracz, &krupier);

    /* Jesli ktos ma naturalnego Blackjacka od razu po rozdaniu, pomijamy dobieranie */
    if (!czy_blackjack(&gracz->reka) && !czy_blackjack(&krupier)) {
        while (true) {
            wyswietl_stol(gracz, &krupier, true);

            if (czy_fura(&gracz->reka) || oblicz_punkty(&gracz->reka) == 21) {
                break;
            }

            AkcjaGracza akcja = pobierz_akcje_gracza(czy_mozna_double(gracz));
            wykonaj_ruch_gracza(talia, gracz, akcja);

            if (akcja == AKCJA_STAND || akcja == AKCJA_DOUBLE) {
                break;
            }
        }

        if (!czy_fura(&gracz->reka)) {
            tura_krupiera(talia, &krupier);
        }
    }

    /* Odkrycie drugiej karty krupiera i rozliczenie rundy */
    wyswietl_stol(gracz, &krupier, false);
    WynikRundy wynik = rozstrzygnij_runde(gracz, &krupier);
    int zmiana_zetonow = gracz->zetony - zetony_przed_runda;

    wyswietl_wynik_rundy(wynik, zmiana_zetonow);
    dopisz_do_historii(PLIK_HISTORIA, gracz, &krupier, wynik);
    zapisz_profil(gracz, PLIK_PROFIL);
}

int main(void) {
    srand((unsigned int)time(NULL));

    Talia talia;
    inicjalizuj_talie(&talia);
    tasuj_talie(&talia);

    Gracz gracz = {0};

    if (wczytaj_profil(&gracz, PLIK_PROFIL)) {
        printf("Wczytano profil gracza: %s (zetony: %d, bilans: %dW/%dP/%dR)\n",
               gracz.nazwa, gracz.zetony, gracz.wygrane, gracz.przegrane, gracz.remisy);
    } else {
        wczytaj_nazwe_gracza(gracz.nazwa, MAKS_NAZWA);
        gracz.zetony = STARTOWE_ZETONY;
        zapisz_profil(&gracz, PLIK_PROFIL);
    }

    bool dziala = true;
    while (dziala) {
        printf("\nGracz: %s | Zetony: %d | W: %d | P: %d | R: %d\n",
               gracz.nazwa, gracz.zetony, gracz.wygrane, gracz.przegrane, gracz.remisy);
        wyswietl_menu_glowne();

        int wybor = wczytaj_liczbe_z_zakresu("Wybierz opcje", 1, 3);
        switch (wybor) {
            case 1:
                rozegraj_runde(&talia, &gracz);
                break;
            case 2:
                zapisz_i_wyswietl_rekordy(PLIK_REKORDY, &gracz);
                break;
            case 3:
                zapisz_profil(&gracz, PLIK_PROFIL);
                zapisz_i_wyswietl_rekordy(PLIK_REKORDY, &gracz);
                printf("Zapisano stan gry. Do zobaczenia!\n");
                dziala = false;
                break;
        }
    }

    return 0;
}
