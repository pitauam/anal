#ESTE ARCHIVO SE UTILIZA PARA INSERTAR LOS DATOS EN LA MEMORIA
import math
import pathlib
from datetime import date

# ==============================================================================
# 1. CONFIGURACIÓN DE FICHEROS (Si no existen, el script los busca automáticamente)
# ==============================================================================
FECHA_ENTREGA = date.today().strftime("%d/%m/%y")

FICHEROS = {
    "uniforme": {
        "bin": "bin_uniforme.txt",
        "lin": "lin_uniforme.txt",
        "auto": "auto_uniforme.txt",
    },
    "potencial": {
        "bin": "bin_potencial.txt",
        "lin": "lin_potencial.txt",
        "auto": "auto_potencial.txt",
    },
}

NUM_FILAS_TABLA = 8  # Número de tamaños N representativos a extraer por tabla


# ==============================================================================
# 2. UTILIDADES DE LECTURA Y DETECCIÓN AUTOMÁTICA
# ==============================================================================
def autodetectar_fichero(distribucion, algoritmo, ruta_por_defecto):
    p = pathlib.Path(ruta_por_defecto)
    if p.exists():
        return p

    candidatos = list(pathlib.Path(".").glob("*.txt")) + list(pathlib.Path(".").glob("*.dat"))
    candidatos = [c for c in candidatos if c.name.upper() != "RESULTADOS.TXT"]

    kw_dist = "unif" if distribucion == "uniforme" else "pot"
    for c in candidatos:
        nombre = c.stem.lower()
        if kw_dist not in nombre:
            continue
        if algoritmo == "bin" and "bin" in nombre:
            return c
        if algoritmo == "auto" and "auto" in nombre:
            return c
        if algoritmo == "lin" and "lin" in nombre and "auto" not in nombre:
            return c
    return p


def leer_fichero(ruta):
    """Lee columnas estándar de times.c: N, n_elems, time, avg_ob, min_ob, max_ob."""
    datos = {}
    if not ruta.exists():
        return datos

    for linea in ruta.read_text(encoding="utf-8", errors="ignore").splitlines():
        linea = linea.strip()
        if not linea or linea.startswith("#"):
            continue
        cols = linea.split()
        if len(cols) >= 4:
            try:
                n = int(float(cols[0]))
                n_reps = int(float(cols[1]))
                tiempo = float(cols[2])
                avg_ob = float(cols[3])
                min_ob = int(float(cols[4])) if len(cols) >= 5 else 0
                max_ob = int(float(cols[5])) if len(cols) >= 6 else 0
                datos[n] = {
                    "reps": n_reps,
                    "time": tiempo,
                    "avg_ob": avg_ob,
                    "min_ob": min_ob,
                    "max_ob": max_ob,
                }
            except ValueError:
                continue
    return datos


# ==============================================================================
# 3. AJUSTE POR MÍNIMOS CUADRADOS (f(n) = a * g(n) + b)
# ==============================================================================
def ajustar_modelo(datos, campo_y, tipo_modelo):
    """Ajusta f(n) = a * ln(n) + b ('log') o f(n) = a * n + b ('lin')."""
    xs, ys = [], []
    for n in sorted(datos):
        if n <= 0:
            continue
        x = math.log(n) if tipo_modelo == "log" else float(n)
        y = datos[n][campo_y]
        xs.append(x)
        ys.append(y)

    m = len(xs)
    if m < 2:
        return None

    xm = sum(xs) / m
    ym = sum(ys) / m
    num = sum((x - xm) * (y - ym) for x, y in zip(xs, ys))
    den = sum((x - xm) ** 2 for x in xs)
    if den == 0:
        return None

    a = num / den
    b = ym - a * xm
    ss_tot = sum((y - ym) ** 2 for y in ys)
    ss_res = sum((y - (a * x + b)) ** 2 for x, y in zip(xs, ys))
    r2 = 1.0 - (ss_res / ss_tot) if ss_tot > 0 else 1.0
    return a, b, r2


# ==============================================================================
# 4. GENERACIÓN DEL INFORME RESULTADOS.txt
# ==============================================================================
def seleccionar_tamanos(tamanos, max_filas):
    if len(tamanos) <= max_filas:
        return tamanos
    indices = [round(i * (len(tamanos) - 1) / (max_filas - 1)) for i in range(max_filas)]
    return sorted(set(tamanos[idx] for idx in indices))


