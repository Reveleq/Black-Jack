#ifndef TALIA_H
#define TALIA_H

#include <stdbool.h>

#define LICZBA_TALII 4
#define ROZMIAR_TALII (52 * LICZBA_TALII)
#define MAKS_KART_W_RECE 12
#define MAKS_NAZWA 32

typedef enum {
    KIER = 0,
    KARO,
    TREFL,
    PIK
} Kolor;

typedef enum {
    DWOJKA = 2,
    TROJKA,
    CZWORKA,
    PIATKA,
    SZOSTKA,
    SIODEMKA,
    OSEMKA,
    DZIEWIATKA,
    DZIESIATKA,
    WALET,
    DAMA,
    KROL,
    AS
} Figura;

typedef struct {
    Figura figura;
    Kolor kolor;
} Karta;

typedef struct {
    Karta karty[ROZMIAR_TALII];
    int indeks_aktualny;
} Talia;

typedef struct {
    Karta karty[MAKS_KART_W_RECE];
    int liczba_kart;
    int stawka;
    bool czy_podwojona;
} Reka;

typedef struct {
    char nazwa[MAKS_NAZWA];
    int zetony;
    int wygrane;
    int przegrane;
    int remisy;
    Reka reka;
} Gracz;

/* Zarzadzanie talia i reka */
void inicjalizuj_talie(Talia *talia);
void tasuj_talie(Talia *talia);
Karta dobierz_karte(Talia *talia);
void wyczysc_reke(Reka *reka);
void dodaj_karte_do_reki(Reka *reka, Karta karta);

/* Obsluga pliku z profilem gracza (np. profil.txt) */
bool wczytaj_profil(Gracz *gracz, const char *nazwa_pliku);
bool zapisz_profil(const Gracz *gracz, const char *nazwa_pliku);

#endif
