#include "sorts.h"
#include <stdlib.h> // pentru malloc/free in merge sort

// ============================================================
// FUNCTIE AJUTATOARE: swap
// Interschimba doua valori din sir
// ============================================================
static void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

// ============================================================
// 1. BUBBLE SORT
// Idee: la fiecare pas, "bulele mari" urca la sfarsit.
// Complexitate: O(n^2) medie si worst, O(n) best (deja sortat)
// ============================================================
void bubble_sort(int arr[], int n)
{
    int i, j;
    int schimbat; // optimizare: daca nu s-a schimbat nimic, e gata

    for (i = 0; i < n - 1; i++)
    {
        schimbat = 0;
        for (j = 0; j < n - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                swap(&arr[j], &arr[j + 1]);
                schimbat = 1;
            }
        }
        if (!schimbat)
            break; // deja sortat
    }
}

// ============================================================
// 2. SELECTION SORT
// Idee: la fiecare pas, gaseste minimul si il pune la locul lui.
// Complexitate: O(n^2) intotdeauna (nu are optimizare pentru best case)
// ============================================================
void selection_sort(int arr[], int n)
{
    int i, j, idx_min;

    for (i = 0; i < n - 1; i++)
    {
        idx_min = i;
        for (j = i + 1; j < n; j++)
        {
            if (arr[j] < arr[idx_min])
            {
                idx_min = j;
            }
        }
        if (idx_min != i)
        {
            swap(&arr[i], &arr[idx_min]);
        }
    }
}

// ============================================================
// 3. INSERTION SORT
// Idee: ca la carti - iei un element si il "bagi" la locul lui
//       in partea deja sortata.
// Complexitate: O(n^2) medie/worst, O(n) best (deja sortat)
// ============================================================
void insertion_sort(int arr[], int n)
{
    int i, j, cheie;

    for (i = 1; i < n; i++)
    {
        cheie = arr[i];
        j = i - 1;
        // muta elementele mai mari decat 'cheie' cu o pozitie la dreapta
        while (j >= 0 && arr[j] > cheie)
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = cheie;
    }
}

// ============================================================
// 4. SHELL SORT
// Idee: insertion sort imbunatatit - sorteaza la distante mari,
//       apoi micsoreaza distanta treptat.
// Complexitate: O(n log n) pana la O(n^2) depinde de gap sequence
// ============================================================
void shell_sort(int arr[], int n)
{
    int gap, i, j, temp;

    // Incepe cu gap mare, jumatate la fiecare pas
    for (gap = n / 2; gap > 0; gap /= 2)
    {
        for (i = gap; i < n; i++)
        {
            temp = arr[i];
            j = i;
            while (j >= gap && arr[j - gap] > temp)
            {
                arr[j] = arr[j - gap];
                j -= gap;
            }
            arr[j] = temp;
        }
    }
}

// ============================================================
// 5. MERGE SORT
// Idee: imparte sirul in doua, sorteaza fiecare jumatate
//       recursiv, apoi le combina (merge).
// Complexitate: O(n log n) intotdeauna
// Dezavantaj: foloseste memorie extra O(n)
// ============================================================

// Combina doua jumatati sortate intr-un sir sortat
static void merge(int arr[], int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;
    int i, j, k;

    // Aloca temporar cele doua jumatati
    int *L = (int *)malloc(n1 * sizeof(int));
    int *R = (int *)malloc(n2 * sizeof(int));

    for (i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    // Combina L si R inapoi in arr[]
    i = 0;
    j = 0;
    k = left;
    while (i < n1 && j < n2)
    {
        if (L[i] <= R[j])
        {
            arr[k++] = L[i++];
        }
        else
        {
            arr[k++] = R[j++];
        }
    }
    while (i < n1)
        arr[k++] = L[i++];
    while (j < n2)
        arr[k++] = R[j++];

    free(L);
    free(R);
}

void merge_sort(int arr[], int left, int right)
{
    if (left < right)
    {
        int mid = left + (right - left) / 2;
        merge_sort(arr, left, mid);
        merge_sort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

// ============================================================
// 6. QUICK SORT
// Idee: alege un "pivot", pune elementele mai mici in stanga
//       si mai mari in dreapta, recursiv.
// Complexitate: O(n log n) medie, O(n^2) worst (lista sortata!)
// ============================================================

// Partitioneaza sirul in jurul pivotului
static int partition(int arr[], int left, int right)
{
    // Alegem pivotul ca mediana dintre primul, mijlocul si ultimul element
    // Asta evita worst-case pe liste deja sortate
    int mid = left + (right - left) / 2;
    if (arr[left] > arr[mid])
        swap(&arr[left], &arr[mid]);
    if (arr[left] > arr[right])
        swap(&arr[left], &arr[right]);
    if (arr[mid] > arr[right])
        swap(&arr[mid], &arr[right]);
    // Acum arr[mid] e mediana - o mutam ca pivot la right-1
    swap(&arr[mid], &arr[right]);
    int pivot = arr[right];

    int i = left - 1, j;
    for (j = left; j < right; j++)
    {
        if (arr[j] <= pivot)
        {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[right]);
    return i + 1;
}

void quick_sort(int arr[], int left, int right)
{
    if (left < right)
    {
        int pi = partition(arr, left, right);
        quick_sort(arr, left, pi - 1);
        quick_sort(arr, pi + 1, right);
    }
}

// ============================================================
// 7. HEAP SORT
// Idee: construieste un max-heap, apoi extrage maximul
//       repetat si pune la sfarsit.
// Complexitate: O(n log n) intotdeauna, O(1) memorie extra
// ============================================================

// "Repara" heap-ul de la pozitia i in jos
static void heapify(int arr[], int n, int i)
{
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest])
        largest = left;
    if (right < n && arr[right] > arr[largest])
        largest = right;

    if (largest != i)
    {
        swap(&arr[i], &arr[largest]);
        heapify(arr, n, largest);
    }
}

void heap_sort(int arr[], int n)
{
    int i;
    // Construieste max-heap
    for (i = n / 2 - 1; i >= 0; i--)
    {
        heapify(arr, n, i);
    }
    // Extrage elementul maxim repetat
    for (i = n - 1; i > 0; i--)
    {
        swap(&arr[0], &arr[i]);
        heapify(arr, i, 0);
    }
}

// ============================================================
// 8. COUNTING SORT
// Idee: nu compara elemente, numara aparitiile fiecarei valori.
// Complexitate: O(n + max_val) - super rapid pe liste "plate"!
// Limita: functioneaza doar pentru valori intregi pozitive
// ============================================================
void counting_sort(int arr[], int n, int max_val)
{
    int i, j, idx;

    int *count = (int *)calloc(max_val + 1, sizeof(int));
    if (!count)
        return; // protectie la malloc esuat

    // Numara aparitiile
    for (i = 0; i < n; i++)
    {
        count[arr[i]]++;
    }

    // Rescrie sirul in ordine
    idx = 0;
    for (i = 0; i <= max_val; i++)
    {
        for (j = 0; j < count[i]; j++)
        {
            arr[idx++] = i;
        }
    }

    free(count);
}