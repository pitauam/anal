/***********************************************************/
/* Program: exercise2                                      */
/* Authors: Santiago Pita y Matias Cantalejo               */
/* Group:   12                                             */
/*                                                         */
/* Evalua empiricamente el rendimiento de QuickSort        */
/* (pivote mediana de tres, QuickSort_median / quicksort)  */
/* bajo distintas distribuciones de entrada:               */
/*   - perm:      permutacion aleatoria sin repetidos      */
/*   - uniform:   distribucion uniforme en [0, N]          */
/*   - potential: distribucion potencial (claves repetidas)*/
/*                                                         */
/* Uso:                                                    */
/*   ./exercise2 -num_min <int> -num_max <int> -incr <int> */
/*               -n_times <int> -outputFile <string>       */
/*               [-generator <perm|uniform|potential>]     */
/***********************************************************/

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "permutations.h"
#include "sorting.h"
#include "times.h"

/* Convierte una cadena a entero positivo validando rango y formato estricto */
static int parse_positive_int(const char *text, int *value)
{
    char *end = NULL;
    long parsed;

    if (text == NULL || value == NULL)
        return 0;

    errno = 0;
    parsed = strtol(text, &end, 10);
    if (errno != 0 || *text == '\0' || *end != '\0' ||
        parsed <= 0 || parsed > INT_MAX)
        return 0;

    *value = (int)parsed;
    return 1;
}

static void print_usage(const char *prog_name)
{
    fprintf(stderr, "Error in the input parameters:\n\n");
    fprintf(stderr, "%s -num_min <int> -num_max <int> -incr <int> "
                    "-n_times <int> -outputFile <string> "
                    "[-generator <perm|uniform|potential>]\n", prog_name);
    fprintf(stderr, "Where:\n");
    fprintf(stderr, "  -num_min:    minimum number of elements in the array\n");
    fprintf(stderr, "  -num_max:    maximum number of elements in the array\n");
    fprintf(stderr, "  -incr:       size increment between experiments\n");
    fprintf(stderr, "  -n_times:    number of repetitions to average per size\n");
    fprintf(stderr, "  -outputFile: output .log file name\n");
    fprintf(stderr, "  -generator:  perm | uniform | potential (default: potential)\n");
}

int main(int argc, char **argv)
{
    int i;
    int num_min = 0, num_max = 0, incr = 0, n_times = 0;
    int have_min = 0, have_max = 0, have_incr = 0, have_times = 0, have_file = 0;
    int have_gen = 0;
    const char *file_name = NULL;
    const char *gen_name = "potential";
    pfunc_generator generator = generate_potential;
    short ret;

    /* Acepta los 5 pares clasicos del examen (argc == 11) o 6 pares con -generator (argc == 13) */
    if (argc != 11 && argc != 13) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    printf("Exam: QuickSort input distribution analysis\n");
    printf("Done by: Santiago Pita y Matias Cantalejo\n");
    printf("Group: 12\n");

    for (i = 1; i < argc; i += 2) {
        if (strcmp(argv[i], "-num_min") == 0 && !have_min) {
            if (!parse_positive_int(argv[i + 1], &num_min)) {
                fprintf(stderr, "Invalid value for -num_min: %s\n", argv[i + 1]);
                return EXIT_FAILURE;
            }
            have_min = 1;
        } else if (strcmp(argv[i], "-num_max") == 0 && !have_max) {
            if (!parse_positive_int(argv[i + 1], &num_max)) {
                fprintf(stderr, "Invalid value for -num_max: %s\n", argv[i + 1]);
                return EXIT_FAILURE;
            }
            have_max = 1;
        } else if (strcmp(argv[i], "-incr") == 0 && !have_incr) {
            if (!parse_positive_int(argv[i + 1], &incr)) {
                fprintf(stderr, "Invalid value for -incr: %s\n", argv[i + 1]);
                return EXIT_FAILURE;
            }
            have_incr = 1;
        } else if ((strcmp(argv[i], "-n_times") == 0 || strcmp(argv[i], "-numP") == 0) && !have_times) {
            if (!parse_positive_int(argv[i + 1], &n_times)) {
                fprintf(stderr, "Invalid value for %s: %s\n", argv[i], argv[i + 1]);
                return EXIT_FAILURE;
            }
            have_times = 1;
        } else if (strcmp(argv[i], "-outputFile") == 0 && !have_file) {
            if (argv[i + 1][0] == '\0') {
                fprintf(stderr, "Output file name cannot be empty.\n");
                return EXIT_FAILURE;
            }
            file_name = argv[i + 1];
            have_file = 1;
        } else if (strcmp(argv[i], "-generator") == 0 && !have_gen) {
            gen_name = argv[i + 1];
            if (strcmp(gen_name, "perm") == 0 || strcmp(gen_name, "permutacion") == 0) {
                generator = generate_perm;
            } else if (strcmp(gen_name, "uniform") == 0 || strcmp(gen_name, "uniforme") == 0) {
                generator = generate_uniform;
            } else if (strcmp(gen_name, "potential") == 0 || strcmp(gen_name, "potencial") == 0) {
                generator = generate_potential;
            } else {
                fprintf(stderr, "Invalid generator '%s'; use perm, uniform, or potential.\n", gen_name);
                return EXIT_FAILURE;
            }
            have_gen = 1;
        } else {
            fprintf(stderr, "Unknown or duplicate parameter: %s\n", argv[i]);
            print_usage(argv[0]);
            return EXIT_FAILURE;
        }
    }

    if (!have_min || !have_max || !have_incr || !have_times || !have_file || num_min > num_max) {
        fprintf(stderr, "Missing required parameters or num_min > num_max.\n");
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    srand((unsigned int)time(NULL));

    /* Ejecutamos QuickSort con pivote mediana de tres (quicksort / QuickSort_median) */
    ret = generate_sorting_times(quicksort, generator, (char *)file_name,
                                 num_min, num_max, incr, n_times);
    if (ret == ERR) {
        fprintf(stderr, "Error in function generate_sorting_times\n");
        return EXIT_FAILURE;
    }

    printf("Correct output (%s -> %s)\n", gen_name, file_name);
    return EXIT_SUCCESS;
}