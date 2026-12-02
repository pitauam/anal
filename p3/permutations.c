#include <limits.h>
#include <stdint.h>
#include <stdlib.h>

#include "permutations.h"

void swap(int *a, int *b)
{
    int temp;

    if (a == NULL || b == NULL)
        return;

    temp = *a;
    *a = *b;
    *b = temp;
}

int *generate_permutation(int size)
{
    int *permutation;
    int i;

    if (size <= 0)
        return NULL;

    permutation = malloc((size_t)size * sizeof(*permutation));
    if (permutation == NULL)
        return NULL;

    for (i = 0; i < size; i++)
        permutation[i] = i + 1;

    for (i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        swap(&permutation[i], &permutation[j]);
    }

    return permutation;
}

int **generate_permutations(int n_perms, int size)
{
    int **permutations;
    int i;

    if (n_perms <= 0 || size <= 0)
        return NULL;

    if ((size_t)n_perms > SIZE_MAX / sizeof(*permutations))
        return NULL;

    permutations = calloc((size_t)n_perms, sizeof(*permutations));
    if (permutations == NULL)
        return NULL;

    for (i = 0; i < n_perms; i++) {
        permutations[i] = generate_permutation(size);
        if (permutations[i] == NULL) {
            int j;
            for (j = 0; j < i; j++)
                free(permutations[j]);
            free(permutations);
            return NULL;
        }
    }

    return permutations;
}
