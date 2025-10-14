# cub3D - Requisitos Funcionales y No Funcionales

Este documento define los requisitos que debe cumplir el proyecto cub3D según los criterios del subject y el comportamiento esperado de un motor de ray-casting 3D.

---

## ✅ Requisitos Funcionales

Los requisitos funcionales definen lo que el programa **debe hacer**.

### 1. Gestión de ventana y eventos

- El programa debe crear una ventana usando miniLibX.
- La gestión de ventana debe ser fluida: cambio entre ventanas, minimización, etc.
- Debe responder a eventos de teclado y ratón.
- Cerrar correctamente al presionar ESC o el botón rojo de la ventana.

### 2. Parsing del archivo .cub

- Leer y validar archivos con extensión `.cub`.
- Parsear texturas para cada dirección:
  - `NO` (Norte): ruta a la textura norte
  - `SO` (Sur): ruta a la textura sur  
  - `WE` (Oeste): ruta a la textura oeste
  - `EA` (Este): ruta a la textura este
- Parsear colores de suelo y techo:
  - `F` (Floor): colores RGB en formato `R,G,B` (0-255)
  - `C` (Ceiling): colores RGB en formato `R,G,B` (0-255)
- Parsear el mapa:
  - `0`: espacio vacío
  - `1`: muro
  - `N`, `S`, `E`, `W`: posición inicial y orientación del jugador

### 3. Validación del mapa

- El mapa debe estar rodeado/cerrado por muros.
- Solo debe contener los caracteres válidos: `0`, `1`, `N`, `S`, `E`, `W`.
- Debe tener exactamente una posición inicial del jugador.
- Los espacios son válidos y deben ser manejados correctamente.

### 4. Motor de Ray-casting

- Implementar algoritmo de ray-casting para crear vista 3D.
- Renderizar muros con diferentes texturas según la orientación.
- Aplicar colores al suelo y techo.
- Mantener perspectiva realista desde primera persona.

### 5. Controles del jugador

- **Flechas izquierda/derecha**: rotar vista izquierda/derecha
- **W**: mover hacia adelante
- **A**: mover hacia la izquierda  
- **S**: mover hacia atrás
- **D**: mover hacia la derecha
- **ESC**: cerrar programa

### 6. Sistema de texturas

- Cargar texturas desde archivos de imagen.
- Aplicar texturas diferentes según la cara del muro (N, S, E, W).
- Renderizar texturas correctamente con perspectiva.

### 7. Manejo de errores

- Detectar archivos .cub malformados o inexistentes.
- Validar rutas de texturas.
- Detectar mapas inválidos (no cerrados, caracteres incorrectos).
- Mostrar "Error\n" seguido de mensaje explicativo.

---

## ⚙️ Requisitos No Funcionales

Los requisitos no funcionales definen **cómo** debe comportarse el programa.

### 1. Rendimiento

- Mantener frame rate fluido durante el ray-casting.
- Optimizar cálculos matemáticos para renderizado en tiempo real.
- Gestión eficiente de texturas y memoria de video.

### 2. Portabilidad

- Compilar y funcionar correctamente en sistemas Linux.
- Compatible con la versión de miniLibX del sistema o desde fuentes.

### 3. Normas de codificación

- Cumplir con las normas de estilo de 42 (Norminette).
- Máximo 25 líneas por función.
- Usar únicamente funciones autorizadas del subject.

### 4. Gestión de memoria

- No memory leaks, double free, o invalid reads.
- Liberación correcta de texturas y estructuras.
- Verificación con herramientas como `valgrind`.

### 5. Modularidad

- Dividir en módulos: parsing, ray-casting, renderizado, eventos, etc.
- Separación clara de responsabilidades.
- Código reutilizable y mantenible.

### 6. Estabilidad

- Robusto ante entradas erróneas o archivos corruptos.
- Manejo adecuado de interrupciones y señales.
- No debe crashear por errores de usuario.

### 7. Interfaz de usuario

- Ventana responsive y fluida.
- Controles intuitivos y responsive.
- Visualización clara y sin artifacts.

### 8. Compilación

- Makefile con reglas: `all`, `clean`, `fclean`, `re`, `bonus`.
- Flags obligatorios: `-Wall`, `-Wextra`, `-Werror`.
- Enlace correcto con libft, miniLibX y libmath (`-lm`).

---

## 🎮 Requisitos Bonus (Opcionales)

Solo evaluados si la parte obligatoria es perfecta:

### 1. Sistema de colisiones

- Detección de colisiones con muros.
- Movimiento realista sin atravesar obstáculos.

### 2. Minimapa

- Vista superior del mapa en tiempo real.
- Indicación de posición y orientación del jugador.

### 3. Puertas

- Puertas que se pueden abrir y cerrar.
- Interacción mediante teclas o proximidad.

### 4. Sprites animados

- Objetos 2D con animaciones.
- Renderizado correcto con profundidad.

### 5. Control con ratón

- Rotación de la vista usando el ratón.
- Sensibilidad configurable.

---

Este documento sirve como referencia durante todo el desarrollo para asegurar el cumplimiento de objetivos y estándares de calidad del proyecto cub3D.