/**
 * Declarations for search and sorting timing and result-file functions.
 */

#ifndef TIMES_H
#define TIMES_H

#ifndef ERR
#define ERR -1
#define OK (!(ERR))
#endif

#include "permutations.h"
#include "search.h"
#include "sorting.h"

typedef struct {
    int size;           /* Problem / array / dictionary size (N). */
    int n_elems;        /* Number of runs or searches performed. */
    double time;        /* Average CPU time in seconds. */
    double average_ob;  /* Average basic-operation count. */
    int min_ob;         /* Minimum basic-operation count. */
    int max_ob;         /* Maximum basic-operation count. */
} TIME_AA, *PTIME_AA;

/* Funciones de medicion de tiempos de busqueda (P3) */
short generate_search_times(pfunc_search method,
                            char order,
                            char *file,
                            int min_size,
                            int max_size,
                            int size_incr,
                            int n_perms,
                            pfunc_key_generator generator,
                            int n_keys);

short average_search_time(pfunc_search method,
                          char order,
                          int size,
                          int n_perms,
                          pfunc_key_generator generator,
                          int n_keys,
                          PTIME_AA ptime);

/* Funciones de medicion de tiempos de ordenacion con generador generico (P2 + P3) */
short average_sorting_time(pfunc_sort method,
                           pfunc_generator generator,
                           int n_perms,
                           int N,
                           PTIME_AA ptime);

short generate_sorting_times(pfunc_sort method,
                             pfunc_generator generator,
                             char *file,
                             int num_min,
                             int num_max,
                             int incr,
                             int n_perms);

/* Volcado de tabla de resultados a fichero */
short save_time_table(char *file,
                      PTIME_AA times,
                      int n_times);

#endif