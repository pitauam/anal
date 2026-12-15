/**
 * Descripcion: Implementacion de funciones de medicion de tiempos de CPU
 *              y operaciones basicas para busqueda (P3) y ordenacion (P2 + P3).
 *
 * Fichero: times.c
 * Autores: Santiago Pita y Matias Cantalejo
 * Grupo: 12
 */

#include "times.h"
#include "search.h"
#include "sorting.h"
#include "permutations.h"
#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <stdint.h>

/***************************************************/
/* Function: average_sorting_time                  */
/*                                                 */
/* Mide tiempo medio de CPU y estadisticas de OB   */
/* (media, minimo y maximo) de un algoritmo de     */
/* ordenacion sobre n_perms arrays de tamano N     */
/* generados mediante el puntero generator.        */
/***************************************************/
short average_sorting_time(pfunc_sort method,
                           pfunc_generator generator,
                           int n_perms,
                           int N,
                           PTIME_AA ptime)
{
  int *keys = NULL;
  int obs = 0;
  int min_obs = 0;
  int max_obs = 0;
  long long total_obs = 0;
  double total_time = 0.0;
  clock_t inicio, fin;
  int i;

  /* Validacion estricta de punteros y parametros positivos */
  if (!method || !generator || n_perms <= 0 || N <= 0 || !ptime) {
    return ERR;
  }

  /* Proteccion frente a desbordamiento de size_t en malloc */
  if ((size_t)N > SIZE_MAX / sizeof(int)) {
    return ERR;
  }

  /* Reservamos un unico buffer de trabajo de tamano N para las n_perms pruebas */
  keys = (int *)malloc((size_t)N * sizeof(int));
  if (!keys) {
    return ERR;
  }

  for (i = 0; i < n_perms; i++) {
    /* Generamos el vector de entrada fuera del intervalo cronometrado */
    generator(keys, N);

    /* Medimos estrictamente el tiempo de CPU consumido por el algoritmo */
    inicio = clock();
    obs = method(keys, 0, N - 1);
    fin = clock();

    /* Comprobamos error en la ordenacion o fallo en clock() */
    if (obs == ERR || inicio == (clock_t)-1 || fin == (clock_t)-1) {
      free(keys);
      return ERR;
    }

    if (fin >= inicio) {
      total_time += (double)(fin - inicio) / CLOCKS_PER_SEC;
    }

    if (i == 0) {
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

  free(keys);

  /* Rellenamos la estructura TIME_AA con los promedios y cotas observadas */
  ptime->size = N;
  ptime->n_elems = n_perms;
  ptime->time = total_time / (double)n_perms;
  ptime->average_ob = (double)total_obs / (double)n_perms;
  ptime->min_ob = min_obs;
  ptime->max_ob = max_obs;

  return OK;
}

/***************************************************/
/* Function: generate_sorting_times                */
/*                                                 */
/* Automatiza la medicion de tiempos de ordenacion */
/* desde num_min hasta num_max con paso incr       */
/* usando generator y guarda la tabla en file.     */
/***************************************************/
short generate_sorting_times(pfunc_sort method,
                             pfunc_generator generator,
                             char *file,
                             int num_min,
                             int num_max,
                             int incr,
                             int n_perms)
{
  int n_times = 0;
  int current_N = 0;
  int i = 0;
  PTIME_AA table = NULL;
  short status = OK;
  long long n_times_ll = 0;

  /* Validacion completa de argumentos y rango [num_min, num_max] */
  if (!method || !generator || !file ||
      num_min <= 0 || num_max <= 0 || incr <= 0 ||
      n_perms <= 0 || num_min > num_max) {
    return ERR;
  }

  /* Calculo seguro del numero de filas de la tabla evitando overflow */
  n_times_ll = (((long long)num_max - (long long)num_min) / (long long)incr) + 1;
  if (n_times_ll <= 0 || n_times_ll > INT_MAX || (size_t)n_times_ll > SIZE_MAX / sizeof(TIME_AA)) {
    return ERR;
  }
  n_times = (int)n_times_ll;

  table = (PTIME_AA)calloc((size_t)n_times, sizeof(TIME_AA));
  if (!table) {
    return ERR;
  }

  current_N = num_min;

  /* Evaluamos todos los tamanos N desde num_min hasta num_max (incluido) */
  for (i = 0; i < n_times && current_N <= num_max; i++) {
    status = average_sorting_time(method, generator, n_perms, current_N, &table[i]);
    if (status == ERR) {
      free(table);
      return ERR;
    }
    if (current_N > INT_MAX - incr) {
      break;
    }
    current_N += incr;
  }

  /* Guardamos las n_times filas completas en el fichero de salida */
  status = save_time_table(file, table, n_times);

  free(table);
  return status;
}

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
  /* Validacion completa de argumentos, politica de orden y punteros */
  if (!method || (order != SORTED && order != NOT_SORTED) ||
      size <= 0 || n_perms <= 0 || !generator || n_keys <= 0 || !ptime) {
    return ERR;
  }

  /* Verificamos que las reservas de memoria no desborden size_t */
  if ((size_t)n_perms > SIZE_MAX / sizeof(PDICT) || (size_t)n_keys > SIZE_MAX / sizeof(int)) {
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

  /* 1. Generar n_perms permutaciones de tamano size */
  array = generate_permutations(n_perms, size);
  if (!array) {
    return ERR;
  }

  /* 2 y 3. Reservar diccionarios e insertar cada permutacion */
  dicts = (PDICT *)calloc((size_t)n_perms, sizeof(PDICT));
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
  keys = (int *)calloc((size_t)n_keys, sizeof(int));
  if (!keys) {
    for (i = 0; i < n_perms; i++) {
      free_dictionary(dicts[i]);
      free(array[i]);
    }
    free(dicts);
    free(array);
    return ERR;
  }

  /* Generamos la secuencia de claves de consulta en [1, size] */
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

  /* Buscamos las n_keys claves en cada uno de los n_perms diccionarios */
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
  ptime->n_elems = (total_searches > INT_MAX) ? INT_MAX : (int)total_searches;
  ptime->time = (fin >= inicio)
      ? ((double)(fin - inicio) / CLOCKS_PER_SEC) / (double)total_searches
      : 0.0;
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
  /* Validacion de parametros de entrada y rango [min_size, max_size] */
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
  long long n_times_ll = 0;

  /* Calculo seguro de la cantidad de tamanos a evaluar */
  n_times_ll = (((long long)max_size - (long long)min_size) / (long long)size_incr) + 1;
  if (n_times_ll <= 0 || n_times_ll > INT_MAX || (size_t)n_times_ll > SIZE_MAX / sizeof(TIME_AA)) {
    return ERR;
  }
  n_times = (int)n_times_ll;

  /* Reservamos la tabla de mediciones */
  table = (PTIME_AA)calloc((size_t)n_times, sizeof(TIME_AA));
  if (!table) {
    return ERR;
  }

  current_size = min_size;

  /* Ejecutamos average_search_time para cada tamano de la secuencia */
  for (i = 0; i < n_times && current_size <= max_size; i++) {
    status = average_search_time(method, order, current_size, n_perms,
                                 generator, n_keys, &table[i]);
    if (status == ERR) {
      free(table);
      return ERR;
    }
    if (current_size > INT_MAX - size_incr) {
      break;
    }
    current_size += size_incr;
  }

  /* Guardamos la tabla en fichero y liberamos memoria */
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
  /* Validacion de parametros */
  if (!file || !ptime || n_times <= 0) {
    return ERR;
  }

  int i = 0;
  FILE *f = NULL;

  f = fopen(file, "w");
  if (!f) {
    return ERR;
  }

  /* Cabecera comentada con '#' para que Gnuplot la ignore automaticamente */
  if (fprintf(f, "#N\t Time\t Average OB\t Max OB\t Min OB\n") < 0) {
    fclose(f);
    return ERR;
  }

  /* Escribimos las n_times filas completas (corregido: i < n_times) */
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

  /* Verificamos el cierre correcto del fichero */
  if (fclose(f) != 0) {
    return ERR;
  }

  return OK;
}