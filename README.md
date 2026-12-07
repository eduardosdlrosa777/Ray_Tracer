# Proyecto Final: Ray Tracer en C++17

**Materia:** Modelado y Programación 
**Profesora:** Karla Adriana Esquivel Guzmán  
**Ayudantes:** Ossiel Aguilar Espindola, Enoc Pineda Aguirre  

## Integrantes del Equipo
* Arteaga Sánchez Danhe Mahetsi.
* Martínez Reyes Víctor.
* Sánchez de la Rosa Eduardo.
* Sánchez Segura Luis Yamil Antonio.
* Sosa Aranda Miguel.

---

## Lenguaje y Arquitectura del Proyecto
* **Lenguaje:** C++17 (biblioteca estándar: `<thread>`, `<vector>`, `<cmath>`, `<fstream>`, `<chrono>`, entre otras; más `nlohmann/json.hpp` para el parseo de la escena).
* **Estructura de directorios:**
  * `main.cpp`: Punto de entrada, lectura de argumentos CLI (`--trabajadores N`), medición de tiempos y manejo de excepciones.
  * `src/Vector_Rays/`: Operaciones vectoriales (`Vector`) y generación/evaluación de rayos (`Rayo`).
  * `src/geometry/`: Primitivas geométricas (`Sphere`, `Plane`) e intersecciones (`HitRecord`, `Hittable`).
  * `src/lighting/`: Modelo de iluminación de Lambert + luz ambiental (`Lighting`), cálculo de sombras (`Shadow`) y manejo de color RGB (`Color`).
  * `src/Camera/`: Cámara perspectiva (`Camera`), renderizado paralelo por hilos (`Renderer`) y exportación a formato PPM (`ImageWriter`).
  * `src/SceneAndReedingJson/`: Lectura, validación y configuración de escenas desde JSON (`SceneLoader`, `Scene`, `CameraConfig`, `ImageConfig`).
  * `test/`: Pruebas unitarias de vectores, rayos, geometría, iluminación y carga de escenas.
  * `json/`: Escenas de ejemplo (`.json`) junto con sus imágenes renderizadas (`.ppm`).

---

## Compilación y Ejecución

### 1. Compilar el Ray Tracer
Desde la carpeta raíz del repositorio, ejecutar:

```bash
g++ -std=c++17 -O2 -pthread main.cpp src/Vector_Rays/Vector.cpp src/Vector_Rays/Rayo.cpp src/geometry/Sphere.cpp src/geometry/Plane.cpp src/lighting/Lighting.cpp src/lighting/Color.cpp src/lighting/Shadow.cpp src/SceneAndReedingJson/CameraConfig.cpp src/SceneAndReedingJson/ImageConfig.cpp src/SceneAndReedingJson/Scene.cpp src/SceneAndReedingJson/SceneLoader.cpp src/Camera/Camera.cpp src/Camera/Renderer.cpp src/Camera/ImageWriter.cpp -o raytracer.exe
```

### 2. Ejecutar el Programa
Desde la carpeta raíz del repositorio, ejecutar:

```bash
./raytracer.exe <escena.json> <salida.ppm> --trabajadores <N>
```

En nuestro caso, con nuestras escenas de ejemplo:

```bash
./raytracer.exe json/escena.json json/render_1.ppm --trabajadores 4
./raytracer.exe json/escena_benchmark.json json/render_benchmark.ppm --trabajadores 4
./raytracer.exe json/escena_caja.json json/render_caja.ppm --trabajadores 4
```

### 3. Compilar y Ejecutar Pruebas Unitarias
Desde la carpeta raíz del repositorio, compilar y ejecutar las pruebas en `test/`:

```bash
g++ -std=c++17 -O2 -pthread test/*.cpp src/Vector_Rays/Vector.cpp src/Vector_Rays/Rayo.cpp src/geometry/Sphere.cpp src/geometry/Plane.cpp src/lighting/Lighting.cpp src/lighting/Color.cpp src/lighting/Shadow.cpp src/SceneAndReedingJson/CameraConfig.cpp src/SceneAndReedingJson/ImageConfig.cpp src/SceneAndReedingJson/Scene.cpp src/SceneAndReedingJson/SceneLoader.cpp -o tests.exe
./tests.exe
```

## Extras Implementados
* Se implementaron en su totalidad los requerimientos base especificados (sin extras adicionales).

---

## Reporte de Rendimiento — Ray Tracer

