/**
 *
 * Descripcion: Implementation of time measurement functions
 *
 * Fichero: times.c
 * Autor: Carlos Aguirre Maeso
 * Version: 1.0
 * Fecha: 16-09-2019
 *
 */

#include "times.h"
#include "sorting.h"
#include <time.h>
#include "permutations.h"
#include <stdlib.h>
#include <stdio.h> /*para fopen*/
#include <limits.h> /*  Necesario para INT_MAX y control de desbordamiento */
#include <stdint.h> /*  Necesario para SIZE_MAX */

/***************************************************/
/* Function: average_sorting_time Date:   23/09/26 */
/*                                                 */
/* Your documentation                              */
/* Mide tiempo medio de CPU y estadisticas de OB   */
/* (media, minimo y maximo) de un metodo de        */
/* ordenacion sobre n_perms permutaciones de       */
/* tamano N.                                       */
/***************************************************/
short average_sorting_time(pfunc_sort metodo, 
                              int n_perms,
                              int N, 
                              PTIME_AA ptime)
{
  /* Validacion de punteros y parametros positivos */
  if (!metodo || n_perms <= 0 || N <= 0 || !ptime){
    return ERR;
  }

  int i = 0;
  int j = 0;
  clock_t inicio, fin;
  int **array = NULL;
  int obs = 0;
  int max_obs = 0;
  int min_obs = 0;
  long long total_obs = 0; /*  long long evita overflow al acumular OBs */
  double total_time = 0.0;

  /* Generamos las n_perms permutaciones aleatorias de tamano N */
  array = generate_permutations(n_perms, N);
  if (!array){
    return ERR;
  }

  /* Ejecutamos el metodo de ordenacion sobre cada permutacion cronometrando CPU */
  for (i = 0; i < n_perms; i++) {

    inicio = clock();
    obs = metodo(array[i], 0, N - 1);
    fin = clock();

    /*  Comprobamos si el algoritmo fallo o si clock() devolvio error (-1) */
    if (obs == ERR || inicio == (clock_t)-1 || fin == (clock_t)-1){
      for (j = 0; j < n_perms; j++)
      {
        free(array[j]);
      } 

      free(array);

      return ERR;
    }

    /* Acumulamos el tiempo de CPU en segundos asegurando valor no negativo */
    if (fin >= inicio) {
      total_time += (double)(fin - inicio) / CLOCKS_PER_SEC; /*casting para que devuelva todo*/
    }

    /* Actualizamos minimo, maximo y suma total de operaciones basicas */
    if (i == 0)
    {
      min_obs = obs;
      max_obs = obs;
    }
    else
    {
      if (obs < min_obs)
      {
        min_obs = obs;
      }

      if (obs > max_obs)
      {
        max_obs = obs;
      }
    }
    total_obs += obs;
  }

  /* Rellenamos la estructura de salida con los promedios y extremos obtenidos */
  ptime->N = N;
  ptime->n_elems = n_perms;
  ptime->time = total_time / n_perms;
  ptime->average_ob = (double)total_obs / n_perms;
  ptime->max_ob = max_obs;
  ptime->min_ob = min_obs;

  /* Liberamos toda la memoria dinamica reservada para las permutaciones */
  for (i = 0; i < n_perms; i++)
  {
    free(array[i]);
  }
  
  free(array);

  return OK;
}

/***************************************************/
/* Function: generate_sorting_times Date:  7/10/26 */
/*                                                 */
/* Your documentation                              */
/* Automatiza la medicion de tiempos desde num_min */
/* hasta num_max con paso incr y guarda la tabla   */
/* resultante en fichero.                          */
/***************************************************/
short generate_sorting_times(pfunc_sort method, char* file, 
                                int num_min, int num_max, 
                                int incr, int n_perms)
{
  /* Validacion completa de argumentos y rango [num_min, num_max] */
  if (!method || !file || num_min <= 0 || num_max <= 0 || incr <= 0 || n_perms <= 0 || num_min > num_max){
    return ERR;
  }

  int n_times = 0;
  int current_N = 0;
  int i = 0;
  PTIME_AA table = NULL;
  short status = OK;
  long long n_times_ll = 0;

  /* Calculamos el numero de filas de la tabla usando long long para evitar overflow */
  n_times_ll = (((long long)num_max - (long long)num_min) / (long long)incr) + 1;
  if (n_times_ll <= 0 || n_times_ll > INT_MAX || (size_t)n_times_ll > SIZE_MAX / sizeof(TIME_AA)) {
    return ERR;
  }
  n_times = (int)n_times_ll;

  /* Reservamos la tabla de estructuras TIME_AA */
  table = (PTIME_AA)calloc((size_t)n_times, sizeof(TIME_AA));
  if (!table){
    return ERR;
  }

  current_N = num_min;

  /* Medimos cada tamano N de la secuencia num_min, num_min + incr, ... <= num_max */
  for (i = 0; i < n_times && current_N <= num_max; i++)
  {
    status = average_sorting_time(method, n_perms, current_N, &table[i]);
    if (status == ERR)
    {
      free(table);

      return ERR;
    }
    /*  Evita desbordamiento de current_N + incr si num_max esta cerca de INT_MAX */
    if (current_N > INT_MAX - incr) {
      break;
    }
    current_N += incr;
  }

  /* Volcamos la tabla completa al fichero de salida y liberamos la memoria */
  status = save_time_table(file, table, n_times);
  
  free(table);

  return status;
}

  








/***************************************************/
/* Function: save_time_table Date:   7/10/26       */
/*                                                 */
/* Your documentation                              */
/* Escribe en fichero la tabla formateada con los  */
/* resultados de tiempo medio y operaciones basicas*/
/***************************************************/
short save_time_table(char* file, PTIME_AA ptime, int n_times)
{
  /* Validacion de parametros */
  if (!file || !ptime || n_times <= 0){
    return ERR;
  }

  int i = 0;

  /*una fila por tamaño, 6 columnas,*/
  FILE *f = NULL;
  f = fopen(file, "w");
  if (!f){
    return ERR;
  }

  /* Escribimos cabecera comentada con '#' para que GNUplot la ignore automaticamente */
  if (fprintf(f, "# N     |  n_elems  |     time     |     average_ob     |     min_ob     |     max_ob\n") < 0) {
    fclose(f);
    return ERR;
  }

  /* Escribimos cada fila comprobando errores de escritura en disco */
  for (i = 0; i < n_times; i++)
  {
    if (fprintf(f, "  %-5d | %-9d | %-12.6f | %-18.2f | %-12d | %-12d\n",
                ptime[i].N, ptime[i].n_elems, ptime[i].time,
                ptime[i].average_ob, ptime[i].min_ob, ptime[i].max_ob) < 0) {
      fclose(f);
      return ERR;
    }
  }

  /*  Comprobamos fclose para asegurar el volcado completo del buffer */
  if (fclose(f) != 0) {
    return ERR;
  }

  return OK;
}