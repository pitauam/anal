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