### 1. Configuración de la Prueba
* **Escena evaluada:** `json/escena_benchmark.json` (7 objetos: 6 esferas de distintos radios/colores y 1 plano infinito; iluminada por 2 fuentes de luz puntuales).
* **Resolución de salida:** $400 \times 225$ píxeles ($90{,}000$ rayos primarios).
* **Compilación y paralelismo:** Compilado con `g++ -std=c++17 -O2 -pthread`, utilizando `std::thread` para repartir el cálculo por bloques horizontales de filas entre $N$ trabajadores (con $N = 1$ la ejecución es estrictamente secuencial).
* **Metodología:** Se realizaron 3 ejecuciones independientes por cada configuración de trabajadores ($N \in \{1, 2, 4, 8\}$), registrando tanto el **tiempo de renderizado** (cálculo paralelo de píxeles) como el **tiempo total de ejecución** (lectura y validación del JSON, renderizado y escritura del archivo `.ppm` en disco).

---

### 2. Resultados y Speedup Obtenido

A partir de los promedios de las 3 corridas por configuración, se calculó la aceleración (*speedup*) mediante la relación $S(N) = \frac{T(1)}{T(N)}$:

| Trabajadores ($N$) | Render 1 (s) | Render 2 (s) | Render 3 (s) | Promedio Render (s) | Speedup Render ($S_{\text{render}}$) | Promedio Total (s) | Speedup Total ($S_{\text{total}}$) |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| **1** | 0.026510 | 0.026350 | 0.026745 | **0.026535** | **1.00×** | **0.040567** | **1.00×** |
| **2** | 0.014806 | 0.014816 | 0.018000 | **0.015874** | **1.67×** | **0.029943** | **1.35×** |
| **4** | 0.008107 | 0.008032 | 0.008134 | **0.008091** | **3.28×** | **0.023269** | **1.74×** |
| **8** | 0.006607 | 0.006316 | 0.006247 | **0.006390** | **4.15×** | **0.021538** | **1.88×** |

---

### 3. Análisis con la Ley de Amdahl

De acuerdo con la **Ley de Amdahl**, el *speedup* máximo teórico de un programa al repartirse entre $N$ trabajadores está acotado por su fracción estrictamente secuencial ($1 - P$), donde $P$ es la proporción del tiempo de ejecución que puede paralelizarse:

$$S(N) = \frac{1}{(1 - P) + \frac{P}{N}}$$

En la ejecución secuencial ($N = 1$), de los $0.040567\text{ s}$ totales, $0.026535\text{ s}$ ($P \approx 65.4\%$) corresponden al trazado de rayos paralelo, mientras que los $0.014032\text{ s}$ restantes ($1 - P \approx 34.6\%$) corresponden a tareas estrictamente secuenciales: lectura/parseo del archivo JSON, creación y sincronización (`join`) de los hilos y escritura secuencial de los $90{,}000$ píxeles en texto `PPM P3`. Sustituyendo $P = 0.654$ en la fórmula para $N = 8$:

$$S_{\text{teórico}}(8) = \frac{1}{0.346 + \frac{0.654}{8}} \approx 2.34\times$$

El *speedup* obtenido no crece de forma ideal ($S(N) = N$) debido a tres factores principales:

1. **Cuello de botella secuencial (I/O y parseo):** La lectura del archivo JSON y la escritura del archivo `.ppm` en disco toman un tiempo constante ($\sim 14\text{ ms}$) que no disminuye al añadir más trabajadores. Cuando el renderizado baja de $10\text{ ms}$ (con 4 y 8 hilos), la escritura en disco representa más del $60\%$ del tiempo total.
2. **Sobrecarga de gestión de hilos (*overhead*):** Al tratarse de una escena rápida ($26.5\text{ ms}$ en 1 hilo), el costo del sistema operativo por instanciar, planificar y sincronizar 4 u 8 hilos representa una fracción apreciable respecto al trabajo útil por hilo.
3. **Desbalance de carga y arquitectura del procesador:** El reparto estático por bloques horizontales de filas provoca que los hilos asignados a la franja central de la escena (donde se concentran las 6 esferas y los rayos de sombra) realicen más pruebas de intersección que los hilos asignados a las franjas superiores de fondo vacío. Además, al pasar de 4 a 8 trabajadores el escalado se frena debido al límite de núcleos físicos frente a hilos lógicos (*Hyper-Threading*) y la contención de memoria caché.