#include <cstdio>

const int MAX_LINIA = 100;
const int MAX_SCIEZKA = 100;
const int PUSTY_KLUCZ = -1;

struct Wezel {
    int klucz;
    Wezel** potomkowie;
};

Wezel* utworz_wezel() {
    Wezel* nowy = new Wezel;
    nowy->klucz = PUSTY_KLUCZ;
    nowy->potomkowie = nullptr;
    return nowy;
}

void wstaw(Wezel* korzen, int x, int n, int k) {
    Wezel* aktualny = korzen;
    long long div = x;
    bool pierwszy_poziom = true;

    while (true) {
        if (aktualny->klucz == x) {
            printf("%d exist\n", x);
            return;
        }

        if (aktualny->klucz == PUSTY_KLUCZ) {
            aktualny->klucz = x;
            return;
        }

        int indeks;
        int rozmiar_tablicy;

        if (pierwszy_poziom) {
            indeks = div % n;
            div = div / n;
            rozmiar_tablicy = n;
            pierwszy_poziom = false;
        }
        else {
            indeks = div % k;
            div = div / k;
            rozmiar_tablicy = k;
        }

        if (aktualny->potomkowie == nullptr) {
            aktualny->potomkowie = new Wezel * [rozmiar_tablicy];
            for (int i = 0; i < rozmiar_tablicy; i++) {
                aktualny->potomkowie[i] = nullptr;
            }
        }

        if (aktualny->potomkowie[indeks] == nullptr) {
            aktualny->potomkowie[indeks] = utworz_wezel();
        }

        aktualny = aktualny->potomkowie[indeks];
    }
}

bool szukaj(Wezel* korzen, int x, int n, int k) {
    Wezel* aktualny = korzen;
    long long div = x;
    bool pierwszy_poziom = true;

    while (aktualny != nullptr) {
        if (aktualny->klucz == x) {
            return true;
        }

        if (aktualny->klucz == PUSTY_KLUCZ) {
            return false;
        }

        if (aktualny->potomkowie == nullptr) {
            return false;
        }

        int indeks;
        if (pierwszy_poziom) {
            indeks = div % n;
            div = div / n;
            pierwszy_poziom = false;
        }
        else {
            indeks = div % k;
            div = div / k;
        }

        aktualny = aktualny->potomkowie[indeks];
    }

    return false;
}

Wezel* znajdz_lisc(Wezel* startowy, int rozmiar_startowy, int rozmiar_inny, Wezel** rodzic_ptr, int* indeks_ptr) {
    Wezel* aktualny = startowy;
    *rodzic_ptr = nullptr;
    *indeks_ptr = -1;

    while (aktualny != nullptr && aktualny->potomkowie != nullptr) {
        int rozmiar = (aktualny == startowy) ? rozmiar_startowy : rozmiar_inny;
        bool znaleziono = false;
        for (int i = 0; i < rozmiar; i++) {
            if (aktualny->potomkowie[i] != nullptr) {
                *rodzic_ptr = aktualny;
                *indeks_ptr = i;
                aktualny = aktualny->potomkowie[i];
                znaleziono = true;
                break;
            }
        }
        if (!znaleziono) break;
    }

    return aktualny;
}

