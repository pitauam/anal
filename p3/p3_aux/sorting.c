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
#include <stdlib.h>
#include <stdio.h>
#include <limits.h> /*  Necesario para INT_MAX y control de overflow en count_ob */
#include <stdint.h> /*  Necesario para SIZE_MAX antes de reservar memoria auxiliar */
#include <math.h>


/***************************************************/
/* Function: InsertSort    Date:30/09/26           */
/* Your comment                                    */
/* Ordena de menor a mayor el subvector array[ip..iu] */
/* mediante insercion directa y devuelve el numero */
/* de comparaciones entre claves (OB) realizadas.  */
/***************************************************/
int InsertSort(int* array, int ip, int iu)
{
  int i,j,key;
  int count_ob = 0;
  int seguir;

  /* Validacion de puntero nulo e indices negativos fuera de rango.
   *  Admitimos iu >= -1 para soportar segmentos vacios (ip > iu) */
  if(!array || ip < 0 || iu < -1)
    return ERR;

  /* Si el segmento tiene 0 o 1 elementos (ip >= iu), ya esta ordenado con 0 OB */
  if (ip >= iu)
    return 0;

  /* Recorremos desde el segundo elemento del segmento (ip + 1) hasta el ultimo (iu) */
  for (i = ip + 1; i <= iu; i++) {
    key = array[i]; /* Clave actual a insertar en el subvector izquierdo ya ordenado */
    j = i - 1;
    seguir = 1;
  
    /* Desplazamos hacia la derecha los elementos mayores que key */
    while (j >= ip && seguir) {
      if (count_ob == INT_MAX) return ERR; /*  Evita desbordamiento del contador */
      count_ob++; /* Cada comparacion entre claves cuenta como 1 OB */
            
      if (array[j] > key) {            
        array[j + 1] = array[j];
        j--;
      } else {
        /* Al encontrar un elemento <= key, detenemos el bucle sin mas comparaciones */
        seguir = 0; 
      }
    }
    /* Colocamos la clave en su hueco definitivo */
    array[j + 1] = key;
  }

  return count_ob;  
}


/***************************************************/
/* Function: BubbleSort    Date:07/10/26           */
/* Your comment                                    */
/* Ordena de menor a mayor el subvector array[ip..iu] */
/* mediante burbuja con bandera de parada temprana */
/* y devuelve el total de comparaciones (OB).      */
/***************************************************/
int BubbleSort(int* array, int ip, int iu)
{
  int i, j, key;
  int count_ob = 0;
  int seguir;

  /* Validacion de parametros de entrada; admite segmento vacio (ip > iu con iu >= -1) */
  if(!array || ip < 0 || iu < -1){
    return ERR;
  }

  /* Un segmento vacio o unitario no requiere comparaciones */
  if (ip >= iu) {
    return 0;
  }

  i = iu;
  seguir = 1;

  /* En cada pasada llevamos el maximo del subvector restante a la posicion i.
   * Si en una pasada completa no hay intercambios (seguir == 0), terminamos antes. */
  while(i > ip && seguir)
  {
    seguir = 0;

    for(j = ip; j < i; j++)
    {
      if (count_ob == INT_MAX) return ERR; /*  Control de overflow en OB */
      count_ob++; /* Comparacion entre dos claves adyacentes */
      if(array[j] > array[j+1])
      {
        /* Intercambio de elementos adyacentes desordenados */
        key = array[j];
        array[j] = array[j+1];
        array[j+1] = key;
        
        seguir = 1;
      }
    }
    
    i--; 
  }
  
  return count_ob;
}


/***************************************************/
/* Function: MergeSort    Date:21/10/26            */
/* Your comment                                    */
/* Implementacion recursiva de MergeSort sobre     */
/* array[ip..iu] (divide y venceras).              */
/***************************************************/

/*ip: primero, iu: ultimo, im: medio (ult indice de la mitad izq)
ob: comparacion de claves
ordenar de menor a mayor
err si hay un error y numero de ob ejecutadas si no hay error
el recuento debe incluir las llamadas recursivas */
int MergeSort(int* array, int ip, int iu)
{
  int medio = -1;
  int rec_izq = 0;
  int rec_der = 0;
  int rec_merge = 0;

  /* Comprobacion de puntero e indices validos (permite segmento vacio ip > iu con iu >= -1) */
  if (!array || ip < 0 || iu < -1){
    return ERR; /*ERR es -1*/
  }

  /* Caso base: segmento vacio o de un unico elemento -> ya ordenado con 0 OB */
  if (ip >= iu){
    return 0;
  }
  
  /* Calculo del punto medio evitando desbordamiento de (ip + iu) */
  medio = ip + ((iu-ip) / 2); /*partir*/

  /* Llamada recursiva sobre la mitad izquierda [ip..medio] */
  rec_izq = MergeSort(array, ip, medio);
  if (rec_izq == ERR){
    return ERR;
  }

  /* Llamada recursiva sobre la mitad derecha [medio+1..iu] */
  rec_der = MergeSort(array, medio + 1, iu);
  if (rec_der == ERR){
    return ERR;
  }

  /* Mezcla ordenada de ambas mitades ya ordenadas */
  rec_merge = merge(array, ip, iu, medio);
  if (rec_merge == ERR){
    return ERR;
  }

  /*  Verificamos que la suma acumulada de OB no desborde INT_MAX */
  if (rec_izq > INT_MAX - rec_der || (rec_izq + rec_der) > INT_MAX - rec_merge) {
    return ERR;
  }

  return rec_izq + rec_der + rec_merge;

}







