CC = cc -std=c99 -Wall -Wextra -pedantic
CFLAGS = -O2
LDLIBS = -lm

PROGRAMS = exercise1 \
           exercise2 \
           exercise3

all: $(PROGRAMS)

.PHONY: clean exercises exercises_valgrind examen valgrind_examen apartado5

permutations.o: permutations.c permutations.h
	$(CC) $(CFLAGS) -c permutations.c

sorting.o: sorting.c sorting.h
	$(CC) $(CFLAGS) -c sorting.c

search.o: search.c search.h permutations.h
	$(CC) $(CFLAGS) -c search.c

gen.o: gen.c gen.h
	$(CC) $(CFLAGS) -c gen.c

times.o: times.c times.h search.h sorting.h permutations.h
	$(CC) $(CFLAGS) -c times.c

exercise1: exercise1.c gen.o search.o permutations.o gen.h search.h permutations.h
	$(CC) $(CFLAGS) -o $@ exercise1.c gen.o search.o permutations.o $(LDLIBS)

exercise2: exercise2.c sorting.o times.o search.o permutations.o sorting.h times.h search.h permutations.h
	$(CC) $(CFLAGS) -o $@ exercise2.c sorting.o times.o search.o permutations.o $(LDLIBS)

exercise3: exercise3.c gen.o times.o search.o permutations.o gen.h times.h search.h permutations.h
	$(CC) $(CFLAGS) -o $@ exercise3.c gen.o times.o search.o permutations.o $(LDLIBS)

clean:
	rm -f *.o $(PROGRAMS)
	rm -f experimentos/*.dat experimentos/*.png resultados.dat
	rm -f *.log *.png coment.txt
	rm -f *.o exercise1 exercise2 exercise3

# Ejecucion completa del examen (genera Qsperm.log, Qsun.log, Qspo.log, fit.log y las 2 graficas)
examen: exercise2
	./exercise2 -num_min 1000 -num_max 5000 -incr 1000 -n_times 1000 -generator perm -outputFile Qsperm.log
	./exercise2 -num_min 1000 -num_max 5000 -incr 1000 -n_times 1000 -generator uniform -outputFile Qsun.log
	./exercise2 -num_min 1000 -num_max 5000 -incr 1000 -n_times 1000 -generator potential -outputFile Qspo.log
	gnuplot grafica_ejercicio2.gp
	gnuplot grafica_ejercicio3.gp

valgrind_examen: exercise2
	valgrind --leak-check=full ./exercise2 -num_min 100 -num_max 300 -incr 100 -n_times 10 -generator potential -outputFile test_valgrind.log
	rm -f test_valgrind.log

exercises: all
	./exercise1 --keys 10 --max 100 --generator uniform
	./exercise2 -num_min 100 -num_max 500 -incr 100 -n_times 10 -generator potential -outputFile resultados.dat
	./exercise3 --min-size 100 --max-size 500 --size_incr 100 --n_perms 5 --n_keys 10 --generator uniform --order unsorted --method linear --output resultados.dat

exercises_valgrind: all
	valgrind --leak-check=full ./exercise1 --keys 10 --max 100 --generator uniform
	valgrind --leak-check=full ./exercise2 -num_min 100 -num_max 500 -incr 100 -n_times 10 -generator potential -outputFile resultados.dat
	valgrind --leak-check=full ./exercise3 --min-size 100 --max-size 500 --size_incr 100 --n_perms 5 --n_keys 10 --generator uniform --order unsorted --method linear --output resultados.dat

apartado5: all
	mkdir -p experimentos
	./exercise3 --min-size 1000 --max-size 10000 --size_incr 1000 --n_perms 100 --n_keys 10000 --generator uniform --order sorted --method linear --output experimentos/uniform_sorted_linear.dat
	./exercise3 --min-size 1000 --max-size 10000 --size_incr 1000 --n_perms 100 --n_keys 10000 --generator uniform --order sorted --method binary --output experimentos/uniform_sorted_binary.dat
	./exercise3 --min-size 1000 --max-size 10000 --size_incr 1000 --n_perms 100 --n_keys 10000 --generator uniform --order unsorted --method linear --output experimentos/uniform_unsorted_linear.dat
	./exercise3 --min-size 1000 --max-size 10000 --size_incr 1000 --n_perms 100 --n_keys 10000 --generator uniform --order unsorted --method auto --output experimentos/uniform_unsorted_auto.dat
	./exercise3 --min-size 1000 --max-size 10000 --size_incr 1000 --n_perms 100 --n_keys 10000 --generator potential --order sorted --method linear --output experimentos/potential_sorted_linear.dat
	./exercise3 --min-size 1000 --max-size 10000 --size_incr 1000 --n_perms 100 --n_keys 10000 --generator potential --order sorted --method binary --output experimentos/potential_sorted_binary.dat
	./exercise3 --min-size 1000 --max-size 10000 --size_incr 1000 --n_perms 100 --n_keys 10000 --generator potential --order unsorted --method linear --output experimentos/potential_unsorted_linear.dat
	./exercise3 --min-size 1000 --max-size 10000 --size_incr 1000 --n_perms 100 --n_keys 10000 --generator potential --order unsorted --method auto --output experimentos/potential_unsorted_auto.dat
	./exercise3 --min-size 1000 --max-size 10000 --size_incr 1000 --n_perms 100 --n_keys 10000 --generator gaussian --order sorted --method linear --output experimentos/gaussian_sorted_linear.dat
	./exercise3 --min-size 1000 --max-size 10000 --size_incr 1000 --n_perms 100 --n_keys 10000 --generator gaussian --order sorted --method binary --output experimentos/gaussian_sorted_binary.dat
	./exercise3 --min-size 1000 --max-size 10000 --size_incr 1000 --n_perms 100 --n_keys 10000 --generator gaussian --order unsorted --method linear --output experimentos/gaussian_unsorted_linear.dat
	./exercise3 --min-size 1000 --max-size 10000 --size_incr 1000 --n_perms 100 --n_keys 10000 --generator gaussian --order unsorted --method auto --output experimentos/gaussian_unsorted_auto.dat
	gnuplot experimentos/uniform_sorted.gp
	gnuplot experimentos/uniform_unsorted.gp
	gnuplot experimentos/potential_sorted.gp
	gnuplot experimentos/potential_unsorted.gp
	gnuplot experimentos/gaussian_sorted.gp
	gnuplot experimentos/gaussian_unsorted.gp