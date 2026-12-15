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
#include <limits.h> /* Necesario para comprobaciones seguras frente a overflow */
#include <stdint.h> /* Necesario para SIZE_MAX antes de reservar memoria */
#include "permutations.h"

/***************************************************/
/* Function: random_num Date:                      */
/* Authors:     Santiago Pita                      */
/*                                                 */
/* Rutine that generates a random number           */
/* between two given numbers                       */
/*                                                 */
/* Input:                                          */
/* int inf: lower limit                            */
/* int sup: upper limit                            */
/* Output:                                         */
/* int: random number                              */
/***************************************************/
int random_num(int inf, int sup)
{
  /* Comprobamos que el intervalo [inf, sup] sea valido y no supere RAND_MAX.
   * Usamos casting a long en (long)sup - (long)inf para evitar
   * desbordamiento de entero con signo (UB) si inf es negativo y sup muy grande. */
  if (sup < inf || (long)sup - (long)inf > RAND_MAX) {
    return ERR;
  }

  /* Generamos un entero pseudoaleatorio uniforme dentro del rango cerrado [inf, sup] */
  return inf + rand() % (sup - inf + 1);
}

/***************************************************/
/* Function: generate_perm Date:                   */
/* Authors:      Santiago Pita                     */
/*                                                 */
/* Rutine that generates a random permutation      */
/*                                                 */
/* Input:                                          */
/* int n: number of elements in the permutation    */
/* Output:                                         */
/* int *: pointer to integer array                 */
/* that contains the permitation                   */
/* or NULL in case of error                        */
/***************************************************/
int* generate_perm(int N)
{
  int *array = NULL;
  int i = 0;
  int temp = 0;
  int random = 0;

  /* Validacion de parametros: una permutacion debe tener al menos 1 elemento
   * y no desbordar el tamano maximo representable en size_t al multiplicar por sizeof(int) */
  if (N <= 0 || (size_t)N > SIZE_MAX / sizeof(int)) { 
    return NULL;
  }
  
  /* Reservamos memoria dinamica inicializada a cero para los N enteros */
  array = (int*)calloc((size_t)N, sizeof(int));
  if (!array){
    /*error*/
    return NULL;
  }
  
  /* Inicializamos la permutacion identidad con los valores consecutivos 1, 2, ..., N */
  for (i = 0; i < N; i++)
  {
    array[i] = i + 1;
  }

  /* Mezcla aleatoria de Fisher-Yates (variante hacia adelante):
   * En cada paso i, elegimos un indice aleatorio en [i + 1, N] (base 1)
   * e intercambiamos array[i] con array[random - 1] */
  for (i = 0; i < N; i++)
  {
    random = random_num(i + 1, N);
    if (random == ERR){
      /* Si falla la generacion aleatoria, liberamos el bloque antes de salir para evitar fugas */
      free(array);
      return NULL;
    }
    /*intercambiar perm[i] con perm[random_num(i, N)*/
    temp = array[i];
    array[i] = array[random - 1];
    array[random - 1] = temp;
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
/* NULL en case of error                           */
/***************************************************/


int** generate_permutations(int n_perms, int N)
{
  int i = 0;
  int j = 0;
  int **matrix;
  matrix = NULL;

  /* Validamos tanto el numero de elementos N como la cantidad de permutaciones n_perms,
   * protegiendo tambien la multiplicacion de punteros frente a desbordamiento de size_t */
  if (N <= 0 || n_perms <= 0 || (size_t)n_perms > SIZE_MAX / sizeof(int*)) {  
    return NULL;
  }

  /* Reservamos el vector principal de punteros a cada permutacion */
  matrix = (int**)calloc((size_t)n_perms, sizeof(int*));
  if (!matrix){
    return NULL;
  }

  /* Generamos una a una las n_perms permutaciones de tamano N */
  for (i = 0; i < n_perms; i++)
  {
    /*
    matrix[i] = (int*)calloc(1, sizeof(int));
    if (!matrix[i]){
      for (j = i; j >= 0; j--)
      {
        free(matrix[j]);
      }
      free(matrix);
      return NULL;
    }*/

    matrix[i] = generate_perm(N);
    if (!matrix[i]){
      /* Rollback limpio: si falla la permutacion i-esima, liberamos todas las
       * permutaciones ya creadas (indices 0 .. i-1) y finalmente la matriz */
      for (j = 0; j < i; j++)
      {
        free(matrix[j]);
      }
      free(matrix);
      return NULL;
    }
  }
  return matrix; 
}