#include <limits.h>
#include <stdint.h>
#include <stdlib.h>
#include <math.h>

#include "search.h"
#include "permutations.h"

/*valores para las funciones de generar keys*/
#define ALPHA 1.5
#define PI 3.14159265358979323846


/*La funci ́on init dictionary crear ́a un diccionario vac ́ıo (sin datos) y reservar ́a espacio para una tabla de al
menos size posiciones. El argumento size indica la capacidad inicial, y order debe tomar el valor SORTED o
NOT SORTED para indicar si la tabla se mantendr ́a ordenada o desordenada.*/
PDICT init_dictionary(int size, char order){
    /*Si order no es ni NOT_SORTED (0) o SORTED (1), entonces devuelve NULL para evitar escribir en dict-> order algo que no tenga sentido*/
    if (size < 0 || (order != NOT_SORTED && order != SORTED)){
        return NULL;
    }

    PDICT dict = NULL;
    dict = (PDICT)calloc(1, sizeof(DICT));
    if (!dict){
        return NULL;
    }

    dict->size = size;
    dict->n_data = 0;
    dict->order = order;
    dict->table = (int*)calloc(size, sizeof(int));

    if (!dict->table){
        free(dict);
        return NULL;
    }

    return dict;
}



/*La funci ́on free dictionary liberar ́a la memoria reservada para el diccionario, incluida la tabla de claves y la
propia estructura.*/
void free_dictionary(PDICT pdict){
    if (!pdict || !pdict->table){
        return;
    }

    free(pdict->table);
    free(pdict);

    return;
}

/*La funci ́on insert dictionary insertar ́a la clave en el diccionario apuntado por pdict. Si el campo order vale
NOT SORTED, a ̃nadir ́a la clave al final de la tabla*/


/*En cambio, si el campo order vale SORTED, la funci ́on insertar ́a la clave en la posici ́on que permita conservar el
orden ascendente de la tabla. Tras a ̃nadirla en la posici ́on U, desplazar ́a hacia la derecha las claves anteriores
que sean mayores que ella. En el pseudoc ́odigo, P es el primer  ́ındice de la tabla:
A = T[U]; j = U - 1;
while (j >= P && T[j] > A)
T[j + 1] = T[j];
j--;
T[j + 1] = A;
Aviso: no es necesario llamar a ning ́un algoritmo de ordenaci ́on; basta con incorporar el c ́odigo anterior a la
funci ́on insert dictionary para mantener ordenadas las claves del diccionario.*/
int insert_dictionary(PDICT pdict, int key){

    int i = 0;
    int j = 0;

    if (!pdict || (pdict->order != NOT_SORTED && pdict->order != SORTED) || pdict->n_data >= pdict->size){
        return ERR;
    }

    if (pdict->order == NOT_SORTED)
    {
        pdict->table[pdict->n_data] = key;
        pdict->n_data++;
    }
    else
    {
        i = pdict->n_data - 1;
        j = i + 1;

        while (j > 0 && pdict->table[i] > key)
        {
            pdict->table[j] = pdict->table[i];
            i--;
            j--;
        }

        pdict->table[j] = key;
        pdict->n_data++;
    }

    return OK;
}


/*La funci ́n massive insertion dictionary insertar ́a en el diccionario las n keys claves almacenadas en la tabla
keys, mediante n keys llamadas a insert dictionary (una por clave).*/
int massive_insertion_dictionary(PDICT pdict, int *keys, int n_keys){

    int i = 0;

    if (!pdict || (pdict->order != NOT_SORTED && pdict->order != SORTED) || pdict->n_data >= pdict->size || !keys || n_keys <= 0 || n_keys > (pdict->size-pdict->n_data)){
        return ERR;
    }

    for (i= 0; i < n_keys; i++)
    {
        if (insert_dictionary(pdict, keys[i]) == ERR){
            return ERR;
        }
    }



    return OK;
}

/*La funci ́n search dictionary buscar ́a la clave en el diccionario apuntado por pdict mediante el m ́etodo
indicado por method. Escribir ́a en *ppos el  ́ındice de la clave encontrada o NOT FOUND si no est ́a; devolver ́a el
n ́umero de operaciones b ́asicas realizadas o ERR si se produce un error*/
int search_dictionary(PDICT pdict, int key, int *ppos, pfunc_search method){

    int ret;

    if (!pdict || (pdict->order != NOT_SORTED && pdict->order != SORTED) || !ppos || !method){
        return ERR;
    }

    if (pdict->n_data == 0) {
        *ppos = NOT_FOUND;
        return 0;
    }

    ret = method(pdict->table, 0, pdict->n_data - 1, key, ppos);

    if (ret == ERR)
    {
        return ERR;
    }

    return ret;
}

int bin_search(int *table, int F, int L, int key, int *ppos)
{
    int mid, ob = 0;

    if (table == NULL || ppos == NULL || F < 0 || F > L) {
        return ERR;
    }

    *ppos = NOT_FOUND;

    while (F <= L) {
        mid = F + (L - F) / 2;
        ob++;
        if (table[mid] == key) {
            *ppos = mid;
            return ob;
        } else if (key < table[mid]) {
            L = mid - 1;
        } else {
            F = mid + 1;
        }
    }

    return ob;
}

int lin_search(int *table, int F, int L, int key, int *ppos)
{
    int i, ob = 0;

    if (table == NULL || ppos == NULL || F < 0 || F > L) {
        return ERR;
    }   

    *ppos = NOT_FOUND;

    for (i = F; i <= L; i++) {
        ob++;
        if (table[i] == key) {
            *ppos = i;
            return ob;
        }
    }

    return ob;
}

int lin_auto_search(int *table, int F, int L, int key, int *ppos)
{
    int i, temp, ob = 0;

    if (table == NULL || ppos == NULL || F < 0 || F > L) {
        return ERR;
    }

    *ppos = NOT_FOUND;

    for (i = F; i <= L; i++) {
        ob++;
        if (table[i] == key) {
            if (i > F) {
                temp = table[i];
                table[i] = table[i - 1];
                table[i - 1] = temp;
                *ppos = i - 1;
            } else {
                *ppos = i;
            }
            return ob;
        }
    }

    return ob;
}