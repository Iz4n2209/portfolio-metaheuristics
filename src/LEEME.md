# LEEME - Descripción de ficheros del proyecto

En este directorio se incluye el código fuente del proyecto junto con los distintos módulos que implementan tanto el problema como los algoritmos utilizados.

---

## Cabeceras (.h)

### `portfolioproblem.h`
Contiene la definición de la clase `PortfolioProblem`, que representa el problema del portfolio.  
Hereda de `Problem<double>` e incluye parámetros como el número de empresas, el rango de pesos permitido `[lo, hi]` y el parámetro `lambda` que controla el riesgo.  
También declara los métodos necesarios para evaluar, validar y reparar soluciones.

### `greedy.h`
Define la clase `GreedySearch`, un algoritmo constructivo que hereda de `MH<double>`.  
Su objetivo es generar una solución siguiendo un criterio heurístico.

### `localsearch.h`
Declara la clase plantilla `LocalSearch<tDomain>`, que implementa una búsqueda local.  
El vecindario se basa en transferencias de peso entre pares de activos, utilizando un ratio (`RATIO = 0.4`).

### `randomsearch.h`
Define (en el propio fichero) la clase plantilla `RandomSearch<tDomain>`.  
Este algoritmo genera soluciones aleatorias y se queda con la mejor encontrada tras alcanzar el número máximo de evaluaciones.

### `es.h`
Define la clase `ES`, que implementa el algoritmo de Enfriamiento Simulado.  
Hereda de `MH<double>` e incluye los parámetros de temperatura inicial y final, así como los límites del bucle interno (`max_vecinos`, `max_exitos`).  
Declara además el método `optimizeFrom()`, que permite iniciar la búsqueda desde una solución y fitness ya conocidos.

### `bmb.h`
Define la clase `BMB`, que implementa la Búsqueda Multiarranque Básica.  
Hereda de `MH<double>` y contiene una instancia interna de `LocalSearch` junto con el número de iteraciones a realizar.

### `ils.h`
Define la clase abstracta `ILS`, base común para las variantes de Búsqueda Local Reiterada.  
Hereda de `MH<double>` e incluye el operador de mutación (`mutate()`) y declara como método virtual puro el algoritmo de búsqueda local a emplear, que cada subclase debe implementar.

### `ilsbl.h`
Define la clase `ILS_BL`, especialización de `ILS` que emplea la Búsqueda Local clásica como algoritmo de búsqueda en cada iteración.  
Contiene una instancia interna de `LocalSearch`.

### `ilses.h`
Define la clase `ILS_ES`, especialización de `ILS` que emplea el Enfriamiento Simulado como algoritmo de búsqueda en cada iteración.  
Contiene una instancia interna de `ES`.

---

## Implementaciones (.cpp)

### `portfolioproblem.cpp`
Implementa la clase `PortfolioProblem`.  
Incluye la lectura de datos desde un fichero CSV, el cálculo de medias, la matriz de covarianzas y las rentabilidades.  

También contiene:
- La función de fitness
- Generación de soluciones aleatorias
- Métodos de validación y reparación de soluciones

### `greedy.cpp`
Implementación del método `optimize()` de `GreedySearch`.  
Construye una solución utilizando el método greedy y la devuelve tras evaluarla una única vez.

### `localsearch.cpp`
Implementación de la búsqueda local.  
Genera todos los pares posibles de activos `(i, j)` con `i != j`, los recorre en orden aleatorio y aplica el primer cambio que mejora la solución.

### `es.cpp`
Implementación del algoritmo de Enfriamiento Simulado.  
Calcula la temperatura inicial en función del coste de la solución de partida y aplica el esquema de enfriamiento de Cauchy modificado.  
El bucle interno genera vecinos aleatorios y los acepta según el criterio de Boltzmann, enfriando la temperatura cuando se alcanza `max_vecinos` o `max_exitos`.

### `bmb.cpp`
Implementación de la Búsqueda Multiarranque Básica.  
En cada iteración genera una solución aleatoria y aplica la búsqueda local sobre ella, repartiendo el presupuesto de evaluaciones equitativamente entre todas las iteraciones. Devuelve la mejor solución encontrada en todo el proceso.

### `ils.cpp`
Implementación de la lógica común de la ILS, compartida por `ILS_BL` e `ILS_ES`.  
Incluye el operador de mutación (`mutate()`), que redistribuye aleatoriamente los valores de un 20% de las posiciones de la solución, y el bucle principal que alterna mutación y búsqueda local sobre la mejor solución encontrada.

### `ilsbl.cpp`
Implementación de `ILS_BL`.  
Especifica el método virtual de búsqueda local delegando en una instancia de `LocalSearch`.

### `ilses.cpp`
Implementación de `ILS_ES`.  
Especifica el método virtual de búsqueda local delegando en una instancia de `ES`.

---

## Programa principal

### `main.cpp`
Es el programa principal.

Se encarga de:
- Leer los parámetros desde un fichero de configuración
- Crear las instancias del problema
- Ejecutar cada algoritmo 50 veces con distintas semillas

Finalmente:
- Muestra por pantalla estadísticas como fitness medio, beneficio, evaluaciones y tiempo
- Guarda los resultados en `resultados_boxplot.csv` para su posterior procesamiento 

---

## Ficheros de configuración

### `params_ibex_35.txt`
Fichero de parámetros para trabajar con datos del IBEX 35.  
Define las rutas a los datos de entrenamiento (2015–2024) y test (2025), junto con los límites de pesos (`lo`, `hi`), la semilla inicial y el número de evaluaciones para cada algoritmo.

### `params_syp_100.txt`
Configuración equivalente para el conjunto S&P 100.  
Incluye los mismos parámetros que el anterior, adaptados a este conjunto de datos.

### `params_syp_500.txt`
Configuración para el conjunto S&P 500.  
En este caso, destaca un mayor número de evaluaciones para la búsqueda local, debido al mayor tamaño del problema.