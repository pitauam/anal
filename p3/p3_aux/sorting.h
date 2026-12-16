#ifndef SORTING_H
#define SORTING_H

/* constants */

#ifndef ERR
  #define ERR -1
  #define OK (!(ERR))
#endif

/* Punteros a funcion de ordenacion y de seleccion de pivote */
typedef int (* pfunc_sort)(int*, int, int);
typedef int (* pfunc_pivot)(int*, int, int, int*);

/* Algoritmos iterativos (P1) */
int BubbleSort(int* array, int ip, int iu);
int InsertSort(int* array, int ip, int iu);

/* MergeSort (P2) */
int MergeSort(int* array, int ip, int iu);
int merge(int* array, int ip, int iu, int im);

/* QuickSort y funciones auxiliares (P2) */
int QuickSort_min(int* array, int ip, int iu);
int QuickSort_mean(int* array, int ip, int iu);
int QuickSort_median(int* array, int ip, int iu);

int partition(int* array, int ip, int iu, int* pos, pfunc_pivot pivot);
int pivot_min(int* array, int ip, int iu, int* pos);
int pivot_mean(int* array, int ip, int iu, int* pos);
int pivot_median(int* array, int ip, int iu, int* pos);

int quicksort(int* array, int ip, int iu);

/*
int introsort1(int* tabla,int ip,int iu);
int introsort(int* tabla,int ip,int iu,pfunc_pivot pivote,int prof);

int QuickSearch(int *table, int ip, int iu, int key, int *ppos)

*/

#endif