/**
 *
 * Descripcion: Implementation of time measurement functions
 *
 * Fichero: times.c
 * Autor: Santiago Pita y Matias Cantalejo
 * Version: 1.0
 * Fecha: 16-09-2019
 *
 */

#include "times.h"
#include "search.h"
#include "permutations.h"
#include <time.h>
#include <stdlib.h>
#include <stdio.h> /*para fopen*/

/***************************************************/
/* Function: average_search_time Date:  30/11/26   */
/*                                                 */
/* Measures average search time and OB statistics  */
/***************************************************/
short average_search_time(pfunc_search method,
                          char order,
                          int size,
                          int n_perms,
                          pfunc_key_generator generator,
                          int n_keys,
                          PTIME_AA ptime)
{
  if (!method || (order != SORTED && order != NOT_SORTED) ||
      size <= 0 || n_perms <= 0 || !generator || n_keys <= 0 || !ptime) {
    return ERR;
  }

  int i = 0;
  int j = 0;
  int k = 0;
  int pos = 0;
  clock_t inicio, fin;
  int **array = NULL;
  PDICT *dicts = NULL;
  int *keys = NULL;
  int obs = 0;
  int max_obs = 0;
  int min_obs = 0;
  long long total_obs = 0;
  long long total_searches = (long long)n_perms * n_keys;

  /* 1. Generar n_perms permutaciones de tamaño size */
  array = generate_permutations(n_perms, size);
  if (!array) {
    return ERR;
  }

  /* 2 y 3. Reservar diccionarios e insertar cada permutacion */
  dicts = (PDICT *)calloc(n_perms, sizeof(PDICT));
  if (!dicts) {
    for (i = 0; i < n_perms; i++) {
      free(array[i]);
    }
    free(array);
    return ERR;
  }

  for (i = 0; i < n_perms; i++) {
    dicts[i] = init_dictionary(size, order);
    if (!dicts[i] || massive_insertion_dictionary(dicts[i], array[i], size) == ERR) {
      for (k = 0; k < n_perms; k++) {
        free_dictionary(dicts[k]);
        free(array[k]);
      }
      free(dicts);
      free(array);
      return ERR;
    }
  }

  /* 4. Reservar y generar n_keys claves de busqueda */
  keys = (int *)calloc(n_keys, sizeof(int));
  if (!keys) {
    for (i = 0; i < n_perms; i++) {
      free_dictionary(dicts[i]);
      free(array[i]);
    }
    free(dicts);
    free(array);
    return ERR;
  }

  generator(keys, n_keys, size);

  /* 5 y 6. Cronometrar las busquedas y acumular OBs */
  inicio = clock();
  if (inicio == (clock_t)-1) {
    free(keys);
    for (i = 0; i < n_perms; i++) {
      free_dictionary(dicts[i]);
      free(array[i]);
    }
    free(dicts);
    free(array);
    return ERR;
  }

  for (i = 0; i < n_perms; i++) {
    for (j = 0; j < n_keys; j++) {
      obs = search_dictionary(dicts[i], keys[j], &pos, method);
      if (obs == ERR || pos == NOT_FOUND) {
        free(keys);
        for (k = 0; k < n_perms; k++) {
          free_dictionary(dicts[k]);
          free(array[k]);
        }
        free(dicts);
        free(array);
        return ERR;
      }

      if (i == 0 && j == 0) {
        min_obs = obs;
        max_obs = obs;
      } else {
        if (obs < min_obs) {
          min_obs = obs;
        }
        if (obs > max_obs) {
          max_obs = obs;
        }
      }

      total_obs += obs;
    }
  }

  fin = clock();
  if (fin == (clock_t)-1) {
    free(keys);
    for (i = 0; i < n_perms; i++) {
      free_dictionary(dicts[i]);
      free(array[i]);
    }
    free(dicts);
    free(array);
    return ERR;
  }

  /* 7. Rellenar ptime */
  ptime->size = size;
  ptime->n_elems = (int)total_searches;
  ptime->time = ((double)(fin - inicio) / CLOCKS_PER_SEC) / (double)total_searches;
  ptime->average_ob = (double)total_obs / (double)total_searches;
  ptime->min_ob = min_obs;
  ptime->max_ob = max_obs;

  /* 8. Liberar toda la memoria */
  free(keys);
  for (i = 0; i < n_perms; i++) {
    free_dictionary(dicts[i]);
    free(array[i]);
  }
  free(dicts);
  free(array);

  return OK;
}

/***************************************************/
/* Function: generate_search_times Date: 30/11/26  */
/*                                                 */
/* Automates search timing across dictionary sizes */
/***************************************************/
short generate_search_times(pfunc_search method,
                            char order,
                            char *file,
                            int min_size,
                            int max_size,
                            int size_incr,
                            int n_perms,
                            pfunc_key_generator generator,
                            int n_keys)
{
  if (!method || (order != SORTED && order != NOT_SORTED) || !file ||
      min_size <= 0 || max_size <= 0 || size_incr <= 0 ||
      n_perms <= 0 || !generator || n_keys <= 0 || min_size > max_size) {
    return ERR;
  }

  int n_times = 0;
  int current_size = 0;
  int i = 0;
  PTIME_AA table = NULL;
  short status = OK;

  n_times = ((max_size - min_size) / size_incr) + 1;

  table = (PTIME_AA)calloc(n_times, sizeof(TIME_AA));
  if (!table) {
    return ERR;
  }

  current_size = min_size;

  for (i = 0; current_size <= max_size; i++) {
    status = average_search_time(method, order, current_size, n_perms,
                                 generator, n_keys, &table[i]);
    if (status == ERR) {
      free(table);
      return ERR;
    }
    current_size += size_incr;
  }

  status = save_time_table(file, table, n_times);

  free(table);

  return status;
}

/***************************************************/
/* Function: save_time_table Date:  30/11/26       */
/*                                                 */
/* Writes 5 whitespace-separated columns to file   */
/***************************************************/
short save_time_table(char *file, PTIME_AA ptime, int n_times)
{
  if (!file || !ptime || n_times <= 0) {
    return ERR;
  }

  int i = 0;
  FILE *f = NULL;

  f = fopen(file, "w");
  if (!f) {
    return ERR;
  }

  for (i = 0; i < n_times; i++) {
    if (fprintf(f, "%d %.10e %.2f %d %d\n",
                ptime[i].size,
                ptime[i].time,
                ptime[i].average_ob,
                ptime[i].max_ob,
                ptime[i].min_ob) < 0) {
      fclose(f);
      return ERR;
    }
  }

  if (fclose(f) != 0) {
    return ERR;
  }

  return OK;
}