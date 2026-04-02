#ifndef SORTS_H
#define SORTS_H

// ============================================================
// sorts.h - Declaratiile tuturor metodelor de sortare
// ============================================================
// Fiecare functie primeste:
//   arr[] = sirul de sortat
//   n     = cate elemente are sirul
// ============================================================

void bubble_sort(int arr[], int n);
void selection_sort(int arr[], int n);
void insertion_sort(int arr[], int n);
void shell_sort(int arr[], int n);
void merge_sort(int arr[], int left, int right);
void quick_sort(int arr[], int left, int right);
void heap_sort(int arr[], int n);
void counting_sort(int arr[], int n, int max_val);

#endif