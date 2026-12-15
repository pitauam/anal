set terminal pngcairo size 1100,650 enhanced font 'Arial,11'
set output 'Gráfica ejercicio 2.png'

set title 'QuickSort (mediana de tres): Tiempo medio de CPU segun distribucion de entrada'
set xlabel 'Tamaño del vector (N)'
set ylabel 'Tiempo medio de CPU (segundos)'
set grid
set key left top box
set xrange [800:5200]
set yrange [0:*]

plot 'Qsperm.log' using 1:2 with linespoints pt 7 lw 2 lc rgb '#0072B2' title 'QuickSort - Permutacion (generate\_perm)', \
     'Qsun.log'   using 1:2 with linespoints pt 5 lw 2 lc rgb '#009E73' title 'QuickSort - Uniforme (generate\_uniform)', \
     'Qspo.log'   using 1:2 with linespoints pt 9 lw 2 lc rgb '#D55E00' title 'QuickSort - Potencial (generate\_potential)'