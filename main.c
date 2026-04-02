#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "sorts.h"

// ============================================================
// CONSTANTE - modifica aici daca vrei sa schimbi experimentul
// ============================================================

// Dimensiunile sirurilor testate
#define NR_DIMENSIUNI 13
static const int DIMENSIUNI[NR_DIMENSIUNI] = {
    10, 20, 50, 100,                        // mici
    500, 1000, 5000, 10000,                 // medii
    50000, 100000, 500000, 1000000, 5000000 // mari
};

// Cate repetari pentru liste mici (media e mai precisa)
// Pentru liste mari automat facem mai putine repetari
#define REPETARI_MICI 10000 // pentru n <= 100
#define REPETARI_MEDII 100  // pentru n <= 10000
#define REPETARI_MARI 5     // pentru n > 10000

// Valoarea maxima pentru counting sort si pentru liste "plate"
#define MAX_VAL_FLAT 10       // liste plate: valori intre 0 si 10
#define MAX_VAL_NORMAL 100000 // liste normale

// ============================================================
// TIPURILE DE DATE
// ============================================================
#define NR_TIPURI 5
static const char *TIPURI[NR_TIPURI] = {
    "random",
    "sortat",
    "invers_sortat",
    "aproape_sortat",
    "flat"};

// ============================================================
// GENERATOARE DE DATE
// ============================================================

// Genereaza sir cu elemente aleatoare intre 0 si max_val
void gen_random(int arr[], int n, int max_val)
{
    for (int i = 0; i < n; i++)
    {
        arr[i] = rand() % (max_val + 1);
    }
}

// Genereaza sir sortat crescator
void gen_sortat(int arr[], int n)
{
    for (int i = 0; i < n; i++)
    {
        arr[i] = i;
    }
}

// Genereaza sir sortat descrescator
void gen_invers(int arr[], int n)
{
    for (int i = 0; i < n; i++)
    {
        arr[i] = n - i;
    }
}

// Genereaza sir aproape sortat (5% din elemente sunt la locul gresit)
void gen_aproape_sortat(int arr[], int n)
{
    gen_sortat(arr, n);
    int nr_swap = n / 20; // 5% din elemente
    if (nr_swap < 1)
        nr_swap = 1;
    for (int i = 0; i < nr_swap; i++)
    {
        int a = rand() % n;
        int b = rand() % n;
        int temp = arr[a];
        arr[a] = arr[b];
        arr[b] = temp;
    }
}

// Genereaza sir "plat" - valori intre 0 si MAX_VAL_FLAT
void gen_flat(int arr[], int n)
{
    for (int i = 0; i < n; i++)
    {
        arr[i] = rand() % (MAX_VAL_FLAT + 1);
    }
}

// Copiaza sirul src in dst
void copiaza(int dst[], int src[], int n)
{
    memcpy(dst, src, n * sizeof(int));
}

// ============================================================
// MASURAREA TIMPULUI
// Returneaza timpul in microsecunde (1 secunda = 1.000.000 us)
// ============================================================
double timp_us(clock_t start, clock_t end)
{
    return ((double)(end - start) / CLOCKS_PER_SEC) * 1e6;
}

// ============================================================
// NAMES pentru sortari - la fel de multe ca mai jos
// ============================================================
#define NR_SORTARI 8
static const char *SORTARI[NR_SORTARI] = {
    "bubble_sort",
    "selection_sort",
    "insertion_sort",
    "shell_sort",
    "merge_sort",
    "quick_sort",
    "heap_sort",
    "counting_sort"};

// ============================================================
// RULEAZA O SORTARE si returneaza timpul mediu in microsecunde
// ============================================================
double ruleaza_sortare(int sort_idx, int original[], int n, int repetari)
{
    int *arr = (int *)malloc(n * sizeof(int));
    if (!arr)
        return -1.0;

    double total_timp = 0.0;
    clock_t start, end;

    for (int rep = 0; rep < repetari; rep++)
    {
        copiaza(arr, original, n);

        start = clock();
        switch (sort_idx)
        {
        case 0:
            bubble_sort(arr, n);
            break;
        case 1:
            selection_sort(arr, n);
            break;
        case 2:
            insertion_sort(arr, n);
            break;
        case 3:
            shell_sort(arr, n);
            break;
        case 4:
            merge_sort(arr, 0, n - 1);
            break;
        case 5:
            quick_sort(arr, 0, n - 1);
            break;
        case 6:
            heap_sort(arr, n);
            break;
        case 7:
            counting_sort(arr, n, MAX_VAL_FLAT);
            break; // flat only
        }
        end = clock();

        total_timp += timp_us(start, end);
    }

    free(arr);
    return total_timp / repetari; // media
}

