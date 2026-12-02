set terminal pngcairo size 1200,800 enhanced font 'Arial,12'
set output 'experimentos/potential_unsorted.png'
set title 'Generador potencial - diccionario no ordenado'
set xlabel 'Tamaño del diccionario'
set ylabel 'Tiempo medio por búsqueda (s)'
set grid
set key outside
a_linear=1e-10; b_linear=0
a_auto=1e-10; b_auto=0
f_linear(x)=a_linear*x+b_linear
f_auto(x)=a_auto*x+b_auto
fit f_linear(x) 'experimentos/potential_unsorted_linear.dat' u 1:2 via a_linear,b_linear
fit f_auto(x) 'experimentos/potential_unsorted_auto.dat' u 1:2 via a_auto,b_auto
plot 'experimentos/potential_unsorted_linear.dat' u 1:2 w lp pt 7 lc rgb '#0072B2' t 'Lineal', f_linear(x) lc rgb '#0072B2' dt 2 t 'Ajuste lineal', 'experimentos/potential_unsorted_auto.dat' u 1:2 w lp pt 9 lc rgb '#009E73' t 'Autoorganizada', f_auto(x) lc rgb '#009E73' dt 2 t 'Ajuste lineal'
