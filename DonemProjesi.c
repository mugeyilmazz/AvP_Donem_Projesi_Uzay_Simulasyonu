
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define GEZEGEN 8

/* -------- STRUCT -------- */
typedef struct {
    char ad[20];
    double yercekimi;
} Gezegen;

/* -------- TERNARY ILE MUTLAK DEGER -------- */
double mutlak(double x) {
    return (x < 0) ? -x : x;
}

/* -------- RECURSIVE (US ALMA) -------- */
double usAl(double taban, int us) {
    if (us == 0)
        return 1;
    return taban * usAl(taban, us - 1);
}

/* -------- MENU -------- */
void menuYazdir() {
    printf("\n===== DENEY MENUSU =====\n");
    printf("1) Serbest Dusme\n");
    printf("2) Yukari Atis\n");
    printf("3) Agirlik\n");
    printf("4) Potansiyel Enerji\n");
    printf("5) Hidrostatik Basinc\n");
    printf("6) Arsimet Kuvveti\n");
    printf("7) Basit Sarkac\n");
    printf("8) Ip Gerilmesi\n");
    printf("9) Asansor\n");
    printf("-1) Programdan Cikis\n");
}

/* -------- DENEYLER -------- */

void SerbestDusme(Gezegen *g) {
    double t;
    printf("Sure (s): ");
    scanf("%lf", &t);
    t = mutlak(t);

    for (int i = 0; i < GEZEGEN; i++) {
        double h = 0.5 * g[i].yercekimi * usAl(t, 2);
        printf("%s gezegeninde alinan yol: %.2lf m\n", g[i].ad, h);
    }
}

void YukariAtis(Gezegen *g) {
    double v;
    printf("Ilk hiz (m/s): ");
    scanf("%lf", &v);
    v = mutlak(v);

    for (int i = 0; i < GEZEGEN; i++) {
        double h = usAl(v, 2) / (2 * g[i].yercekimi);
        printf("%s -> Maks. yukseklik: %.2lf m\n", g[i].ad, h);
    }
}

void Agirlik(Gezegen *g) {
    double m;
    printf("Kutle (kg): ");
    scanf("%lf", &m);
    m = mutlak(m);

    for (int i = 0; i < GEZEGEN; i++) {
        printf("%s -> Agirlik: %.2lf N\n", g[i].ad, m * g[i].yercekimi);
    }
}

void Potansiyel(Gezegen *g) {
    double m, h;
    printf("Kutle (kg): ");
    scanf("%lf", &m);
    printf("Yukseklik (m): ");
    scanf("%lf", &h);

    m = mutlak(m);
    h = mutlak(h);

    for (int i = 0; i < GEZEGEN; i++) {
        printf("%s -> Ep: %.2lf J\n", g[i].ad, m * g[i].yercekimi * h);
    }
}

void Hidrostatik(Gezegen *g) {
    double y, h;
    printf("Sivi yogunlugu (kg/m^3): ");
    scanf("%lf", &y);
    printf("Derinlik (m): ");
    scanf("%lf", &h);

    y = mutlak(y);
    h = mutlak(h);

    for (int i = 0; i < GEZEGEN; i++) {
        printf("%s -> Basinc: %.2lf Pa\n", g[i].ad, y * g[i].yercekimi * h);
    }
}

void Arsimet(Gezegen *g) {
    double y, V;
    printf("Sivi yogunlugu (kg/m^3): ");
    scanf("%lf", &y);
    printf("Batan hacim (m^3): ");
    scanf("%lf", &V);

    y = mutlak(y);
    V = mutlak(V);

    for (int i = 0; i < GEZEGEN; i++) {
        printf("%s -> Kaldirma Kuvveti: %.2lf N\n", g[i].ad, y * g[i].yercekimi * V);
    }
}

void Sarkac(Gezegen *g) {
    double L;
    printf("Ip uzunlugu (m): ");
    scanf("%lf", &L);
    L = mutlak(L);

    for (int i = 0; i < GEZEGEN; i++) {
        double T = 2 * M_PI * sqrt(L / g[i].yercekimi);
        printf("%s -> Periyot: %.2lf s\n", g[i].ad, T);
    }
}

void Ip(Gezegen *g) {
    double m;
    printf("Kutle (kg): ");
    scanf("%lf", &m);
    m = mutlak(m);

    for (int i = 0; i < GEZEGEN; i++) {
        printf("%s -> Ip gerilmesi: %.2lf N\n", g[i].ad, m * g[i].yercekimi);
    }
}

void Asansor(Gezegen *g) {
    double m, a;
    int yon;

    printf("Kutle (kg): ");
    scanf("%lf", &m);
    printf("Asansor ivmesi (m/s^2): ");
    scanf("%lf", &a);
    printf("1-Yukari  0-Asagi: ");
    scanf("%d", &yon);

    m = mutlak(m);
    a = mutlak(a);

    for (int i = 0; i < GEZEGEN; i++) {
        double N = yon ? m * (g[i].yercekimi + a) : m * (g[i].yercekimi - a);

        printf("%s -> Hissedilen agirlik: %.2lf N\n", g[i].ad, N);
    }
}

/* -------- MAIN -------- */
int main() {
    Gezegen gezegenler[GEZEGEN] = {
        {"Merkur", 3.7}, {"Venus", 8.87}, {"Dunya", 9.81}, {"Mars", 3.71},
        {"Jupiter", 24.79}, {"Saturn", 10.44}, {"Uranus", 8.69}, {"Neptun", 11.15}
    };

    char isim[20];
    int secim;

    printf("Bilim insaninin adini giriniz: ");
    scanf("%s", isim);

    do {
        menuYazdir();
        printf("Seciminiz: ");
        scanf("%d", &secim);

        switch (secim) {
            case 1: SerbestDusme(gezegenler);
                break;
            case 2: YukariAtis(gezegenler);
                break;
            case 3: Agirlik(gezegenler);
                break;
            case 4: Potansiyel(gezegenler);
                break;
            case 5: Hidrostatik(gezegenler);
                break;
            case 6: Arsimet(gezegenler);
                break;
            case 7: Sarkac(gezegenler);
                break;
            case 8: Ip(gezegenler);
                break;
            case 9: Asansor(gezegenler);
                break;
            case -1: printf("\nProgram Durduruldu.\n");
                break;

            default: printf("Gecersiz secim! Tekrar deneyiniz.\n");

        }
    } while (secim != -1);

    return 0;
}
