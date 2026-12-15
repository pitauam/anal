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
    /* [CORREGIDO / ANTI-FALLOS] Exigimos size > 0 y verificamos que size * sizeof(int) no desborde size_t */
    if (size <= 0 || (order != NOT_SORTED && order != SORTED) || (size_t)size > SIZE_MAX / sizeof(int)){
        return NULL;
    }

    PDICT dict = NULL;
    /* Reservamos la estructura principal del TAD Diccionario */
    dict = (PDICT)calloc(1, sizeof(DICT));
    if (!dict){
        return NULL;
    }

    /* Inicializamos metadatos: capacidad maxima, numero actual de elementos (0) y politica de orden */
    dict->size = size;
    dict->n_data = 0;
    dict->order = order;

    /* Reservamos la tabla interna de claves de capacidad size */
    dict->table = (int*)calloc((size_t)size, sizeof(int));

    if (!dict->table){
        /* Si falla la reserva de la tabla, liberamos la estructura para evitar fugas de memoria */
        free(dict);
        return NULL;
    }

    return dict;
}



/*La funci ́on free dictionary liberar ́a la memoria reservada para el diccionario, incluida la tabla de claves y la
propia estructura.*/
void free_dictionary(PDICT pdict){
    /*  Si pdict es NULL no hacemos nada; si pdict != NULL pero pdict->table es NULL,
     * debemos liberar igualmente pdict para no provocar una fuga de memoria */
    if (!pdict){
        return;
    }

    if (pdict->table) {
        free(pdict->table);
        pdict->table = NULL;
    }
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
    int ob = 0; /*  Contador de operaciones basicas (comparaciones entre claves) */

    /*  Verificamos puntero valido, tabla asignada, invariantes de tamano,
     * politica de orden valida y que quede espacio disponible (n_data < size) */
    if (!pdict || !pdict->table || pdict->size <= 0 || pdict->n_data < 0 ||
        (pdict->order != NOT_SORTED && pdict->order != SORTED) || pdict->n_data >= pdict->size){
        return ERR;
    }

    if (pdict->order == NOT_SORTED)
    {
        /* Tabla desordenada: insertamos al final en O(1) sin comparar claves (0 OB) */
        pdict->table[pdict->n_data] = key;
        pdict->n_data++;
        return 0;
    }
    else
    {
        /* Tabla ordenada: insertamos manteniendo el orden ascendente mediante desplazamiento
         * hacia la derecha (paso de insercion directa) y contamos cada comparacion de claves */
        i = pdict->n_data - 1;
        j = i + 1;

        while (j > 0)
        {
            if (ob == INT_MAX) return ERR; /*  Control de overflow en OB */
            ob++; /* Cada comparacion pdict->table[i] > key cuenta como 1 OB */
            if (pdict->table[i] > key)
            {
                pdict->table[j] = pdict->table[i];
                i--;
                j--;
            }
            else
            {
                /* Ya encontramos la posicion ordenada donde va key */
                break;
            }
        }

        pdict->table[j] = key;
        pdict->n_data++;
    }

    /*  Segun el enunciado y search.h, devuelve el numero de OB realizadas */
    return ob;
}


/*La funci ́n massive insertion dictionary insertar ́a en el diccionario las n keys claves almacenadas en la tabla
keys, mediante n keys llamadas a insert dictionary (una por clave).*/
int massive_insertion_dictionary(PDICT pdict, int *keys, int n_keys){

    int i = 0;
    int ob = 0;
    int total_ob = 0; /*  Acumulador del total de operaciones basicas realizadas */

    /*  Comprobamos punteros, invariantes del diccionario, n_keys > 0 y
     * que haya capacidad libre suficiente para las n_keys claves */
    if (!pdict || !pdict->table || pdict->size <= 0 || pdict->n_data < 0 ||
        (pdict->order != NOT_SORTED && pdict->order != SORTED) || pdict->n_data >= pdict->size ||
        !keys || n_keys <= 0 || n_keys > (pdict->size - pdict->n_data)){
        return ERR;
    }

    /* Insertamos secuencialmente cada una de las n_keys claves acumulando sus OB */
    for (i = 0; i < n_keys; i++)
    {
        ob = insert_dictionary(pdict, keys[i]);
        if (ob == ERR){
            return ERR;
        }
        if (total_ob > INT_MAX - ob) {
            return ERR; /*  Evita overflow de entero al sumar OB */
        }
        total_ob += ob;
    }

    /*  Segun el enunciado y search.h, devuelve el total de OB realizadas */
    return total_ob;
}