/***************************************************/
/* Function: merge   (combinar) Date:21/10/26      */
/* Your comment                                    */
/* Combina en orden ascendente las dos mitades ya  */
/* ordenadas array[ip..im] y array[im+1..iu] sin   */
/* alterar elementos fuera de [ip..iu].            */
/***************************************************/
int merge(int* array, int ip, int iu, int im)
{
  int *array_aux = NULL;
  int i;
  int j;
  int k;
  int count_ob = 0;

  /* Validacion estricta de indices: ip <= im < iu garantiza dos subvectores no vacios */
  if (!array || ip < 0 || ip > im || im >= iu) {
    return ERR;
  }

  /*  Verificamos que (iu + 1) no desborde int ni size_t al reservar */
  if (iu == INT_MAX || (size_t)iu + 1 > SIZE_MAX / sizeof(int)) {
    return ERR;
  }

  /* Reservamos vector auxiliar para realizar la mezcla ordenada */
  array_aux = (int*)calloc((size_t)iu + 1, sizeof(int));
  if (!array_aux) {
    return ERR;
  }

  i = ip;      /* Puntero de lectura en la mitad izquierda [ip..im] */
  j = im + 1;  /* Puntero de lectura en la mitad derecha [im+1..iu] */
  k = ip;      /* Puntero de escritura en array_aux[ip..iu] */
  
  /* Comparamos elementos de ambas mitades mientras queden datos en las dos */
  while (i <= im && j <= iu)
  {
    if (count_ob == INT_MAX) {
      free(array_aux);
      return ERR;
    }
    count_ob++; /* Cada comparacion entre array[i] y array[j] es 1 OB */
    if (array[i] < array[j])
    {
      array_aux[k] = array[i];
      i++;
    }
    else
    {
      array_aux[k] = array[j];
      j++;
    }
    k++;
  }

  /* Si se agoto la mitad izquierda, copiamos el resto de la mitad derecha (sin OB) */
  if (i > im)
  {
    while (j <= iu)
    {
      array_aux[k] = array[j];
      j++;
      k++;
    }
  }
  /* Si se agoto la mitad derecha, copiamos el resto de la mitad izquierda (sin OB) */
  else if (j > iu)
  {
    while (i <= im)
    {
      array_aux[k] = array[i];
      i++;
      k++;
    }
  }

  /* Volcamos el segmento mezclado de vuelta sobre array[ip..iu] sin tocar el exterior */
  for (k = ip; k <= iu; k++) {
    array[k] = array_aux[k];
  }

  free(array_aux);
  return count_ob;
}


/***************************************************/
/* Function: pivot_min                             */
/* Selecciona el primer elemento como pivote       */
/* Escribe ip en *pos y devuelve 0 (no compara).   */
/***************************************************/
int pivot_min(int* array, int ip, int iu, int* pos) {
    if (!array || !pos || ip < 0 || ip > iu) return ERR;
    
    *pos = ip;
    return 0; 
}

/***************************************************/
/* Function: partition                             */
/* Particiona array[ip..iu] alrededor del pivote   */
/* elegido por pivot, deja el pivote en su sitio   */
/* definitivo (*pos) y devuelve total de OB.       */
/***************************************************/
int partition(int* array, int ip, int iu, int* pos, pfunc_pivot pivot) {
    int k, i, piv_val, temp, ob_pivot = 0, count_ob = 0;

    if (!array || !pos || !pivot || ip < 0 || ip > iu) return ERR;

    /* Obtenemos el indice del pivote y sumamos las OB empleadas por el selector */
    ob_pivot = pivot(array, ip, iu, pos);
    if (ob_pivot == ERR) return ERR;
    if (*pos < ip || *pos > iu) return ERR; /*  Verifica indice de pivote valido */
    count_ob += ob_pivot;

    piv_val = array[*pos];
    
    /* Llevamos temporalmente el pivote al inicio del segmento (ip) */
    temp = array[ip];
    array[ip] = array[*pos];
    array[*pos] = temp;

    /* k marca el limite derecho de los elementos estrictamente menores que piv_val */
    k = ip;
    for (i = ip + 1; i <= iu; i++) {
        if (count_ob == INT_MAX) return ERR; /*  Evita overflow de OB */
        count_ob++; /* Comparacion array[i] < piv_val */
        if (array[i] < piv_val) {
            k++;
            temp = array[i];
            array[i] = array[k];
            array[k] = temp;
        }
    }
    
    /* Colocamos el pivote en su posicion final k (izquierda < piv_val, derecha >= piv_val) */
    temp = array[ip];
    array[ip] = array[k];
    array[k] = temp;
    
    *pos = k;
    return count_ob;
}


