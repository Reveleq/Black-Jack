#include "logika.h"

int wartosc_karty(Karta karta) {
    if (karta.figura >= DWOJKA && karta.figura <= DZIESIATKA) {
        return (int)karta.figura;
    }
    if (karta.figura == WALET || karta.figura == DAMA || karta.figura == KROL) {
        return 10;
    }
    return 11; /* AS domyslnie ma wartosc 11 */
}

int oblicz_punkty(const Reka *reka) {
    int suma = 0;
    int liczba_asow = 0;

    for (int i = 0; i < reka->liczba_kart; i++) {
        int wartosc = wartosc_karty(reka->karty[i]);
        suma += wartosc;
        if (reka->karty[i].figura == AS) {
            liczba_asow++;
        }
    }

    /* Redukcja wartosci Asow z 11 na 1, aby uniknac fury (> 21) */
    while (suma > 21 && liczba_asow > 0) {
        suma -= 10;
        liczba_asow--;
    }

    return suma;
}

bool czy_blackjack(const Reka *reka) {
    return (reka->liczba_kart == 2 && oblicz_punkty(reka) == 21);
}

bool czy_fura(const Reka *reka) {
    return (oblicz_punkty(reka) > 21);
}

bool czy_mozna_double(const Gracz *gracz) {
    return (gracz->reka.liczba_kart == 2 &&
            !gracz->reka.czy_podwojona &&
            gracz->zetony >= gracz->reka.stawka);
}

void rozdaj_poczatkowe_karty(Talia *talia, Gracz *gracz, Reka *krupier) {
    int aktualna_stawka = gracz->reka.stawka;

    wyczysc_reke(&gracz->reka);
    gracz->reka.stawka = aktualna_stawka;
    wyczysc_reke(krupier);

    /* Rozdanie naprzemienne: gracz, krupier, gracz, krupier */
    dodaj_karte_do_reki(&gracz->reka, dobierz_karte(talia));
    dodaj_karte_do_reki(krupier, dobierz_karte(talia));
    dodaj_karte_do_reki(&gracz->reka, dobierz_karte(talia));
    dodaj_karte_do_reki(krupier, dobierz_karte(talia));
}

void wykonaj_ruch_gracza(Talia *talia, Gracz *gracz, AkcjaGracza akcja) {
    if (akcja == AKCJA_HIT) {
        dodaj_karte_do_reki(&gracz->reka, dobierz_karte(talia));
    } else if (akcja == AKCJA_DOUBLE && czy_mozna_double(gracz)) {
        gracz->zetony -= gracz->reka.stawka;
        gracz->reka.stawka *= 2;
        gracz->reka.czy_podwojona = true;
        dodaj_karte_do_reki(&gracz->reka, dobierz_karte(talia));
    }
    /* Dla AKCJA_STAND nie dobieramy kart - tura gracza konczy sie w petli main */
}

void tura_krupiera(Talia *talia, Reka *krupier) {
    /* Krupier ma sztywna regule kasynowa: dobiera, dopoki ma mniej niz 17 pkt */
    while (oblicz_punkty(krupier) < 17) {
        dodaj_karte_do_reki(krupier, dobierz_karte(talia));
    }
}

WynikRundy rozstrzygnij_runde(Gracz *gracz, const Reka *krupier) {
    /* Zaklad poczatkowy jest pobierany z konta gracza przed rozdaniem kart */
    if (czy_fura(&gracz->reka)) {
        gracz->przegrane++;
        return WYNIK_WYGRANA_KRUPIERA;
    }

    bool bj_gracz = czy_blackjack(&gracz->reka);
    bool bj_krupier = czy_blackjack(krupier);

    if (bj_gracz && bj_krupier) {
        gracz->zetony += gracz->reka.stawka;
        gracz->remisy++;
        return WYNIK_REMIS;
    }

    if (bj_gracz) {
        /* Naturalny Blackjack wyplaca 3:2 (zwrot stawki + 1.5x stawki) */
        gracz->zetony += gracz->reka.stawka + (gracz->reka.stawka * 3) / 2;
        gracz->wygrane++;
        return WYNIK_BLACKJACK_GRACZA;
    }

    if (bj_krupier) {
        gracz->przegrane++;
        return WYNIK_WYGRANA_KRUPIERA;
    }

    int pkt_gracz = oblicz_punkty(&gracz->reka);
    int pkt_krupier = oblicz_punkty(krupier);

    if (czy_fura(krupier) || pkt_gracz > pkt_krupier) {
        gracz->zetony += gracz->reka.stawka * 2;
        gracz->wygrane++;
        return WYNIK_WYGRANA_GRACZA;
    }

    if (pkt_gracz < pkt_krupier) {
        gracz->przegrane++;
        return WYNIK_WYGRANA_KRUPIERA;
    }

    gracz->zetony += gracz->reka.stawka;
    gracz->remisy++;
    return WYNIK_REMIS;
}
