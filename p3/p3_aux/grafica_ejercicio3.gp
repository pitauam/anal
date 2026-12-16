# ==============================================================================
# SCRIPT GNUPLOT - EJERCICIO 3 (AJUSTE DE CURVAS TEORICAS CON FIT)
# Como ejecutar en terminal: gnuplot grafica_ejercicio3.gp
# ==============================================================================

# 1. FORMATO, SALIDA Y EJES
set terminal pngcairo size 1100,650 enhanced font 'Arial,11'
set output 'Gráfica ejercicio 3.png'

set title 'QuickSort con distribucion potencial: Ajuste cuadratico vs log-lineal'
set xlabel 'Tamaño del vector (N)'
set ylabel 'Tiempo medio de CPU (segundos)'
set grid
set key left top box
set xrange [800:5200]    # Cambiar a [*:*] si cambian los tamanos del experimento
set yrange [0:*]

# 2. FICHERO DE LOG PARA LOS RESULTADOS NUMERICOS DEL FIT
# Gnuplot guardara aqui los coeficientes calculados y el error (WSSR / FIT_STDFIT)
set fit logfile 'fit.log'

# 3. DEFINICION Y AJUSTE DE MODELOS TEORICOS
# Pasos para cualquier ajuste en Gnuplot:
#   Paso 1: Definir la funcion matematica (ej: f(x) = a*x**2 + b*x + c)
#   Paso 2: Dar valores iniciales pequenos a los parametros para ayudar a converger
#   Paso 3: Ejecutar 'fit funcion(x) "fichero.log" using 1:2 via param1, param2, ...'

# --- Modelo 1: Cuadratico -> Theta(N^2) ---
f(x) = a*x**2 + b*x + c
a = 1e-9; b = 1e-7; c = 1e-5
fit f(x) 'Qspo.log' using 1:2 via a, b, c

# --- Modelo 2: Log-lineal -> Theta(N log N) ---
# Nota: en Gnuplot log(x) es el logaritmo neperiano ln(x)
g(x) = d*x*log(x) + e
d = 1e-7; e = -1e-3
fit g(x) 'Qspo.log' using 1:2 via d, e

# 4. REPRESENTACION GRAFICA DE DATOS + CURVAS AJUSTADAS
#   with points -> Dibuja solo los puntos empiricos (sin unir) para ver si la curva pasa por encima
#   dt 2        -> Linea discontinua (dash type 2) para distinguir el segundo ajuste
#   sprintf(...) -> Inserta automaticamente en la leyenda los valores calculados por fit
plot 'Qspo.log' using 1:2 with points pt 7 ps 1.5 lc rgb '#D55E00' title 'Datos empiricos (Qspo.log)', \
     f(x) with lines lw 2 lc rgb '#009E73' title sprintf('Ajuste cuadratico: %.2e x^2 %+.2e x %+.2e', a, b, c), \
     g(x) with lines lw 2 dt 2 lc rgb '#0072B2' title sprintf('Ajuste log-lineal: %.2e x ln(x) %+.2e', d, e)


# ==============================================================================
# PLANTILLAS DE OTROS AJUSTES (DESCOMENTAR SI CAMBIAN LA COMPLEJIDAD DEL EXAMEN)
# ==============================================================================

# --- PLANTILLA 1: Ajuste Lineal -> Theta(N) (ej. busqueda lineal) ---
# h(x) = m*x + n
# m = 1e-7; n = 1e-5
# fit h(x) 'Qspo.log' using 1:2 via m, n

# --- PLANTILLA 2: Ajuste Logaritmico -> Theta(log N) (ej. busqueda binaria) ---
# k(x) = p*log(x) + q
# p = 1e-6; q = 1e-5
# fit k(x) 'Qspo.log' using 1:2 via p, q

# --- PLANTILLA 3: Ajuste Cubico -> Theta(N^3) ---
# cub(x) = a3*x**3 + b3*x**2 + c3*x + d3
# a3 = 1e-12; b3 = 1e-9; c3 = 1e-7; d3 = 1e-5
# fit cub(x) 'Qspo.log' using 1:2 via a3, b3, c3, d3