// ============================================================
// LIMITA: sortarile O(n^2) sunt prea lente pe liste mari
// Returneaza 1 daca sortarea e prea lenta pentru dimensiunea n
// ============================================================
int prea_lent(int sort_idx, int n)
{
    // bubble, selection, insertion sunt O(n^2)
    if (sort_idx <= 2 && n > 100000)
        return 1;
    return 0;
}

// counting sort are sens doar pe date "flat" sau valori mici
int compatibil_tip(int sort_idx, int tip_idx)
{
    if (sort_idx == 7)
    {                          // counting sort
        return (tip_idx == 4); // doar pe "flat"
    }
    return (tip_idx != 4); // restul pe orice altceva (flat e luat de counting)
}

// ============================================================
// MAIN - EXPERIMENTUL COMPLET
// ============================================================
int main(void)
{
    srand((unsigned int)time(NULL));

    FILE *csv = fopen("rezultate.csv", "w");
    if (!csv)
    {
        printf("Eroare: nu pot crea fisierul rezultate.csv\n");
        return 1;
    }

    // Header CSV (se deschide in Excel)
    fprintf(csv, "dimensiune,tip_date,metoda_sortare,timp_mediu_microsecunde\n");

    printf("=== Experiment comparatie metode de sortare ===\n\n");

    int *original = NULL;
    int max_n = DIMENSIUNI[NR_DIMENSIUNI - 1];
    original = (int *)malloc(max_n * sizeof(int));
    if (!original)
    {
        printf("Eroare: memorie insuficienta!\n");
        fclose(csv);
        return 1;
    }

    // Iterez prin toate combinatiile: dimensiune x tip x sortare
    for (int di = 0; di < NR_DIMENSIUNI; di++)
    {
        int n = DIMENSIUNI[di];

        // Determina numarul de repetari in functie de dimensiune
        int repetari;
        if (n <= 100)
            repetari = REPETARI_MICI;
        else if (n <= 10000)
            repetari = REPETARI_MEDII;
        else
            repetari = REPETARI_MARI;

        printf("Dimensiune n = %d (x%d repetari)\n", n, repetari);

        for (int ti = 0; ti < NR_TIPURI; ti++)
        {
            printf("  Tip: %-16s", TIPURI[ti]);
            fflush(stdout);

            // Genereaza datele originale o singura data pentru acest tip
            switch (ti)
            {
            case 0:
                gen_random(original, n, MAX_VAL_NORMAL);
                break;
            case 1:
                gen_sortat(original, n);
                break;
            case 2:
                gen_invers(original, n);
                break;
            case 3:
                gen_aproape_sortat(original, n);
                break;
            case 4:
                gen_flat(original, n);
                break;
            }

            for (int si = 0; si < NR_SORTARI; si++)
            {
                // Sari peste combinatii incompatibile
                if (prea_lent(si, n))
                {
                    fprintf(csv, "%d,%s,%s,N/A\n", n, TIPURI[ti], SORTARI[si]);
                    continue;
                }
                if (!compatibil_tip(si, ti))
                {
                    continue; // nu salvam, nu are sens sa comparam
                }

                double t = ruleaza_sortare(si, original, n, repetari);

                fprintf(csv, "%d,%s,%s,%.2f\n", n, TIPURI[ti], SORTARI[si], t);
                printf(".");
                fflush(stdout);
            }
            printf("\n");
        }
        printf("\n");
    }

    free(original);
    fclose(csv);

    printf("=== GATA! Rezultatele sunt in fisierul: rezultate.csv ===\n");
    printf("Deschide-l in Excel si fa grafice!\n");
    return 0;
}