# Segmentación de material incandescente

## Preparación y ejecución

Dependencias: compilador C++17, CMake >= 3.16 y OpenCV 4 con módulos core, imgproc e imgcodecs. En Ubuntu se pueden instalar con `sudo apt install build-essential cmake libopencv-dev`. Desde la raíz del repositorio:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build && ./build/rs2m_segmenter
```

Se probó con OpenCV 4.6.0. El programa busca PNG de 8 bits y tres canales en `data/images` recursivamente; informa archivos ilegibles o incompatibles y continúa. Devuelve código 1 si hay errores, omisiones o ninguna imagen procesada. Conserva la estructura relativa en `output/Video 1` y `output/Video 2`; por imagen produce `_mask.png` (0 o 255) y `_overlay.png` (verde). Escribe `output/metricas.csv`. Una nueva ejecución sobrescribe los archivos correspondientes, pero no elimina resultados antiguos de imágenes que hayan dejado de existir.

Opciones y valores predeterminados: `--input data/images`, `--output output`, `--hue-max 25`, `--hue-wrap 170`, `--saturation-min 90`, `--value-min 35`, `--red-excess 15`, `--min-area-ratio 0.000015`, `--min-height-ratio 0.025`, `--min-aspect 1.5`, `--morphology-ratio 0.002`. También se muestra `--help`. El valor `--value-min` acepta enteros entre 0 y 255. Ejemplo: `./build/rs2m_segmenter --output output --value-min 40`. No se permite ubicar la salida dentro de la entrada. Los parámetros son comunes a ambos videos y no dependen del nombre o posición de la imagen.

## Método y decisiones

`src/main.cpp` gestiona argumentos, validación, recorrido, escritura y métricas; `src/segmentation.cpp` implementa el procesamiento y `src/segmentation.hpp` sus parámetros y resultado. Se observaron las 28 imágenes: en ambas secuencias el material tiene una apariencia alargada, predominantemente roja y decreciente en intensidad, con reflejos rojos cercanos e indicadores y luces de fondo. Las imágenes son de 1080 × 1920 y 2160 × 3840 (ancho × alto), respectivamente.

1. Convertir BGR a HSV. En OpenCV el tono está entre 0 y 179: se aceptan [0, 25] y [170, 179], saturación >= 90 y valor >= 35. Se incluye rojo y naranja; un umbral moderado de valor permite captar partes más oscuras durante el enfriamiento, sin corregir artificialmente la iluminación.
2. Exigir R − G >= 15 y R − B >= 15 con resta saturada. Esto atenúa luces blancas y píxeles sin predominio rojo, pero excluye zonas muy blancas por saturación y no distingue un reflejo rojo de una emisión roja.
3. Cierre seguido de apertura con elemento elíptico impar de tamaño aproximado 0,002 del lado menor (mínimo 3 píxeles): el cierre une discontinuidades pequeñas y la apertura elimina ruido pequeño. El tamaño escala con la resolución; ambas operaciones pueden alterar bordes o unir reflejos cercanos.
4. Sumar los píxeles candidatos por columna y localizar el máximo. Se conserva una franja centrada en esa columna, de semiancho 2,5 % del ancho de la imagen; reduce reflejos laterales sin fijar la posición del objeto. El centro y ancho de la franja son heurísticos y pueden recortar la pieza o centrarse en otra fuente.
5. Aplicar un cierre vertical de ancho 1 y altura impar aproximada de 1,2 % de la altura de la imagen (mínimo 3 píxeles). Conecta interrupciones cortas, pero puede rellenar píxeles que no cumplen el umbral.
6. Calcular componentes conexas de 8 vecinos y filtrar por área mínima relativa a la imagen, altura mínima relativa y relación altura/ancho del rectángulo. Se conserva la componente válida de mayor área; este criterio supone un único objeto predominantemente vertical.
7. Buscar píxeles rojos más oscuros con V mínimo igual a dos tercios de `--value-min` (división entera), manteniendo saturación y predominio rojo. Solo se admiten en columnas de la componente elegida y dentro de una dilatación vertical de altura 10 % de la imagen; se aplica nuevamente el cierre vertical. La proximidad a la componente y la franja limitan candidatos alejados, pero no eliminan todos los reflejos.
8. Rellenar huecos completamente rodeados de máscara mediante inundación del fondo, sin modificar intencionalmente el contorno exterior. Se conserva únicamente la componente que contiene la semilla original y se recalcula su área. El cierre y la recuperación de píxeles débiles sí pueden modificar el contorno.

`area_px` cuenta píxeles blancos de la máscara final; `area_porcentaje` es 100 × área / total de píxeles de la imagen; `regiones` es 0 o 1 por el criterio de selección, y no es un conteo de objetos físicos. `tiempo_ms` mide exclusivamente la función de segmentación con reloj monotónico, sin lectura, escritura ni overlay. Depende de hardware, carga y resolución; no es un benchmark controlado.

## Evaluación experimental y limitaciones

Se probaron primero `Video 1/frame_001773` y `frame_001795`, junto con `Video 2/frame_001849` y `frame_002314`. En la comparación visual con la versión previa, la recuperación de píxeles oscuros extiende la región hacia abajo en `001773` y algo en `001795`. Se procesaron luego las 28 imágenes. Los siguientes porcentajes representan área predicha, no precisión:

| Imagen | Versión previa | Actual |
|---|---:|---:|
| Video 1/frame_001773 | 1,307051 % | 1,501254 % |
| Video 1/frame_001795 | 1,113378 % | 1,310378 % |
| Video 2/frame_001849 | 2,374807 % | 2,712071 % |
| Video 2/frame_002314 | 0,354191 % | 0,482759 % |

Un área mayor no demuestra una segmentación más precisa. En `001773` y `001795` aún quedan tramos inferiores oscuros fuera de la máscara; en `Video 2/frame_001849` permanecen reflejos cercanos. En `Video 2/frame_002314` se sigue seleccionando una estructura ajena y la recuperación de píxeles débiles puede ampliarla. La franja puede centrarse en un máximo equivocado o recortar piezas inclinadas o anchas; el cierre puede unir regiones no relacionadas y rellenar huecos puede incluir zonas ajenas. La vecindad no distingue material de reflejo cercano. Los parámetros se ajustaron y evaluaron sobre estas mismas secuencias, sin evaluación independiente. El método no mide temperatura ni extensión física real.

No se proporcionaron máscaras de referencia: no se calculan IoU, Dice, precisión ni sensibilidad. Para una evaluación rigurosa se requieren anotaciones revisadas, separación por secuencias de ajuste y prueba, métricas por caso y pruebas con otras cámaras y condiciones. Como mejoras, estudiar segmentación por semillas y reconstrucción geodésica, descriptores de forma y seguimiento temporal con rechazo de detecciones inciertas; si se dispone de datos etiquetados, comparar con un modelo supervisado. Ninguna de estas alternativas garantiza eliminar reflejos de color y forma indistinguibles.

## Validación final

Se compiló desde una carpeta nueva con CMake en modo Release y OpenCV 4.6.0, y se procesaron las 28 imágenes con cada valor de `--value-min` 25, 35 y 45, sin errores. Los resultados oficiales de `output/` se mantuvieron con V=35. La nueva ejecución con V=35 produjo máscaras idénticas a las oficiales. Se comprobó en las 28 imágenes: dimensiones y tipos, valores binarios de máscara, dimensiones y contenido de los overlays, correspondencia única con el CSV, área en píxeles y porcentaje, número de componentes y tiempo no negativo. El tiempo puede variar entre ejecuciones.

Sensibilidad: media del porcentaje segmentado por imagen en cada video (no es precisión):

| V mínimo | Video 1 | Video 2 |
|---|---:|---:|
| 25 | 1,469994 % | 1,689894 % |
| 35 | 1,308452 % | 1,589237 % |
| 45 | 1,131535 % | 1,368240 % |

Las medias disminuyen al subir el umbral; en imágenes individuales el comportamiento no necesariamente es monótono porque puede cambiar la componente elegida. La comparación no determina cuál umbral es más preciso sin anotaciones de referencia.

En un lote temporal con una imagen válida, un archivo ilegible y una imagen de un canal, se procesó la válida, se informaron las otras dos y el programa devolvió código 1. Una ruta inexistente, `--value-min` negativo, superior a 255, no numérico, decimal o sin valor también devolvieron código 1; se rechazó igualmente la salida dentro de la entrada.

La guía exige código, resultados, documentación, rama propia y publicación. Los entregables técnicos y la declaración de IA están presentes; la exposición oral y la comprobación de publicación en GitHub corresponden al proceso de entrega y no se demuestran con estas pruebas locales. Los fallos visuales y la falta de máscaras de referencia se describen arriba.

## Evaluación experimental de PCA e histéresis

Se probó una variante aislada en las 28 imágenes: PCA estima el eje longitudinal de la componente inicial, una franja alrededor del eje limita candidatos laterales y la histéresis conserva píxeles rojos débiles conectados a semillas fuertes. La componente inicial es la de la versión oficial, por lo que una selección inicial incorrecta también afecta al eje estimado.

| Resultado medio por imagen | Versión actual | PCA experimental |
|---|---:|---:|
| Área segmentada, Video 1 | 1,3085 % | 1,0797 % |
| Área segmentada, Video 2 | 1,5892 % | 1,1425 % |
| Tiempo de segmentación, Video 1 | 32,7 ms | 45,8 ms |
| Tiempo de segmentación, Video 2 | 199,5 ms | 204,8 ms |

Los tiempos corresponden a una ejecución consecutiva de cada versión y dependen del equipo y la carga. El área segmentada no es una medida de precisión: no hay máscaras de referencia. Visualmente, la variante reduce parte de la segmentación lateral en `Video 2/frame_001849`, pero también estrecha la máscara sobre el material en `Video 1/frame_001773` y `frame_001795`. En `Video 2/frame_002314` sigue seleccionando una estructura ajena; en algunos casos de Video 2 genera más de una región. Por estas limitaciones y la falta de mejora consistente, se descartó como reemplazo de la versión oficial.

Los [mosaicos comparativos de Video 1](experimentos/pca_histeresis/comparacion_video_1.jpg) y [Video 2](experimentos/pca_histeresis/comparacion_video_2.jpg) muestran la versión actual sobre la experimental para cada grupo de imágenes. Las máscaras, overlays y CSV experimentales están en [resultados](experimentos/pca_histeresis/resultados/); el [CSV de la versión actual](experimentos/pca_histeresis/metricas_comparacion_actual.csv) corresponde a la ejecución usada para comparar tiempos. Los resultados oficiales permanecen en `output/`.

## Asistencia

Se utilizó el asistente de IA OpenAI para implementar el código.