/***************************************************/
/* Function: QuickSort_min                         */
/* Ordena el array usando el algoritmo QuickSort   */
/* tomando como pivote el primer elemento (ip).    */
/***************************************************/
int QuickSort_min(int* array, int ip, int iu) {
    int pos, ob_part, ob_izq, ob_der, count_ob = 0;

    /* Nota: iu < -1 permite recibir pos - 1 == -1 cuando el pivote queda en pos == 0 */
    if (!array || ip < 0 || iu < -1) return ERR;
    /* Caso base: subvector vacio (ip > iu) o de 1 elemento (ip == iu) */
    if (ip >= iu) return 0;

    /* Particionamos el segmento actual y obtenemos la posicion final del pivote */
    ob_part = partition(array, ip, iu, &pos, pivot_min);
    if (ob_part == ERR) return ERR;
    count_ob += ob_part;

    /* Ordenamos recursivamente la particion izquierda [ip..pos-1] */
    ob_izq = QuickSort_min(array, ip, pos - 1);
    if (ob_izq == ERR) return ERR;
    if (count_ob > INT_MAX - ob_izq) return ERR;
    count_ob += ob_izq;

    /* Ordenamos recursivamente la particion derecha [pos+1..iu] */
    ob_der = QuickSort_min(array, pos + 1, iu);
    if (ob_der == ERR) return ERR;
    if (count_ob > INT_MAX - ob_der) return ERR;
    count_ob += ob_der;

    return count_ob;
}

/***************************************************/
/* Function: pivot_median                          */
/* Selecciona la mediana de ip, centro e iu        */
/* Devuelve el numero de comparaciones (2 o 3 OB). */
/***************************************************/
int pivot_median(int* array, int ip, int iu, int* pos) {
    int im;
    int count_ob = 0;

    if (!array || !pos || ip < 0 || ip > iu) return ERR;

    /* Calculo seguro del indice central sin desbordamiento de suma */
    im = ip + (iu - ip) / 2;

    /* Arbol de decision para hallar la mediana entre array[ip], array[im] y array[iu] */
    count_ob++;
    if (array[ip] < array[im]) {
        count_ob++;
        if (array[im] < array[iu]) {
            *pos = im;
        } else {
            count_ob++;
            if (array[ip] < array[iu]) {
                *pos = iu;
            } else {
                *pos = ip;
            }
        }
    } else {
        count_ob++;
        if (array[ip] < array[iu]) {
            *pos = ip;
        } else {
            count_ob++;
            if (array[im] < array[iu]) {
                *pos = iu;
            } else {
                *pos = im;
            }
        }
    }

    return count_ob;
}

/***************************************************/
/* Function: QuickSort_median                      */
/* QuickSort usando mediana de tres como pivote    */
/***************************************************/
int QuickSort_median(int* array, int ip, int iu) {
    int pos, ob_part, ob_izq, ob_der, count_ob = 0;

    /* Admite iu == -1 por llamadas recursivas cuando pos == 0 */
    if (!array || ip < 0 || iu < -1) return ERR;
    if (ip >= iu) return 0;

    /* Particion usando mediana de tres (suma OB de selector + OB de particion) */
    ob_part = partition(array, ip, iu, &pos, pivot_median);
    if (ob_part == ERR) return ERR;
    count_ob += ob_part;

    /* Subproblema izquierdo [ip..pos-1] */
    ob_izq = QuickSort_median(array, ip, pos - 1);
    if (ob_izq == ERR) return ERR;
    if (count_ob > INT_MAX - ob_izq) return ERR;
    count_ob += ob_izq;

    /* Subproblema derecho [pos+1..iu] */
    ob_der = QuickSort_median(array, pos + 1, iu);
    if (ob_der == ERR) return ERR;
    if (count_ob > INT_MAX - ob_der) return ERR;
    count_ob += ob_der;

    return count_ob;
}

/***************************************************/
/* Function: pivot_mean                            */
/* Selecciona el indice central del segmento       */
/* sin desbordamiento de suma y devuelve 0 OB.     */
/***************************************************/
int pivot_mean(int* array, int ip, int iu, int* pos) {
    if (!array || !pos || ip < 0 || ip > iu) return ERR;
    *pos = ip + (iu - ip) / 2;
    return 0;
}

