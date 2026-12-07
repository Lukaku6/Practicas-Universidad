import pandas as pd
import matplotlib.pyplot as plt
import glob
import os

# --- CONFIGURACIÓN ---
COLUMNAS = ['version', 'n', 'iteraciones', 'norm2', 'ciclos']

print("🔍 Buscando archivos CSV en la carpeta actual...")
archivos = sorted(glob.glob("*.csv"))

if not archivos:
    print("❌ No se encontraron archivos .csv")
    exit()

datos_stats = {}
nombres_ordenados = []

# 1. PRIMER PASO: Leer todos los datos
for arch in archivos:
    nombre = os.path.basename(arch)
    try:
        df = pd.read_csv(arch, sep=',', engine='python', header=0, names=COLUMNAS)
        df['n'] = pd.to_numeric(df['n'], errors='coerce')
        df['ciclos'] = pd.to_numeric(df['ciclos'], errors='coerce')
        df = df.dropna(subset=['n', 'ciclos'])

        df_res = df.groupby('n')['ciclos'].agg(['median', 'std']).reset_index()
        df_res = df_res.sort_values('n')
        
        datos_stats[nombre] = df_res
        nombres_ordenados.append(nombre)
        print(f"✅ Leído: {nombre}")
    except Exception as e:
        print(f"⚠️ Error al leer {nombre}: {e}")

if not datos_stats:
    exit()

# 2. SEGUNDO PASO: Calcular Speedup y Graficar
plt.figure(figsize=(10, 6))

base_name = nombres_ordenados[0]
df_base = datos_stats[base_name]

print(f"\n🚀 Calculando Speedup respecto a: {base_name}")

for nombre in nombres_ordenados:
    df_actual = datos_stats[nombre]
    merged = pd.merge(df_base, df_actual, on='n', suffixes=('_base', '_actual'))
    merged['speedup'] = merged['median_base'] / merged['median_actual']
    merged['error_speedup'] = (merged['std_actual'] / merged['median_actual']) * merged['speedup']

    plt.errorbar(
        merged['n'], 
        merged['speedup'], 
        yerr=merged['error_speedup'],
        marker='o', 
        linestyle='-', 
        capsize=5,
        label=f"Speedup {nombre}"
    )
    
    print(f"\n--- {nombre} ---")
    print(merged[['n', 'speedup']].to_string(index=False))

# --- FORMATO DE LA GRÁFICA (MODIFICADO) ---

# 1. Eliminamos el título (plt.title) para que no aparezca cabecera

# 2. Aumentamos tamaño de letra en ejes
plt.xlabel('Tamaño de matriz (n)', fontsize=20)
plt.ylabel('Factor de aceleración (Speedup)', fontsize=20)

# 3. Aumentamos tamaño de los números de los ejes (ticks)
plt.xticks(fontsize=18)
plt.yticks(fontsize=18)

plt.axhline(y=1.0, color='r', linestyle='--', alpha=0.5, label='Referencia (1.0)')
plt.grid(True, linestyle=':', alpha=0.6)

# 4. Leyenda más grande
plt.legend(fontsize=20, loc='best')

plt.tight_layout()
plt.savefig('grafica_speedup.png')
print("\n📸 Gráfica generada: 'grafica_speedup.png'")
