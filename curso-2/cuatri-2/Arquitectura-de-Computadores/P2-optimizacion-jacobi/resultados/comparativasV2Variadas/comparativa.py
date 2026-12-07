import pandas as pd
import matplotlib.pyplot as plt
import glob
import os

# --- CONFIGURACIÓN ---
COLUMNAS = ['version', 'n', 'iteraciones', 'norm2', 'ciclos']

print("🔍 Buscando archivos CSV en la carpeta actual...")
# Obtenemos todos los archivos .csv
archivos = sorted(glob.glob("*.csv"))

if not archivos:
    print("❌ No se encontraron archivos .csv")
    exit()

datos_stats = {}
nombres_ordenados = []

# 1. PRIMER PASO: Leer TODOS los archivos y guardarlos en un diccionario
for arch in archivos:
    nombre = os.path.basename(arch)
    try:
        df = pd.read_csv(arch, sep=',', engine='python', header=0, names=COLUMNAS)
        
        # Limpieza de datos
        df['n'] = pd.to_numeric(df['n'], errors='coerce')
        df['ciclos'] = pd.to_numeric(df['ciclos'], errors='coerce')
        df = df.dropna(subset=['n', 'ciclos'])

        # Calculamos la mediana de ciclos para cada N
        df_res = df.groupby('n')['ciclos'].agg(['median', 'std']).reset_index()
        df_res = df_res.sort_values('n')
        
        datos_stats[nombre] = df_res
        nombres_ordenados.append(nombre)
        print(f"✅ Cargado: {nombre}")
    except Exception as e:
        print(f"⚠️ Error al leer {nombre}: {e}")

if len(datos_stats) < 2:
    print("❌ Se necesitan al menos 2 archivos (Base + Optimizado) para calcular Speedup.")
    exit()

# 2. SEGUNDO PASO: Definir la base (el primer archivo por orden alfabético)
# Asegúrate de que tu archivo base se llame algo como "v1_base.csv" para que sea el primero
base_name = nombres_ordenados[0]
df_base = datos_stats[base_name]

print(f"\n🚀 Calculando Speedups globales respecto a la BASE: {base_name}")

plt.figure(figsize=(10, 6))

# Iteramos por todos los archivos EXCEPTO el base para graficarlos
for nombre in nombres_ordenados[1:]:
    df_actual = datos_stats[nombre]
    
    # Cruzamos datos con la base por el valor de 'n'
    merged = pd.merge(df_base, df_actual, on='n', suffixes=('_base', '_actual'))
    
    # Cálculo de Speedup
    merged['speedup'] = merged['median_base'] / merged['median_actual']
    
    # Cálculo de error (opcional, para las barras de error)
    merged['error_speedup'] = (merged['std_actual'] / merged['median_actual']) * merged['speedup']

    # Añadimos la línea de esta versión a la gráfica
    plt.errorbar(
        merged['n'], 
        merged['speedup'], 
        yerr=merged['error_speedup'],
        marker='o', 
        linestyle='-', 
        capsize=5,
        label=f"{nombre} vs {base_name}"
    )
    
    print(f"📊 Procesado: {nombre}")

# --- FORMATO FINAL (Sin título, ejes grandes) ---
plt.xlabel('Tamaño de matriz (n)', fontsize=14)
plt.ylabel('Factor de aceleración (Speedup)', fontsize=14)
plt.xticks(fontsize=12)
plt.yticks(fontsize=12)

# Línea de referencia en 1.0 (velocidad de la base)
plt.axhline(y=1.0, color='r', linestyle='--', alpha=0.5, label='Base (Referencia)')

plt.grid(True, linestyle=':', alpha=0.6)
plt.legend(fontsize=11, loc='best')

plt.tight_layout()
plt.savefig('comparativa_global_speedup.png')
print(f"\n📸 ¡Éxito! Gráfica generada: 'comparativa_global_speedup.png' con {len(nombres_ordenados)-1} comparaciones.")
