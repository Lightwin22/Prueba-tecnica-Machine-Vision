# Prueba-tecnica-Machine-Vision
Repositorio creado para la realización de la prueba técnica de selección de personal en RS2M

# RS2M · Prueba Técnica de Segmentación de Imágenes
 
Bienvenido/a a la prueba técnica del área de **Automatización y Visión Artificial de RS2M**.
 
En este repositorio encontrarás todo lo necesario para resolver el desafío: un conjunto de imágenes y la especificación técnica completa. Tu tarea es desarrollar un módulo reproducible que **segmente las imágenes provistas**, documentar tu solución y entregarla haciendo **push a una rama con tu nombre**.
 
>  La especificación oficial, con la rúbrica de evaluación, está en [`docs/RS2M_Prueba_Tecnica_Segmentacion_R01.pdf`](docs/RS2M_Prueba_Tecnica_Segmentacion_R01.pdf). Si hay alguna diferencia entre este README y el PDF, prevalece el PDF.
 
---
 
## Contenido del repositorio
 
```
.
├── README.md        ← este archivo (no modificar)
├── docs/            ← especificación técnica en PDF (no modificar)
└── data/
    ├── images/      ← imágenes a segmentar (no modificar)
    └── masks/       ← máscaras de referencia, si se proveen (no modificar)
```
 
---
 
## Antes de empezar
 
