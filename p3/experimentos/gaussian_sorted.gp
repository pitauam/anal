set terminal pngcairo size 1200,800 enhanced font 'Arial,12'
set output 'experimentos/gaussian_sorted.png'
set title 'Generador gaussiano - diccionario ordenado'
set xlabel 'Tamaño del diccionario'
set ylabel 'Tiempo medio por búsqueda (s)'
set grid
set key outside
a_linear=1e-10; b_linear=0
a_binary=1e-10; b_binary=0
f_linear(x)=a_linear*x+b_linear
f_binary(x)=a_binary*log(x)+b_binary
fit f_linear(x) 'experimentos/gaussian_sorted_linear.dat' u 1:2 via a_linear,b_linear
fit f_binary(x) 'experimentos/gaussian_sorted_binary.dat' u 1:2 via a_binary,b_binary
plot 'experimentos/gaussian_sorted_linear.dat' u 1:2 w lp pt 7 lc rgb '#0072B2' t 'Lineal', f_linear(x) lc rgb '#0072B2' dt 2 t 'Ajuste lineal', 'experimentos/gaussian_sorted_binary.dat' u 1:2 w lp pt 5 lc rgb '#D55E00' t 'Binaria', f_binary(x) lc rgb '#D55E00' dt 2 t 'Ajuste logarítmico'
