#include "gen.h"

#include <limits.h>
#include <stdint.h>
#include <stdlib.h>
#include <math.h>

#define ALPHA 1.5
#define PI 3.14159265358979323846

/**
 *  Key generation functions
 *
 *  Description: Receives the number of keys to generate in n_keys.
 *               Generated keys range from 1 to max and are returned
 *               in the externally allocated keys array.
 */
  
/**
 *  Function: uniform_key_generator
 */

/* Entero uniforme en [1, max] */

void uniform_key_generator(int *keys, int n_keys, int max)
{
    /* Validacion defensiva de puntero y parametros positivos */
    if (!keys || n_keys <= 0 || max <= 0) return;

    /* Cada clave tiene la misma probabilidad 1/max de aparecer en [1, max].
     * Dividimos por (RAND_MAX + 1.0) para mapear rand() a [0.0, 1.0) sin sesgo superior */
    for (int i = 0; i < n_keys; i++)
        keys[i] = 1 + (int)((double)rand() / ((double)RAND_MAX + 1.0) * max);
}

/**
 *  Function: potential_key_generator
 *               Generates keys following an approximate power-law distribution.
 */


/* Distribución potencial P(k) proporcional a k^(-ALPHA) */

void potential_key_generator(int *keys, int n_keys, int max)
{
    /* Validacion defensiva de puntero y parametros positivos */
    if (!keys || n_keys <= 0 || max <= 0) return;

    double total = 0.0;

    /* Calculamos la constante de normalizacion Z = sum_{k=1..max} k^(-ALPHA).
     * Claves pequenas (k = 1, 2, ...) concentran mucha mayor probabilidad (cola pesada) */
    for (int k = 1; k <= max; k++)
        total += pow(k, -ALPHA);

    /* [ANTI-FALLOS] Evita division o escalado invalido si total no fuese positivo */
    if (total <= 0.0) return;

    /* Muestreo por inversion de la funcion de distribucion acumulada (CDF) */
    for (int i = 0; i < n_keys; i++) {
        double r = ((double) rand() / ((double) RAND_MAX + 1.0)) * total;
        double acumulado = 0.0;
        int k;

        /* Recorremos hasta max - 1; si el redondeo supera el acumulado, k queda en max */
        for (k = 1; k < max; k++) {
            acumulado += pow(k, -ALPHA);
            if (r < acumulado)
                break;
        }

        keys[i] = k;
    }
}

/* Distribución gaussiana mediante Box-Muller */

void gaussian_key_generator(int *keys, int n_keys, int max)
{
    /* Validacion defensiva de puntero y parametros positivos */
    if (!keys || n_keys <= 0 || max <= 0) return;

    /* Media centrada en el punto medio de [1, max] y desviacion tipica max/12
     * (de modo que [1, max] cubre +-6 sigma alrededor de la media) */
    double mu = (max + 1.0) / 2.0;
    double sigma = max / 12.0;

    for (int i = 0; i < n_keys; i++) {
        double u1, u2, z, x;

        /* Transformacion de Box-Muller con rechazo fuera del soporte discreto [1, max] */
        do {
            /* u1 en (0, 1] estricto para garantizar que log(u1) sea siempre finito */
            u1 = ((double)rand() + 1.0) / ((double) RAND_MAX + 1.0);
            u2 = (double)rand() / ((double) RAND_MAX + 1.0);

            /* Variable normal estandar N(0, 1) escalada a N(mu, sigma^2) */
            z = sqrt(-2.0 * log(u1)) * cos(2.0 * PI * u2);
            x = mu + sigma * z;

        } while (x < 0.5 || x >= max + 0.5);

        /* Redondeo al entero mas cercano dentro de [1, max] */
        keys[i] = (int) floor(x + 0.5);
    }
}