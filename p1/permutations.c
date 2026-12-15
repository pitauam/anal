/**
 *
 * Descripcion: Implementation of function that generate permutations
 *
 * File: permutations.c
 * Autor: Carlos Aguirre
 * Version: 1.1
 * Fecha: 21-09-2019
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include "permutations.h"

/***************************************************/
/* Function: random_num Date:                      */
/* Authors:     Santiago Pita                      */
/*                                                 */
/* Rutine that generates a random number           */
/* between two given numbers [inf, sup]            */
/*                                                 */
/* Input:                                          */
/* int inf: lower limit                            */
/* int sup: upper limit                            */
/* Output:                                         */
/* int: random number or ERR if invalid range      */
/***************************************************/
int random_num(int inf, int sup)
{
  /* Comprobamos limites validos y que el rango no supere RAND_MAX */
  /* Casting a (long) para evitar overflow entero si sup - inf > INT_MAX */
  if (sup < inf || (long)RAND_MAX < ((long)sup - (long)inf)) {
    return ERR;
  }

  /* (sup - inf + 1) es la cantidad de numeros enteros en el intervalo cerrado */
  return inf + rand() % (sup - inf + 1);
}

/***************************************************/
/* Function: generate_perm Date:                   */
/* Authors:      Santiago Pita                     */
/*                                                 */
/* Rutine that generates a random permutation      */
/*                                                 */
/* Input:                                          */
/* int N: number of elements in the permutation    */
/* Output:                                         */
/* int *: pointer to integer array                 */
/* that contains the permutation                   */
/* or NULL in case of error                        */
/***************************************************/
int* generate_perm(int N)
{
  int *array = NULL;
  int i = 0;
  int temp = 0;
  int random = 0;

  if (N <= 0) { 
    return NULL;
  }
  
  array = (int*)calloc(N, sizeof(int));
  if (!array) {
    /* error de memoria */
    return NULL;
  }
  
  /* Inicializamos el array ordenado con valores del 1 al N */
  for (i = 0; i < N; i++) {
    array[i] = i + 1;
  }

  /* Algoritmo de mezcla de Fisher-Yates:
   * En cada paso i elegimos una posicion aleatoria entre i y N-1 e intercambiamos */
  /* Iteramos hasta N - 1 (el ultimo elemento ya queda fijado) y llamamos
   * directamente a random_num(i, N - 1) para trabajar en indices 0..N-1 sin restar 1 */
  for (i = 0; i < N - 1; i++) {
    random = random_num(i, N - 1);
    if (random == ERR) {
      free(array);
      return NULL;
    }

    /* intercambiar array[i] con array[random] */
    temp = array[i];
    array[i] = array[random];
    array[random] = temp;
  }

  return array;
}

/***************************************************/
/* Function: generate_permutations Date:           */
/* Authors:   Santiago Pita                        */
/*                                                 */
/* Function that generates n_perms random          */
/* permutations with N elements                    */
/*                                                 */
/* Input:                                          */
/* int n_perms: Number of permutations             */
/* int N: Number of elements in each permutation   */
/* Output:                                         */
/* int**: Array of pointers to integer that point  */
/* to each of the permutations                     */
/* NULL in case of error                           */
/***************************************************/
int** generate_permutations(int n_perms, int N)
{
  int i = 0;
  int j = 0;
  int **matrix = NULL;

  if (N <= 0 || n_perms <= 0) {  
    return NULL;
  }

  /* Reservamos el array de punteros a cada permutacion */
  matrix = (int**)calloc(n_perms, sizeof(int*));
  if (!matrix) {
    return NULL;
  }

  /* Generamos cada permutacion; si falla una, liberamos las anteriores (rollback) */
  for (i = 0; i < n_perms; i++) {
    /* Eliminado bloque antiguo comentado que ensuciaba el bucle */
    matrix[i] = generate_perm(N);
    if (!matrix[i]) {
      for (j = 0; j < i; j++) {
        free(matrix[j]);
      }
      free(matrix);
      return NULL;
    }
  }

  return matrix; 
}