void usun(Wezel* korzen, int x, int n, int k) {
    Wezel* aktualny = korzen;
    long long div = x;
    bool pierwszy_poziom = true;
    Wezel* rodzic_do_usuniecia = nullptr;
    int indeks_do_usuniecia = -1;

    while (aktualny != nullptr) {
        if (aktualny->klucz == x) {
            break;
        }

        if (aktualny->potomkowie == nullptr) {
            printf("%d not exist\n", x);
            return;
        }

        int indeks;
        if (pierwszy_poziom) {
            indeks = div % n;
            div = div / n;
        }
        else {
            indeks = div % k;
            div = div / k;
        }

        rodzic_do_usuniecia = aktualny;
        indeks_do_usuniecia = indeks;
        aktualny = aktualny->potomkowie[indeks];
        pierwszy_poziom = false;
    }

    if (aktualny == nullptr || aktualny->klucz != x) {
        printf("%d not exist\n", x);
        return;
    }

    Wezel* rodzic_liscia = nullptr;
    int indeks_liscia = -1;
    int rozmiar_startowy, rozmiar_inny;
    if (aktualny == korzen) {
        rozmiar_startowy = n;
        rozmiar_inny = k;
    }
    else {
        rozmiar_startowy = k;
        rozmiar_inny = k;
    }
    Wezel* lisc = znajdz_lisc(aktualny, rozmiar_startowy, rozmiar_inny, &rodzic_liscia, &indeks_liscia);

    if (lisc != nullptr && lisc != aktualny) {
        aktualny->klucz = lisc->klucz;

        if (rodzic_liscia != nullptr) {
            if (lisc->potomkowie != nullptr) {
                delete[] lisc->potomkowie;
            }
            delete rodzic_liscia->potomkowie[indeks_liscia];
            rodzic_liscia->potomkowie[indeks_liscia] = nullptr;
        }
    }
    else {
        if (rodzic_do_usuniecia != nullptr) {
            if (aktualny->potomkowie != nullptr) {
                delete[] aktualny->potomkowie;
            }
            delete rodzic_do_usuniecia->potomkowie[indeks_do_usuniecia];
            rodzic_do_usuniecia->potomkowie[indeks_do_usuniecia] = nullptr;
        }
        else {
            aktualny->klucz = PUSTY_KLUCZ;
        }
    }
}

void przegladaj_preorder(Wezel* wezel, int n, int k, bool czy_korzen) {
    if (wezel == nullptr) return;

    if (wezel->klucz != PUSTY_KLUCZ) {
        printf("%d ", wezel->klucz);
    }

    int rozmiar = czy_korzen ? n : k;

    if (wezel->potomkowie != nullptr) {
        for (int i = 0; i < rozmiar; i++) {
            if (wezel->potomkowie[i] != nullptr) {
                przegladaj_preorder(wezel->potomkowie[i], n, k, false);
            }
        }
    }
}

void usun_drzewo(Wezel* wezel, int n, int k, bool czy_korzen) {
    if (wezel == nullptr) return;

    if (wezel->potomkowie != nullptr) {
        int rozmiar = czy_korzen ? n : k;
        for (int i = 0; i < rozmiar; i++) {
            if (wezel->potomkowie[i] != nullptr) {
                usun_drzewo(wezel->potomkowie[i], n, k, false);
            }
        }
        delete[] wezel->potomkowie;
    }

    delete wezel;
}

int parsuj_liczbe(const char* bufor) {
    long long liczba = 0;
    int i = 0;

    while (bufor[i] != '\0' && (bufor[i] < '0' || bufor[i] > '9')) {
        i++;
    }

    while (bufor[i] >= '0' && bufor[i] <= '9') {
        liczba = liczba * 10 + (bufor[i] - '0');
        i++;
    }

    return static_cast<int>(liczba);
}

int main() {
    int przypadki, min_wartosc, max_wartosc, n, k;
    scanf("%d %d %d %d %d", &przypadki, &min_wartosc, &max_wartosc, &n, &k);
    getchar();

    Wezel* korzen = utworz_wezel();
    char linia[MAX_LINIA];

    for (int i = 0; i <= przypadki; i++) {
        fgets(linia, sizeof(linia), stdin);

        if (linia[0] == 'I') {
            int x = parsuj_liczbe(linia);
            if (x < min_wartosc || x > max_wartosc) continue;
            wstaw(korzen, x, n, k);
        }
        else if (linia[0] == 'L') {
            int x = parsuj_liczbe(linia);
            if (x < min_wartosc || x > max_wartosc) continue;
            if (szukaj(korzen, x, n, k)) {
                printf("%d exist\n", x);
            }
            else {
                printf("%d not exist\n", x);
            }
        }
        else if (linia[0] == 'D') {
            int x = parsuj_liczbe(linia);
            if (x < min_wartosc || x > max_wartosc) continue;
            usun(korzen, x, n, k);
        }
        else if (linia[0] == 'P') {
            przegladaj_preorder(korzen, n, k, true);
            printf("\n");
        }
    }

    usun_drzewo(korzen, n, k, true);
    return 0;
}