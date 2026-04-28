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
En este caso, destaca un mayor número de evaluaciones para la búsqueda local, debido al mayor tamaño del problema .