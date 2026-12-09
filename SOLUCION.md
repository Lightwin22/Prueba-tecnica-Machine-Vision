# Prueba tecnica de segmentación de imágenes 

## 1. El proyecto:
El objetivo de este proyecto es desarrollar un sistema de visión artificial capaz de detectar y segmentar material incandescente presente en imágenes industriales en donde se pueden observar fases del sangrado de cobre 


Se seleccionaron cuatro imágenes de cada video para evaluar el comportamiento del algoritmo en ambas secuencias.

## 2. Estructura del proyecto
El proyecto se organiza en módulos independientes para facilitar el mantenimiento, las pruebas y la reutilización del código.
Módulo

ImageLoader: Carga recursiva y validación de imágenes.

Preprocessor: Normalización, conversión de color y filtrado.

Segmenter: Detección del material mediante HSV y filtrado geométrico.

main.cpp: Coordinación del flujo de procesamiento.

Métricas: Cálculo y almacenamiento de resultados en CSV.

Estructura:
Prueba-tecnica-Machine-Vision/
│
├── data/
│   └── images/
│       ├── Video 1/
│       └── Video 2/
│
├── include/
│   ├── ImageLoader.hpp
│   ├── Preprocessor.hpp
│   └── Segmenter.hpp
│
├── src/
│   ├── main.cpp
│   ├── ImageLoader.cpp
│   ├── Preprocessor.cpp
│   └── Segmenter.cpp
│
├── output/
│   ├── masks/
│   ├── overlays/
│   ├── preprocessing/
│   └── metrics.csv
│
├── CMakeLists.txt
├── .gitignore
├── SOLUCION.md
└── run.ps1

## 3. Carga y validación del dataset completo
El módulo ImageLoader recorre recursivamente el directorio data/images/, incluyendo sus subcarpetas. Se utiliza OpenCV para cargar las imágenes y comprobar que sean legibles, registrando sus dimensiones, cantidad de canales y profundidad de bits.

Se procesaron correctamente 28 imágenes:

Video 1: 14 imágenes.

Video 2: 14 imágenes.

Resolución Video 1: 1080 × 1920.

Resolución Video 2: 2160 × 3840.

Formato: PNG.

Canales: 3.

Profundidad: 8 bits sin signo.

Las imágenes originales y los documentos proporcionados por RS2M no fueron modificados.

![alt text](image.png)
## 4. Preprocesamiento de las imágenes

Se implementó el módulo Preprocessor, con las siguientes operaciones:

4.1. Normalización de imagen: Se normalizan las imágenes a formato BGR de 8 bits. Se contemplan imágenes de uno, tres o cuatro canales y profundidades compatibles de 8 o 16 bits.

4.2. Filtro de mediana: Se aplica un filtro de mediana con kernel 3 × 3 para reducir ruido impulsivo conservando, en lo posible, los bordes del material.

4.3. Conversión HSV: Se transforma la imagen filtrada desde BGR al espacio HSV, permitiendo separar tonalidad, saturación y luminosidad.

La elección de HSV facilita la identificación de las tonalidades rojizas y anaranjadas características del material incandescente.

Se guardan imágenes originales, filtradas y canales de intensidad para disponer de evidencia visual del preprocesamiento.

## 5. Estrategia de la segmentación

Se implementó una segmentación basada en umbralización HSV, complementada con operaciones morfológicas y análisis de componentes conectados.

### 5.1 Espacio de color HSV:
 Se utilizan dos rangos para identificar tonalidades rojas y anaranjadas: 
 Canal

Rango: Hue principal
0–35

Hue secundario: 170–179

Saturación mínima: 70

Valor mínimo: 140
Se combinan ambas máscaras binarias para contemplar la continuidad del color rojo en el espacio HSV
### 5.2 Rangos de detección
Se limita el análisis horizontal al intervalo comprendido entre el 36 % y el 47 % del ancho de la imagen. Esta decisión se basa en la ubicación observada del material incandescente en las imágenes proporcionadas. La ROI reduce la detección de elementos secundarios presentes en la estructura industrial.

### 5.3 Región de interés (ROI)
Se aplican dos operaciones:

Apertura: kernel elíptico de 3 × 3 para eliminar pequeñas regiones de ruido.

Cierre: kernel rectangular de 3 píxeles de ancho y altura adaptable a la resolución para unir discontinuidades verticales.
### 5.4 Operaciones morfológicas
Cada componente se evalúa mediante los siguientes criterios:

Área mínima: 100 píxeles

Altura mínima: 20 % de la imagen

Ancho máximo: 7 % de la imagen

Relación alto/ancho: ≥ 4

Centro horizontal: Entre 36 % y 47 % del ancho

Estos criterios permiten priorizar regiones alargadas y verticales compatibles con la geometría del objeto de interés.



## 6. Resultados experimentales
Se procesaron ocho imágenes seleccionadas, cuatro de cada video.

Imágenes cargadas y validadas: 28.

Imágenes segmentadas: 8.

Imágenes procesadas de Video 1: 4/4.

Imágenes procesadas de Video 2: 4/4.

Componentes seleccionados: 1 por imagen.

Los resultados individuales se almacenan en output/metrics.csv.

Las máscaras binarias y superposiciones se almacenan en:

output/masks/: máscaras de segmentación.

output/overlays/: superposiciones de la segmentación sobre las imágenes originales.

output/preprocessing/: evidencia del preprocesamiento.

Los parámetros utilizados se encuentran definidos explícitamente en la implementación del módulo Segmenter y en las llamadas realizadas desde main.cpp.

Actualmente no se implementó un archivo externo  JSON. Por lo tanto, la modificación de los parámetros requiere actualizar el código y recompilar.


## 7. Limitaciones y posibles mejoras
Como mejora, se propone incorporar un archivo de configuración externo que permita modificar los umbrales HSV, dimensiones de kernels, ROI y criterios geométricos sin alterar el código fuente. La configuración de parámetros todavía no está externalizada.Los umbrales HSV pueden requerir ajustes ante variaciones de iluminación y temperatura. Y en cuanto a limitacion el tiempo 

## Declaración de herramientas de asistencia

Se utilizó ChatGPT como herramienta de asistencia para orientación técnica revisión de código debido al tiempo para solucion de errores apoyo en la documentación para ordenarla bien .md