/*La funci ́n search dictionary buscar ́a la clave en el diccionario apuntado por pdict mediante el m ́etodo
indicado por method. Escribir ́a en *ppos el  ́ındice de la clave encontrada o NOT FOUND si no est ́a; devolver ́a el
n ́umero de operaciones b ́asicas realizadas o ERR si se produce un error*/
int search_dictionary(PDICT pdict, int key, int *ppos, pfunc_search method){

    int ret;

    /*  Verificamos punteros, politica de orden e integridad de size y n_data */
    if (!pdict || !pdict->table || pdict->size <= 0 || pdict->n_data < 0 || pdict->n_data > pdict->size ||
        (pdict->order != NOT_SORTED && pdict->order != SORTED) || !ppos || !method){
        return ERR;
    }

    /* Si el diccionario esta vacio, la clave no puede estar (NOT_FOUND) con 0 comparaciones */
    if (pdict->n_data == 0) {
        *ppos = NOT_FOUND;
        return 0;
    }

    /* Delegamos la busqueda en el intervalo activo [0 .. n_data - 1] */
    ret = method(pdict->table, 0, pdict->n_data - 1, key, ppos);

    if (ret == ERR)
    {
        return ERR;
    }

    return ret;
}

/**
 * Busqueda binaria (dicotomica) sobre el subvector ordenado table[F..L].
 * Requiere que table este ordenado ascendentemente.
 * Escribe el indice hallado (o NOT_FOUND) en *ppos y devuelve el numero de OB.
 */
int bin_search(int *table, int F, int L, int key, int *ppos)
{
    int mid, ob = 0;

    /* Validacion de punteros e intervalo de busqueda [F..L] */
    if (table == NULL || ppos == NULL || F < 0 || F > L) {
        return ERR;
    }

    *ppos = NOT_FOUND;

    /* Dividimos el intervalo de busqueda por la mitad en cada iteracion */
    while (F <= L) {
        /* Calculo seguro del indice central sin desbordar F + L */
        mid = F + (L - F) / 2;
        if (ob == INT_MAX) return ERR;
        ob++; /* Cada comparacion contra table[mid] cuenta como 1 OB */
        if (table[mid] == key) {
            *ppos = mid;
            return ob;
        } else if (key < table[mid]) {
            /* La clave solo puede estar en la mitad izquierda */
            L = mid - 1;
        } else {
            /* La clave solo puede estar en la mitad derecha */
            F = mid + 1;
        }
    }

    return ob;
}

/**
 * Busqueda lineal secuencial sobre table[F..L].
 * Valida tanto para tablas ordenadas como desordenadas.
 * Escribe el indice hallado (o NOT_FOUND) en *ppos y devuelve el numero de OB.
 */
int lin_search(int *table, int F, int L, int key, int *ppos)
{
    int i, ob = 0;

    /* Validacion de punteros e intervalo de busqueda [F..L] */
    if (table == NULL || ppos == NULL || F < 0 || F > L) {
        return ERR;
    }   

    *ppos = NOT_FOUND;

    /* Recorremos secuencialmente desde F hasta L */
    for (i = F; i <= L; i++) {
        if (ob == INT_MAX) return ERR;
        ob++; /* Comparacion table[i] == key */
        if (table[i] == key) {
            *ppos = i;
            return ob;
        }
    }

    return ob;
}

/**
 * Busqueda lineal autoorganizada (heuristica de transposicion) sobre table[F..L].
 * Si encuentra la clave en i > F, la intercambia con table[i - 1] para acercarla
 * al principio de la tabla y guarda en *ppos su nueva posicion (i - 1).
 */
int lin_auto_search(int *table, int F, int L, int key, int *ppos)
{
    int i, temp, ob = 0;

    /* Validacion de punteros e intervalo de busqueda [F..L] */
    if (table == NULL || ppos == NULL || F < 0 || F > L) {
        return ERR;
    }

    *ppos = NOT_FOUND;

    for (i = F; i <= L; i++) {
        if (ob == INT_MAX) return ERR;
        ob++; /* Comparacion table[i] == key */
        if (table[i] == key) {
            /* Si no esta ya en la primera posicion F, adelantamos la clave una posicion */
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