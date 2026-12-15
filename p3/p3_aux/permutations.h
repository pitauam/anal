#ifndef PERMUTATIONS_H_
#define PERMUTATIONS_H_

#ifndef ERR
  #define ERR -1
  #define OK (!(ERR))
#endif

/* Puntero a funcion generadora de vectores de entrada de tamano N */
typedef void (*pfunc_generator)(int *, int);

/* Funciones base de P1/P3 (conservadas para compatibilidad con search.c y times.c) */
void swap(int *a, int *b);
int *generate_permutation(int size);
int **generate_permutations(int n_perms, int size);

/* Generadores de numeros y vectores para el examen (P2 + P3) */
int random_num(int inf, int sup);
void generate_perm(int *keys, int N);
void generate_uniform(int *keys, int N);
void generate_potential(int *keys, int N);

#endif