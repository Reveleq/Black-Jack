#include "interfejs.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAKS_REKORDOW 100

typedef struct {
    char nazwa[MAKS_NAZWA];
    int zetony;
    int wygrane;
} WpisRekordu;

static const char *symbol_figury(Figura f) {
    switch (f) {
        case DWOJKA:     return "2";
        case TROJKA:     return "3";
        case CZWORKA:    return "4";
        case PIATKA:     return "5";
        case SZOSTKA:    return "6";
        case SIODEMKA:   return "7";
        case OSEMKA:     return "8";
        case DZIEWIATKA: return "9";
        case DZIESIATKA: return "10";
        case WALET:      return "J";
        case DAMA:       return "Q";
        case KROL:       return "K";
        case AS:         return "A";
        default:         return "?";
    }
}

static char znak_koloru(Kolor k) {
    /* H = Kier (Hearts), D = Karo (Diamonds), C = Trefl (Clubs), S = Pik (Spades) */
    switch (k) {
        case KIER:  return 'H';
        case KARO:  return 'D';
        case TREFL: return 'C';
        case PIK:   return 'S';
        default:    return '?';
    }
}

void wyczysc_ekran(void) {
    printf("\033[2J\033[H");
}

void wyswietl_menu_glowne(void) {
    printf("\n========================================\n");
    printf("               BLACKJACK                \n");
    printf("========================================\n");
    printf(" 1. Zagraj rozdanie\n");
    printf(" 2. Tabela rekordow (CSV)\n");
    printf(" 3. Zapisz profil i wyjdz\n");
    printf("----------------------------------------\n");
}

void rysuj_reke(const char *etykieta, const Reka *reka, bool ukryj_druga_karte) {
    if (ukryj_druga_karte && reka->liczba_kart > 0) {
        printf("%s (widoczne: %d + ? pkt):\n", etykieta, wartosc_karty(reka->karty[0]));
    } else {
        printf("%s (punkty: %d):\n", etykieta, oblicz_punkty(reka));
    }

    if (reka->liczba_kart == 0) {
        printf("  [brak kart]\n");
        return;
    }

    /* Rysowanie kart obok siebie w 5 wierszach ASCII */
    for (int wiersz = 0; wiersz < 5; wiersz++) {
        printf("  ");
        for (int i = 0; i < reka->liczba_kart; i++) {
            bool zakryta = (ukryj_druga_karte && i == 1);

            if (wiersz == 0 || wiersz == 4) {
                printf("+-----+ ");
            } else if (zakryta) {
                printf("|/////| ");
            } else if (wiersz == 1) {
                printf("|%-2s   | ", symbol_figury(reka->karty[i].figura));
            } else if (wiersz == 2) {
                printf("|  %c  | ", znak_koloru(reka->karty[i].kolor));
            } else if (wiersz == 3) {
                printf("|   %2s| ", symbol_figury(reka->karty[i].figura));
            }
        }
        printf("\n");
    }
}

void wyswietl_stol(const Gracz *gracz, const Reka *krupier, bool tura_gracza) {
    wyczysc_ekran();
    printf("====================================================\n");
    printf(" Gracz: %-18s | Zetony: %d | Stawka: %d\n",
           gracz->nazwa, gracz->zetony, gracz->reka.stawka);
    printf(" Legenda kolorow: H-Kier, D-Karo, C-Trefl, S-Pik\n");
    printf("====================================================\n\n");

    rysuj_reke("KRUPIER", krupier, tura_gracza);
    printf("\n");
    rysuj_reke("TWOJA REKA", &gracz->reka, false);
    printf("\n----------------------------------------------------\n");
}

void wyswietl_wynik_rundy(WynikRundy wynik, int zmiana_zetonow) {
    printf("\n>>> WYNIK RUNDY: ");
    switch (wynik) {
        case WYNIK_BLACKJACK_GRACZA:
            printf("NATURALNY BLACKJACK! Wyplata 3:2");
            break;
        case WYNIK_WYGRANA_GRACZA:
            printf("WYGRALES ROZDANIE!");
            break;
        case WYNIK_WYGRANA_KRUPIERA:
            printf("WYGRYWA KRUPIER.");
            break;
        case WYNIK_REMIS:
            printf("REMIS (PUSH) - zwrot stawki.");
            break;
    }

    if (zmiana_zetonow > 0) {
        printf(" (+%d zetonow)\n", zmiana_zetonow);
    } else if (zmiana_zetonow < 0) {
        printf(" (%d zetonow)\n", zmiana_zetonow);
    } else {
        printf(" (0 zetonow)\n");
    }
}

int wczytaj_liczbe_z_zakresu(const char *komunikat, int min, int max) {
    char bufor[64];

    while (true) {
        printf("%s (%d-%d): ", komunikat, min, max);
        if (fgets(bufor, sizeof(bufor), stdin) == NULL) {
            return min;
        }

        char *koniec = NULL;
        long wartosc = strtol(bufor, &koniec, 10);

        while (*koniec != '\0' && isspace((unsigned char)*koniec)) {
            koniec++;
        }

        if (koniec != bufor && *koniec == '\0' && wartosc >= min && wartosc <= max) {
            return (int)wartosc;
        }

        printf("Niepoprawna wartosc. Wpisz liczbe calkowita od %d do %d.\n", min, max);
    }
}