# --- PLANTILLA 4: Ajuste Exponencial -> Theta(2^N) ---
# ex(x) = a_exp * (2**x) + b_exp
# a_exp = 1e-9; b_exp = 1e-5
# fit ex(x) 'Qspo.log' using 1:2 via a_exp, b_exp

# --- PLANTILLA 5: Ajustar sobre Operaciones Basicas (col 3) en vez de Tiempo (col 2) ---
# fit f(x) 'Qspo.log' using 1:3 via a, b, c


# ==============================================================================
# DETALLES IMPORTANTES Y QUE MIRAR PARA RESPONDER A LA TEORIA
# ==============================================================================
#
# 1. TRAMPAS DE SINTAXIS EN GNUPLOT (EVITAR ERRORES EN EL EXAMEN):
#    - Potencias: Usa SIEMPRE x**2 o x*x. NUNCA uses x^2 (en Gnuplot '^' es XOR bit a bit).
#    - Logaritmos: log(x) es ln(x). Si necesitas logaritmo en base 2, escribe: log(x)/log(2).
#    - Comillas: Si usas sprintf con %+.2e usa comillas simples '...' en el title.
#    - Si un fit da "Singular matrix" o no converge: cambia los valores iniciales (ej. a = 1e-8)
#      o quita el termino independiente (+ c) si los datos pasan por (0,0).
#
# 2. QUE MIRAR EN 'fit.log' PARA JUSTIFICAR QUE MODELO AJUSTA MEJOR:
#    - Abre 'fit.log' y ve al final de cada bloque de ajuste.
#    - Mira 'WSSR' (Weighted Sum of Squares of Residuals) o 'FIT_STDFIT' (desviacion estandar
#      de los residuos): el modelo ganador es el que tiene el valor MAS PEQUENO (normalmente
#      varios ordenes de magnitud menor que el otro).
#    - Mira el error porcentual de los parametros ('+/- ... (X%)'): en el ajuste bueno el error
#      relativo del termino dominante (ej. 'a' en a*x^2) es muy bajo (< 5%), mientras que en el
#      malo suele dispararse.
#    - Visualmente en la PNG: la curva ganadora pasa por encima de los puntos en todo el rango,
#      mientras que la curva falsa (ej. N log N) se queda por debajo al final (subestima N grandes).
#
# 3. RESPUESTA TEORICA LISTA PARA EL EXAMEN DE QUICKSORT (EJERCICIOS 2 Y 3):
#    - Que pasa en Ej. 2: Con generate_perm (sin repetidos) y generate_uniform (claves uniformes
#      en [0, N]), las claves se reparten equilibradamente a ambos lados del pivote elegido por
#      mediana de tres, manteniendo el coste medio teorico Theta(N log N). En cambio, con
#      generate_potential el tiempo se dispara parabolica/cuadraticamente al crecer N.
#    - Por que ocurre: La formula 0.5 + N / (1 + N * r) concentra una gran cantidad de claves
#      pequenas repetidas (mayoritariamente 0). Aunque se use mediana de tres, el pivote elegido
#      casi siempre vale 0. Como partition usa comparacion estricta (array[i] < piv_val), todos
#      los elementos iguales a 0 quedan a un mismo lado del pivote, degenerando las llamadas
#      recursivas en subvectores de tamano 0 y N - 1: el caso peor de QuickSort, Theta(N^2).
#    - Que concluye Ej. 3: Al comparar el ajuste cuadratico f(x) = a*x^2 + b*x + c frente al
#      log-lineal g(x) = d*x*ln(x) + e sobre Qspo.log, el ajuste cuadratico presenta un WSSR /
#      FIT_STDFIT muy inferior y se superpone a los datos empiricos, demostrando empiricamente
#      que QuickSort con mediana de tres tiene complejidad cuadratica Theta(N^2) ante alta
#      concentracion de claves repetidas.