/***************************************************/
/* Function: QuickSort_mean                        */
/* QuickSort usando el elemento central como pivote*/
/***************************************************/
int QuickSort_mean(int* array, int ip, int iu) {
    int pos, ob_part, ob_izq, ob_der, count_ob = 0;

    /* Admite iu == -1 por llamadas recursivas cuando pos == 0 */
    if (!array || ip < 0 || iu < -1) return ERR;
    if (ip >= iu) return 0;

    /* Particion tomando el indice central como pivote */
    ob_part = partition(array, ip, iu, &pos, pivot_mean);
    if (ob_part == ERR) return ERR;
    count_ob += ob_part;

    /* Subproblema izquierdo [ip..pos-1] */
    ob_izq = QuickSort_mean(array, ip, pos - 1);
    if (ob_izq == ERR) return ERR;
    if (count_ob > INT_MAX - ob_izq) return ERR;
    count_ob += ob_izq;

    /* Subproblema derecho [pos+1..iu] */
    ob_der = QuickSort_mean(array, pos + 1, iu);
    if (ob_der == ERR) return ERR;
    if (count_ob > INT_MAX - ob_der) return ERR;
    count_ob += ob_der;

    return count_ob;
}

/***************************************************/
/* Function: quicksort                             */
/* Alias de QuickSort_median (pivote mediana de 3) */
/* para compatibilidad directa con el examen.      */
/***************************************************/
int quicksort(int* array, int ip, int iu) {
    return QuickSort_median(array, ip, iu);
}

int quicksort_pivot(int* array, int ip, int iu, pfunc_pivot pivot) {
    int pos, ob_part, ob_izq, ob_der, count_ob = 0;

    if (!array || !pivot || ip < 0 || iu < -1) return ERR;
    if (ip >= iu) return 0;

    ob_part = partition(array, ip, iu, &pos, pivot);
    if (ob_part == ERR) return ERR;
    count_ob += ob_part;

    ob_izq = quicksort_pivot(array, ip, pos - 1, pivot);
    if (ob_izq == ERR) return ERR;
    if (count_ob > INT_MAX - ob_izq) return ERR;
    count_ob += ob_izq;

    ob_der = quicksort_pivot(array, pos + 1, iu, pivot);
    if (ob_der == ERR) return ERR;
    if (count_ob > INT_MAX - ob_der) return ERR;
    count_ob += ob_der;

    return count_ob;
}



/*si prof = 0 entonces se cambia de qs a mergesort
int introsort(int* tabla,int ip,int iu,pfunc_pivot pivote,int prof){
  if (!tabla || ip < 0 || iu < -1 || !pivote)
  {
    return ERR;
  }
  if (prof <= 0){
    return MergeSort(tabla, ip, iu);
  }
  

  return quicksort(tabla, ip, iu, pivote);
}

int introsort1(int* array, int ip, int iu) {
    if (!array || ip < 0 || iu < -1) return ERR;
    if (ip >= iu) return 0;

    return introsort(array, ip, iu, random_num(ip, iu), (int)floor(log((double)(iu - ip + 1)) / log(2.0)));
}

int QuickSearch(int *table, int ip, int iu, int key, int *ppos)
{
    int pos, ob_part, ob_rec, count_ob = 0;

    if (!table || !ppos || ip < 0 || iu < -1) {
        return ERR;
    }

    /* Caso base 1: intervalo vacio -> clave no encontrada 
    if (ip > iu) {
        *ppos = NOT_FOUND;
        return 0;
    }

    /* Caso base 2: subvector de 1 elemento -> comprobamos directamente (1 OB) 
    if (ip == iu) {
        if (table[ip] == key) {
            *ppos = ip;
        } else {
            *ppos = NOT_FOUND;
        }
        return 1;
    }

    /* Particionamos [ip..iu] tomando el pivote central (o pivot_median) 
    ob_part = partition(table, ip, iu, &pos, pivot_mean);
    if (ob_part == ERR) {
        return ERR;
    }
    count_ob += ob_part;

    /* Comparamos la clave buscada con el pivote colocado en pos (1 OB) 
    if (count_ob == INT_MAX) return ERR;
    count_ob++;
    if (key == table[pos]) {
        *ppos = pos;
        return count_ob;
    }

    /* Bajamos unicamente por la mitad donde puede encontrarse key 
    if (key < table[pos]) {
        ob_rec = QuickSearch(table, ip, pos - 1, key, ppos);
    } else {
        ob_rec = QuickSearch(table, pos + 1, iu, key, ppos);
    }

    if (ob_rec == ERR) return ERR;
    if (count_ob > INT_MAX - ob_rec) return ERR;
    count_ob += ob_rec;

    return count_ob;
}*/