def main():
    lineas = []
    out = lineas.append

    out("==============================================================================")
    out("DATOS EXPERIMENTALES Y PARÁMETROS PARA LA MEMORIA - PRÁCTICA 3")
    out("==============================================================================")
    out(f"Fecha de entrega: {FECHA_ENTREGA}")

    # Imágenes .png disponibles en el directorio
    pngs = sorted(p.name for p in pathlib.Path(".").glob("*.png"))
    out("\n--- 1. ARCHIVOS DE GRÁFICAS (.png) EN LA CARPETA ---")
    if pngs:
        for img in pngs:
            out(f"  - {img}")
    else:
        out("  [No se detectaron archivos .png en la carpeta actual]")

    # Scripts GNUPlot disponibles
    gps = sorted(
        p.name
        for ext in ("*.gp", "*.plt", "*.gnu")
        for p in pathlib.Path(".").glob(ext)
    )
    if gps:
        out("\n--- SCRIPTS GNUPLOT DETECTADOS ---")
        for gp in gps:
            out(f"  - {gp}")

    # Cargar todos los datasets
    datasets = {"uniforme": {}, "potencial": {}}
    rutas_usadas = {"uniforme": {}, "potencial": {}}

    for dist in ("uniforme", "potencial"):
        for alg in ("bin", "lin", "auto"):
            ruta = autodetectar_fichero(dist, alg, FICHEROS[dist][alg])
            rutas_usadas[dist][alg] = ruta
            datasets[dist][alg] = leer_fichero(ruta)

    out("\n--- 2. RESUMEN DE FICHEROS E INTERVALOS DE TAMAÑO N ---")
    for dist in ("uniforme", "potencial"):
        out(f"\n[Distribución {dist.upper()}]")
        for alg, nombre_alg in (("bin", "bin_search"), ("lin", "lin_search"), ("auto", "lin_auto_search")):
            d = datasets[dist][alg]
            ruta = rutas_usadas[dist][alg]
            if not d:
                out(f"  * {nombre_alg:<16}: NO ENCONTRADO ({ruta})")
            else:
                ns = sorted(d)
                paso = ns[1] - ns[0] if len(ns) > 1 else 0
                reps = d[ns[0]]["reps"]
                out(
                    f"  * {nombre_alg:<16}: fichero='{ruta.name}' | "
                    f"N_min={ns[0]}, N_max={ns[-1]}, paso={paso}, "
                    f"puntos={len(ns)}, repeticiones/claves={reps}"
                )

    # Tablas de datos experimentales
    for dist, titulo in (
        ("uniforme", "3. TABLA GENERADOR UNIFORME (uniform_key_generator)"),
        ("potencial", "4. TABLA GENERADOR POTENCIAL (potential_key_generator)"),
    ):
        out(f"\n--- {titulo} ---")
        d_bin = datasets[dist]["bin"]
        d_lin = datasets[dist]["lin"]
        d_auto = datasets[dist]["auto"]
        comunes = sorted(set(d_bin) & set(d_lin) & set(d_auto))

        if not comunes:
            out("  [Faltan ficheros para cruzar los 3 algoritmos en esta distribución]")
            continue

        muestra = seleccionar_tamanos(comunes, NUM_FILAS_TABLA)
        out(
            "N | bin_CPU(s) | bin_OB_med [min,max] | "
            "lin_CPU(s) | lin_OB_med [min,max] | "
            "auto_CPU(s) | auto_OB_med [min,max]"
        )
        for n in muestra:
            b, l, a = d_bin[n], d_lin[n], d_auto[n]
            out(
                f"{n} | {b['time']:.6e} | {b['avg_ob']:.2f} [{b['min_ob']}, {b['max_ob']}] | "
                f"{l['time']:.6e} | {l['avg_ob']:.2f} [{l['min_ob']}, {l['max_ob']}] | "
                f"{a['time']:.6e} | {a['avg_ob']:.2f} [{a['min_ob']}, {a['max_ob']}]"
            )

        # Comparativa numérica rápida en N_max para redactar las cuestiones
        n_max = comunes[-1]
        b_m, l_m, a_m = d_bin[n_max], d_lin[n_max], d_auto[n_max]
        mejora_auto_ob = (
            100.0 * (l_m["avg_ob"] - a_m["avg_ob"]) / l_m["avg_ob"]
            if l_m["avg_ob"] > 0
            else 0.0
        )
        out(
            f"\n  >> Resumen en N_max={n_max} ({dist}): "
            f"bin_OB={b_m['avg_ob']:.2f} ({b_m['time']:.3e}s), "
            f"lin_OB={l_m['avg_ob']:.2f} ({l_m['time']:.3e}s), "
            f"auto_OB={a_m['avg_ob']:.2f} ({a_m['time']:.3e}s) "
            f"[Variación auto vs lin en OB: {mejora_auto_ob:+.2f}%]"
        )

    # Ajustes de curvas
    out("\n--- 5. PARÁMETROS DE AJUSTE DE CURVAS (MÍNIMOS CUADRADOS) ---")
    for dist in ("uniforme", "potencial"):
        out(f"\n[Ajustes - Distribución {dist.upper()}]")
        configs = [
            ("bin", "bin_search", "log", "f(n) = a * ln(n) + b"),
            ("lin", "lin_search", "lin", "f(n) = a * n + b"),
            ("auto", "lin_auto_search", "lin", "f(n) = a * n + b"),
        ]
        for alg, nombre_alg, tipo_mod, formula in configs:
            d = datasets[dist][alg]
            if not d:
                continue
            for campo, etiqueta in (("avg_ob", "OB Media"), ("time", "Tiempo CPU (s)")):
                res = ajustar_modelo(d, campo, tipo_mod)
                if res:
                    a, b, r2 = res
                    out(
                        f"  * {nombre_alg:<16} | {etiqueta:<14} | {formula:<20} | "
                        f"a = {a:.6e}, b = {b:.6e}, R^2 = {r2:.5f}"
                    )

    # Si existe fit.log de GNUPlot, incluir las últimas líneas de parámetros
    fit_log = pathlib.Path("fit.log")
    if fit_log.exists():
        out("\n--- 6. EXTRACTO DE fit.log (GNUPLOT) ---")
        contenido_fit = fit_log.read_text(encoding="utf-8", errors="ignore").splitlines()
        out("\n".join(contenido_fit[-60:]))

    salida = pathlib.Path("RESULTADOS.txt")
    salida.write_text("\n".join(lineas) + "\n", encoding="utf-8")
    print(f"[OK] Archivo '{salida.name}' generado correctamente ({len(lineas)} líneas).")
    print("Abre 'RESULTADOS.txt', copia todo su contenido y pégalo en el siguiente mensaje.")


if __name__ == "__main__":
    main()