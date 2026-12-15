set terminal pngcairo size 1100,650 enhanced font 'Arial,11'
set output 'Gráfica ejercicio 3.png'

set title 'QuickSort con distribucion potencial: Ajuste cuadratico vs log-lineal'
set xlabel 'Tamaño del vector (N)'
set ylabel 'Tiempo medio de CPU (segundos)'
set grid
set key left top box
set xrange [800:5200]
set yrange [0:*]

set fit logfile 'fit.log'

# Modelo cuadratico: f(x) = a*x^2 + b*x + c
f(x) = a*x*x + b*x + c
a = 1e-9; b = 1e-7; c = 1e-5
fit f(x) 'Qspo.log' using 1:2 via a, b, c

# Modelo log-lineal: g(x) = d*x*log(x) + g
g(x) = d*x*log(x) + g
d = 1e-7; g = -1e-3
fit g(x) 'Qspo.log' using 1:2 via d, g

plot 'Qspo.log' using 1:2 with points pt 7 ps 1.5 lc rgb '#D55E00' title 'Datos empiricos (Qspo.log)', \
     f(x) with lines lw 2 lc rgb '#009E73' title sprintf('Ajuste cuadratico: %.2e x^2 %+.2e x %+.2e', a, b, c), \
     g(x) with lines lw 2 dt 2 lc rgb '#0072B2' title sprintf('Ajuste log-lineal: %.2e x ln(x) %+.2e', d, g)