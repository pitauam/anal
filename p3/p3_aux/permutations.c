/**
 * Descripcion: Implementacion de funciones generadoras de permutaciones
 *              y distribuciones de entrada (uniforme y potencial).
 *
 * Fichero: permutations.c
 * Autores: Santiago Pita y Matias Cantalejo
 * Grupo: 12
 */

#include <limits.h>
#include <stdint.h>
#include <stdlib.h>

#include "permutations.h"

/**
 * Intercambia el contenido de dos enteros apuntados por a y b.
 * No realiza ninguna accion si alguno de los punteros es NULL.
 */
void swap(int *a, int *b)
{
    int temp;

    if (a == NULL || b == NULL)
        return;

    temp = *a;
    *a = *b;
    *b = temp;
}

/**
 * Genera un numero entero pseudoaleatorio uniforme en el intervalo cerrado [inf, sup].
 * Devuelve ERR si el intervalo es invalido o excede el rango representable.
 */
int random_num(int inf, int sup)
{
    long rango;

    /* Validamos limites no negativos, inf <= sup y ausencia de overflow */
    if (inf < 0 || sup < 0 || inf > sup)
        return ERR;

    rango = (long)sup - (long)inf + 1L;
    if (rango <= 0)
        return ERR;

    /* Mapeo uniforme sin sesgo de modulo en [inf, sup] */
    return inf + (int)(((double)rand() / ((double)RAND_MAX + 1.0)) * (double)rango);
}

/**
 * Rellena el array keys (ya reservado con capacidad N) con una permutacion
 * aleatoria uniforme de los enteros {1, 2, ..., N} sin elementos repetidos.
 */
void generate_perm(int *keys, int N)
{
    int i, num;

    /* Validacion defensiva de puntero y tamano positivo */
    if (keys == NULL || N <= 0)
        return;

    /* Inicializamos el vector identidad ordenado de 1 a N */
    for (i = 0; i < N; i++)
        keys[i] = i + 1;

    /* Barajado uniforme de Fisher-Yates de izquierda a derecha */
    for (i = 0; i < N; i++) {
        num = random_num(i, N - 1);
        if (num == ERR)
            return;
        swap(&keys[i], &keys[num]);
    }
}

/**
 * Rellena el array keys (ya reservado con capacidad N) con enteros
 * distribuidos uniformemente en [0, N] (puede contener claves repetidas).
 */
void generate_uniform(int *keys, int N)
{
    int i, val;

    if (keys == NULL || N <= 0)
        return;

    for (i = 0; i < N; i++) {
        val = random_num(0, N);
        if (val == ERR)
            return;
        keys[i] = val;
    }
}

/**
 * Rellena el array keys (ya reservado con capacidad N) siguiendo una
 * distribucion potencial: 0.5 + N / (1 + N * random_num(0, N)).
 * Concentra una gran proporcion de valores pequenos repetidos.
 */
void generate_potential(int *keys, int N)
{
    int i, r;

    if (keys == NULL || N <= 0)
        return;

    for (i = 0; i < N; i++) {
        r = random_num(0, N);
        if (r == ERR)
            return;
        keys[i] = (int)(0.5 + N / (1 + N * r));
    }
}

/**
 * Genera una permutacion aleatoria uniforme de los enteros {1, 2, ..., size}.
 * Devuelve un puntero al vector reservado dinamicamente o NULL en caso de error.
 */
int *generate_permutation(int size)
{
    int *permutation;
    int i;

    /* Validacion de tamano positivo y proteccion frente a overflow en size_t */
    if (size <= 0 || (size_t)size > SIZE_MAX / sizeof(*permutation))
        return NULL;

    permutation = malloc((size_t)size * sizeof(*permutation));
    if (permutation == NULL)
        return NULL;

    /* Inicializamos el vector ordenado de 1 a size */
    for (i = 0; i < size; i++)
        permutation[i] = i + 1;

    /* Barajado uniforme de Fisher-Yates de derecha a izquierda */
    for (i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        swap(&permutation[i], &permutation[j]);
    }

    return permutation;
}

/**
 * Genera una matriz de n_perms permutaciones aleatorias de tamano size.
 * Si alguna reserva falla, libera toda la memoria previa antes de devolver NULL.
 */
int **generate_permutations(int n_perms, int size)
{
    int **permutations;
    int i;

    if (n_perms <= 0 || size <= 0)
        return NULL;

    /* Proteccion frente a desbordamiento en la multiplicacion de punteros */
    if ((size_t)n_perms > SIZE_MAX / sizeof(*permutations))
        return NULL;

    permutations = calloc((size_t)n_perms, sizeof(*permutations));
    if (permutations == NULL)
        return NULL;

    for (i = 0; i < n_perms; i++) {
        permutations[i] = generate_permutation(size);
        if (permutations[i] == NULL) {
            /* Limpieza completa de todas las permutaciones ya reservadas */
            int j;
            for (j = 0; j < i; j++)
                free(permutations[j]);
            free(permutations);
            return NULL;
        }
    }

    return permutations;
}