void wczytaj_nazwe_gracza(char *bufor, int rozmiar) {
    printf("Podaj swoj nick: ");
    if (fgets(bufor, rozmiar, stdin) == NULL) {
        strncpy(bufor, "Gracz", (size_t)rozmiar - 1);
        bufor[rozmiar - 1] = '\0';
        return;
    }

    size_t dl = strlen(bufor);
    if (dl > 0 && bufor[dl - 1] == '\n') {
        bufor[dl - 1] = '\0';
        dl--;
    }

    /* Zabezpieczenie formatu CSV przed separatorem */
    for (size_t i = 0; i < dl; i++) {
        if (bufor[i] == ',' || bufor[i] == ';') {
            bufor[i] = '_';
        }
    }

    if (dl == 0) {
        strncpy(bufor, "Gracz", (size_t)rozmiar - 1);
        bufor[rozmiar - 1] = '\0';
    }
}

AkcjaGracza pobierz_akcje_gracza(bool mozna_double) {
    printf("Dostepne ruchy:\n");
    printf("  1 - Hit (dobierz karte)\n");
    printf("  2 - Stand (pas)\n");
    if (mozna_double) {
        printf("  3 - Double Down (podwoj stawke i dobierz 1 karte)\n");
    }

    int maks_opcja = mozna_double ? 3 : 2;
    int wybor = wczytaj_liczbe_z_zakresu("Wybierz akcje", 1, maks_opcja);
    return (AkcjaGracza)wybor;
}

void dopisz_do_historii(const char *nazwa_pliku, const Gracz *gracz, const Reka *krupier, WynikRundy wynik) {
    FILE *plik = fopen(nazwa_pliku, "a");
    if (plik == NULL) {
        return;
    }

    time_t teraz = time(NULL);
    struct tm *czas_lokalny = localtime(&teraz);
    char znacznik_czasu[32] = "brak-daty";
    if (czas_lokalny != NULL) {
        strftime(znacznik_czasu, sizeof(znacznik_czasu), "%Y-%m-%d %H:%M:%S", czas_lokalny);
    }

    const char *opis_wyniku = "REMIS";
    if (wynik == WYNIK_BLACKJACK_GRACZA) {
        opis_wyniku = "BLACKJACK";
    } else if (wynik == WYNIK_WYGRANA_GRACZA) {
        opis_wyniku = "WYGRANA";
    } else if (wynik == WYNIK_WYGRANA_KRUPIERA) {
        opis_wyniku = "PRZEGRANA";
    }

    fprintf(plik, "[%s] Gracz: %s | Stawka: %d | Gracz: %d pkt, Krupier: %d pkt | Wynik: %s | Stan konta: %d\n",
            znacznik_czasu,
            gracz->nazwa,
            gracz->reka.stawka,
            oblicz_punkty(&gracz->reka),
            oblicz_punkty(krupier),
            opis_wyniku,
            gracz->zetony);

    fclose(plik);
}

void zapisz_i_wyswietl_rekordy(const char *nazwa_pliku, const Gracz *gracz) {
    WpisRekordu lista[MAKS_REKORDOW];
    int liczba_wpisow = 0;

    FILE *plik_odczyt = fopen(nazwa_pliku, "r");
    if (plik_odczyt != NULL) {
        char linia[128];
        /* Pomijamy naglowek CSV, jesli istnieje */
        if (fgets(linia, sizeof(linia), plik_odczyt) != NULL) {
            while (liczba_wpisow < MAKS_REKORDOW &&
                   fscanf(plik_odczyt, "%31[^,],%d,%d\n",
                          lista[liczba_wpisow].nazwa,
                          &lista[liczba_wpisow].zetony,
                          &lista[liczba_wpisow].wygrane) == 3) {
                liczba_wpisow++;
            }
        }
        fclose(plik_odczyt);
    }

    bool znaleziono = false;
    for (int i = 0; i < liczba_wpisow; i++) {
        if (strcmp(lista[i].nazwa, gracz->nazwa) == 0) {
            if (gracz->zetony > lista[i].zetony) {
                lista[i].zetony = gracz->zetony;
            }
            if (gracz->wygrane > lista[i].wygrane) {
                lista[i].wygrane = gracz->wygrane;
            }
            znaleziono = true;
            break;
        }
    }

    if (!znaleziono && liczba_wpisow < MAKS_REKORDOW) {
        strncpy(lista[liczba_wpisow].nazwa, gracz->nazwa, MAKS_NAZWA - 1);
        lista[liczba_wpisow].nazwa[MAKS_NAZWA - 1] = '\0';
        lista[liczba_wpisow].zetony = gracz->zetony;
        lista[liczba_wpisow].wygrane = gracz->wygrane;
        liczba_wpisow++;
    }

    /* Sortowanie malejaco po liczbie zetonow */
    for (int i = 0; i < liczba_wpisow - 1; i++) {
        for (int j = 0; j < liczba_wpisow - i - 1; j++) {
            if (lista[j].zetony < lista[j + 1].zetony) {
                WpisRekordu temp = lista[j];
                lista[j] = lista[j + 1];
                lista[j + 1] = temp;
            }
        }
    }

    FILE *plik_zapis = fopen(nazwa_pliku, "w");
    if (plik_zapis != NULL) {
        fprintf(plik_zapis, "Nick,RekordZetonow,Wygrane\n");
        for (int i = 0; i < liczba_wpisow; i++) {
            fprintf(plik_zapis, "%s,%d,%d\n",
                    lista[i].nazwa,
                    lista[i].zetony,
                    lista[i].wygrane);
        }
        fclose(plik_zapis);
    }

    printf("\n=== TABELA REKORDOW (TOP 10) ===\n");
    printf("%-4s %-20s %-10s %-10s\n", "Poz.", "Nick", "Zetony", "Wygrane");
    int limit = (liczba_wpisow < 10) ? liczba_wpisow : 10;
    for (int i = 0; i < limit; i++) {
        printf("%-4d %-20s %-10d %-10d\n",
               i + 1, lista[i].nazwa, lista[i].zetony, lista[i].wygrane);
    }
    printf("================================\n");
}