1. **Envía tu usuario de GitHub** al equipo evaluador. Te agregaremos como colaborador con permisos de escritura.
2. **Acepta la invitación** que llegará a tu correo o a https://github.com/notifications.
3. Verifica que tienes:
   - Git instalado (`git --version`).
   - Autenticación en GitHub configurada: [SSH](https://docs.github.com/es/authentication/connecting-to-github-with-ssh) o [Personal Access Token](https://docs.github.com/es/authentication/keeping-your-account-and-data-secure/managing-your-personal-access-tokens).
   - **Python 3.9+** o un compilador **C++17** con **CMake** y **OpenCV**.
---
 
## Flujo de trabajo
 
### 1. Crea tu rama
 
El nombre de la rama debe seguir este formato: `candidato/nombre-apellido` (minúsculas, sin tildes ni espacios).
 
Ejemplo: `candidato/juan-perez`
 
**Opción A — desde la web de GitHub:** abre el selector de ramas (botón `main`), escribe el nombre de tu rama y haz clic en *Create branch candidato/... from main*. Luego clona solo esa rama:
 
```bash
git clone --branch candidato/juan-perez --single-branch \
    https://github.com/<organizacion>/<repositorio>.git
cd <repositorio>
```
 
**Opción B — desde la terminal:**
 
```bash
git clone https://github.com/<organizacion>/<repositorio>.git
cd <repositorio>
git switch -c candidato/juan-perez
git push -u origin candidato/juan-perez
```
 
### 2. Desarrolla tu solución
 
Trabaja en tu rama y haz **commits pequeños y descriptivos** a medida que avanzas. Por ejemplo:
 
```bash
git add src/
git commit -m "feat: carga y validacion de imagenes"
 
git add src/ config.yaml
git commit -m "feat: segmentacion por Otsu con preprocesamiento CLAHE"
```
 
### 3. Haz push a tu rama
 
```bash
git push
```
 
Puedes hacer push tantas veces como quieras. **Se evaluará el último commit presente en tu rama al cierre de la ventana de tiempo.**
 
### 4. Verifica tu entrega
 
Entra a GitHub, selecciona tu rama y confirma que se ven tu código, la carpeta `output/` y tu `SOLUCION.md`.
 
---
 
## El desafío
 
Desarrolla un proyecto limpio y modular que cumpla con estas cinco etapas:
 
| # | Etapa | Qué se espera |
|---|-------|---------------|
| 1 | **Carga y validación** | Leer todas las imágenes de `data/images/` con rutas relativas o argumentos de línea de comandos. Validar formato, dimensiones, canales y profundidad de bits. Un archivo ilegible no debe detener el lote. |
| 2 | **Preprocesamiento** | Aplicar lo que las imágenes requieran (conversión de color, filtrado de ruido, corrección de iluminación, CLAHE, morfología, etc.) y justificarlo. |
| 3 | **Segmentación** | Implementar al menos un método de tu elección (Otsu, umbral adaptativo, CLAHE + umbral, K-Means, watershed, crecimiento de regiones, GrabCut, aprendizaje automático…). Los parámetros deben ser configurables. Comparar dos o más métodos suma puntos. |
| 4 | **Resultados y análisis** | Guardar en `output/`, por cada imagen, la máscara y un *overlay* sobre la original. Generar un resumen `.csv` o `.json` con métricas por imagen (área segmentada %, número de regiones, etc.). Si existen máscaras en `data/masks/`, calcular **IoU** y **Dice**. Comentar los casos en que el método falla. |
| 5 | **Documentación** | Incluir `requirements.txt` (o `CMakeLists.txt`), `.gitignore` y un archivo **`SOLUCION.md`** en la raíz. |
 
### Estructura esperada de tu rama al entregar
 
```
.
├── README.md            (no modificar)
├── docs/                (no modificar)
├── data/                (no modificar)
├── src/                 ← tu código
├── output/              ← máscaras, overlays y resumen de métricas
├── requirements.txt     ← o CMakeLists.txt
├── .gitignore
└── SOLUCION.md          ← tu documentación
```
 
### Qué debe contener `SOLUCION.md`
 
- Instalación de dependencias y comando de ejecución (idealmente **un solo comando** reproduce todos los resultados).
- Arquitectura del proyecto y flujo de datos.
- Método de segmentación elegido y **por qué**, considerando el contenido de las imágenes.
- Parámetros utilizados y cómo se ajustaron.
- Resultados obtenidos (puedes incrustar imágenes de `output/`) y análisis de casos de falla.
- Limitaciones y mejoras propuestas para un entorno productivo.
- Declaración de herramientas de asistencia utilizadas (incluida IA generativa), si corresponde.
---
 
## Reglas
 
-  Trabaja **solo** en tu rama `candidato/nombre-apellido`.
   No hagas push a `main` ni a ramas de otros candidatos.
-  No modifiques `README.md`, `docs/` ni `data/`.
-  No uses `git push --force` ni reescribas el historial ya publicado.
-  No abras *Pull Requests* hacia `main` salvo que el comité lo indique.
-  No subas entornos virtuales (`venv/`, `.venv/`), carpetas de compilación (`build/`), cachés (`__pycache__/`) ni archivos pesados innecesarios.
-  Puedes usar documentación, foros y asistentes de código, siempre que lo declares en `SOLUCION.md`. Deberás poder explicar cada parte de tu código en la defensa.
---
 
## Evaluación
 
| Dimensión | Puntaje |
|-----------|--------:|
| 1. Flujo Git y gestión de rama | 10 |
| 2. Carga y preprocesamiento | 15 |
| 3. Algoritmo de segmentación | 25 |
| 4. Resultados y análisis | 15 |
| 5. Calidad de código y documentación | 20 |
| 6. Defensa oral y comprensión | 15 |
| **Total** | **100** |
 
Al terminar realizarás una **defensa técnica de 10 a 15 minutos** con el comité: explicarás tu solución, tus decisiones de diseño, los problemas encontrados y cómo los resolviste. El detalle de cada nivel de desempeño está en la rúbrica del PDF.
 
---
 
## Problemas frecuentes
 
**`remote: Permission to ... denied` o error 403 al hacer push**
Revisa que aceptaste la invitación como colaborador y que te autenticas con SSH o con un Personal Access Token (GitHub no acepta contraseñas en la terminal).
 
**`! [rejected] ... (fetch first)` al hacer push**
Tu rama remota tiene commits que no tienes localmente. Ejecuta `git pull --rebase` y luego `git push`.
 
**Hice commit en `main` por error (sin push)**
```bash
git switch -c candidato/nombre-apellido   # crea tu rama con esos commits
git push -u origin candidato/nombre-apellido
```
 
**¿En qué rama estoy?**
```bash
git branch --show-current
```
 
---
 
## Contacto
 
Ante cualquier duda durante la prueba, escribe al equipo evaluador: **[POR CONFIRMAR: correo o canal de contacto]**.
 
¡Éxito! 
 
---
 
<sub>RS2M · Radiometric Sensing Solutions for Mining · Área de Automatización y Visión Artificial</sub>
