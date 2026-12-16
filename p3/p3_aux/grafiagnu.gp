set terminal pngcairo size 1100,650 noenhanced font 'Arial,11'
set grid
set key left top box
set xrange [900:5100]
set yrange [0:*]
set xlabel 'Tamaño de la permutacion (N)'

# Grafica 1: Tiempos de CPU
set output 'Grafica_tiempos.png'
set title 'Introsort vs QuickSort: Tiempo medio de CPU (1000 permutaciones)'
set ylabel 'Tiempo medio de CPU (segundos)'
plot 'introsort.log'      using 1:2 with linespoints pt 7 lw 2 lc rgb '#D55E00' title 'Introsort (introsort1)', \
     'quicksort.log'      using 1:2 with linespoints pt 9 lw 2 lc rgb '#009E73' title 'QuickSort original (mediana de 3)', \
     'quicksort_rand.log' using 1:2 with linespoints pt 5 lw 2 lc rgb '#0072B2' title 'QuickSort (pivote aleatorio)'

# Grafica 2: Operaciones Basicas medias (OB)
set output 'Grafica_OB.png'
set title 'Introsort vs QuickSort: Operaciones Basicas medias (1000 permutaciones)'
set ylabel 'Numero medio de Operaciones Basicas (OB)'
plot 'introsort.log'      using 1:3 with linespoints pt 7 lw 2 lc rgb '#D55E00' title 'Introsort (introsort1)', \
     'quicksort.log'      using 1:3 with linespoints pt 9 lw 2 lc rgb '#009E73' title 'QuickSort original (mediana de 3)', \
     'quicksort_rand.log' using 1:3 with linespoints pt 5 lw 2 lc rgb '#0072B2' title 'QuickSort (pivote aleatorio)'