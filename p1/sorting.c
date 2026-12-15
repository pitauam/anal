/**
 *
 * Descripcion: Implementation of sorting functions
 *
 * Fichero: sorting.c
 * Autor: Carlos Aguirre
 * Version: 1.0
 * Fecha: 16-09-2019
 *
 */


#include "sorting.h"

/***************************************************/
/* Function: InsertSort    Date:30/09/26           */
/* Authors: Santiago Pita y Matias Cantalejo       */
/*                                                 */
/* Ordena de menor a mayor el subsegmento [ip, iu] */
/* mediante insercion directa.                     */
/* OB: comparacion de claves (array[j] > key).     */
/* Devuelve el numero de OBs o ERR si hay error.   */
/***************************************************/
int InsertSort(int* array, int ip, int iu)
{
  int i, j, key;
  int count_ob = 0;
  int seguir;

  if (!array || ip < 0 || ip > iu)
    return ERR;

  /* i recorre desde el segundo elemento (ip + 1) hasta el ultimo (iu) */
  for (i = ip + 1; i <= iu; i++) {
    key = array[i]; /* Guardamos el valor que queremos colocar */
    j = i - 1;      /* j apunta al final de la parte izquierda ya ordenada */
    seguir = 1;

    /* Mientras no nos salgamos por la izquierda (j >= ip) y no hayamos encontrado hueco */
    while (j >= ip && seguir) {
      count_ob++; /* Contamos la comparacion ANTES del if para contar tambien cuando falla */

      if (array[j] > key) {
        array[j + 1] = array[j]; /* Hacemos hueco desplazando el mayor a la derecha */
        j--;                     /* Seguimos mirando mas a la izquierda */
      } else {
        seguir = 0; /* array[j] <= key: ya hemos encontrado su sitio, salimos del while */
      }
    }

    array[j + 1] = key; /* Insertamos key justo a la derecha del primer elemento <= key */
  }

  return count_ob;
}


/***************************************************/
/* Function: BubbleSort    Date:07/10/26           */
/* Authors: Santiago Pita y Matias Cantalejo       */
/*                                                 */
/* En la cabecera ponia SelectSort.                */
/* Ordena de menor a mayor el subsegmento [ip, iu] */
/* mediante burbuja optimizada (parada anticipada).*/
/* OB: comparacion adyacente array[j] > array[j+1].*/
/* Devuelve el numero de OBs o ERR si hay error.   */
/***************************************************/
int BubbleSort(int* array, int ip, int iu)
{
  int i, j, key;
  int count_ob = 0;
  int seguir;

  if (!array || ip < 0 || ip > iu) {
    return ERR;
  }

  i = iu;     /* i es el tope derecho donde ira quedando fijado el mayor de cada pasada */
  seguir = 1; /* Bandera de parada anticipada: 1 = hubo cambios, 0 = ya esta ordenado */

  while (i > ip && seguir) {
    seguir = 0; /* Suponemos al empezar la pasada que ya esta ordenado */

    for (j = ip; j < i; j++) {
      count_ob++; /* Operacion basica: comparar elementos adyacentes */
      if (array[j] > array[j + 1]) {
        /* Intercambio (swap) */
        key = array[j];
        array[j] = array[j + 1];
        array[j + 1] = key;

        seguir = 1; /* Como hubo intercambio, habra que hacer al menos otra pasada */
      }
    }

    i--; /* El elemento en array[i] ya es el definitivo, reducimos el limite */
  }

  return count_ob;
}