# ==============================================================================
# SCRIPT GNUPLOT - EJERCICIO 2 (COMPARATIVA DE CURVAS EMPIRICAS)
# Como ejecutar en terminal: gnuplot grafica_ejercicio2.gp
# ==============================================================================

# 1. FORMATO Y FICHERO DE SALIDA
# pngcairo genera una imagen PNG de alta calidad de 1100x650 pixeles
set terminal pngcairo size 1100,650 enhanced font 'Arial,11'
# Nombre del archivo de imagen que se creara en esta misma carpeta
set output 'Gráfica ejercicio 2.png'

# 2. TITULO Y ETIQUETAS DE LOS EJES
set title 'QuickSort (mediana de tres): Tiempo medio de CPU segun distribucion de entrada'
set xlabel 'Tamaño del vector (N)'
set ylabel 'Tiempo medio de CPU (segundos)'

# 3. REJILLA, LEYENDA Y RANGOS DE LOS EJES
set grid                 # Activa la cuadricula de fondo para leer mejor los valores
set key left top box     # Coloca el recuadro de la leyenda arriba a la izquierda (usar 'right top' si tapa la curva)
set xrange [800:5200]    # Fija el rango del eje X. OJO: si el examen cambia num_min/num_max, cambiar a [*:*]
set yrange [0:*]         # Fija el eje Y desde 0 hasta el maximo automatico (*)

# 4. DIBUJO DE LAS CURVAS (PLOT)
# Significado de columnas en los .log:
#   Columna 1 ($1) = Tamaño N
#   Columna 2 ($2) = Tiempo medio de CPU (s)
#   Columna 3 ($3) = Media de Operaciones Basicas (Average OB)
#   Columna 4 ($4) = Maximo de Operaciones Basicas (Max OB)
#   Columna 5 ($5) = Minimo de Operaciones Basicas (Min OB)
#
# Opciones de estilo:
#   using 1:2        -> Eje X = col 1 (N), Eje Y = col 2 (Tiempo)
#   with linespoints -> Dibuja los puntos unidos por segmentos (abreviatura: w lp)
#   pt 7             -> Tipo de punto (7=circulo relleno, 5=cuadrado, 9=triangulo)
#   lw 2             -> Grosor de linea (line width)
#   lc rgb '#...'    -> Color de la linea en hexadecimal
#   \                -> Permite continuar el comando plot en la linea siguiente (NO meter comentarios # en medio)

plot 'Qsperm.log' using 1:2 with linespoints pt 7 lw 2 lc rgb '#0072B2' title 'QuickSort - Permutacion (generate\_perm)', \
     'Qsun.log'   using 1:2 with linespoints pt 5 lw 2 lc rgb '#009E73' title 'QuickSort - Uniforme (generate\_uniform)', \
     'Qspo.log'   using 1:2 with linespoints pt 9 lw 2 lc rgb '#D55E00' title 'QuickSort - Potencial (generate\_potential)'


# ==============================================================================
# OTRAS POSIBILIDADES DE GRAFICAS (DESCOMENTAR QUITANDO '#' SI TE LO PIDEN)
# ==============================================================================

# --- OPCION A: Rango X automatico (si cambian -num_min y -num_max en el examen) ---
# set xrange [*:*]

# --- OPCION B: Graficar Operaciones Basicas medias (columna 3) en vez de Tiempo ---
# set ylabel 'Operaciones Basicas medias (OB)'
# plot 'Qsperm.log' using 1:3 with linespoints pt 7 lw 2 lc rgb '#0072B2' title 'Permutacion (OB)', \
#      'Qsun.log'   using 1:3 with linespoints pt 5 lw 2 lc rgb '#009E73' title 'Uniforme (OB)', \
#      'Qspo.log'   using 1:3 with linespoints pt 9 lw 2 lc rgb '#D55E00' title 'Potencial (OB)'

# --- OPCION C: Graficar OB Media, Maxima y Minima de un SOLO fichero .log ---
# (Muy tipico cuando piden "todas las OBs en una grafica")
# set ylabel 'Operaciones Basicas (OB)'
# plot 'Qspo.log' using 1:3 with linespoints pt 7 lw 2 lc rgb '#0072B2' title 'OB Media', \
#      'Qspo.log' using 1:4 with linespoints pt 5 lw 2 lc rgb '#D55E00' title 'OB Maxima', \
#      'Qspo.log' using 1:5 with linespoints pt 9 lw 2 lc rgb '#009E73' title 'OB Minima'

# --- OPCION D: Histograma de frecuencias (2 columnas: Valor y Frecuencia) ---
# set style fill solid 0.7
# plot 'Datos.txt' using 1:2 with boxes lc rgb '#0072B2' title 'Frecuencia'