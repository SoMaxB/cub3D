# cub3D - Estructura Modular

Este documento describe una arquitectura modular sugerida para el proyecto cub3D. Cada módulo está diseñado para cumplir una función específica, permitiendo claridad, mantenimiento y testing más efectivos.

---

## 🧱 Módulos Principales

### 1. `main.c`

- Punto de entrada del programa.
- Validación de argumentos de línea de comandos.
- Inicialización general del programa.
- Llamada al bucle principal de juego.
- Cleanup y liberación de memoria al finalizar.

---

### 2. `parsing/`

**Responsabilidad:** Leer y validar el archivo .cub y extraer toda la información necesaria.

- Leer el archivo .cub línea por línea.
- Extraer y validar texturas (NO, SO, WE, EA).
- Extraer y validar colores de suelo y techo (F, C).
- Extraer y validar el mapa.
- Detectar errores de formato y configuración.

**Archivos sugeridos:**
- `parser.c`, `parse_textures.c`, `parse_colors.c`, `parse_map.c`, `validation.c`

---

### 3. `map/`

**Responsabilidad:** Gestionar la información del mapa y validaciones específicas.

- Validar que el mapa esté cerrado por muros.
- Verificar caracteres válidos en el mapa.
- Encontrar y validar posición inicial del jugador.
- Gestionar la representación interna del mapa.
- Funciones de consulta del mapa (¿es muro?, ¿es válido?, etc.).

**Archivos sugeridos:**
- `map.c`, `map_validation.c`, `map_utils.c`

---

### 4. `player/`

**Responsabilidad:** Gestionar la posición, orientación y movimiento del jugador.

- Inicializar posición y orientación del jugador.
- Actualizar posición basada en input del usuario.
- Calcular vectores de dirección y plano de cámara.
- Validar movimientos (evitar atravesar muros en bonus).

**Archivos sugeridos:**
- `player.c`, `player_movement.c`, `player_rotation.c`

---

### 5. `raycast/`

**Responsabilidad:** Implementar el algoritmo de ray-casting para generar la vista 3D.

- Calcular rayos desde la posición del jugador.
- Detectar intersecciones con muros usando DDA (Digital Differential Analyzer).
- Calcular distancias y alturas de muros.
- Determinar qué textura aplicar según la cara del muro.
- Generar información para el renderizado.

**Archivos sugeridos:**
- `raycast.c`, `dda.c`, `ray_utils.c`, `wall_detection.c`

---

### 6. `render/`

**Responsabilidad:** Renderizar la escena 3D en la ventana.

- Renderizar suelo y techo con colores sólidos.
- Renderizar muros con texturas aplicadas.
- Gestionar el buffer de pantalla.
- Aplicar texturas con mapeo correcto.
- Optimizar el renderizado para mantener fluidez.

**Archivos sugeridos:**
- `render.c`, `draw_walls.c`, `draw_floor_ceiling.c`, `texture_mapping.c`

---

### 7. `textures/`

**Responsabilidad:** Cargar, gestionar y aplicar texturas.

- Cargar texturas desde archivos de imagen.
- Almacenar datos de texturas en memoria.
- Funciones para obtener pixeles de texturas.
- Liberación de memoria de texturas.

**Archivos sugeridos:**
- `texture_loader.c`, `texture_utils.c`, `texture_manager.c`

---

### 8. `graphics/`

**Responsabilidad:** Interfaz con miniLibX y gestión de ventana.

- Inicialización de miniLibX.
- Creación y gestión de la ventana.
- Gestión del buffer de imagen.
- Funciones de dibujo básicas (pixel, línea).
- Actualización de la pantalla.

**Archivos sugeridos:**
- `mlx_init.c`, `window.c`, `image_buffer.c`, `draw_utils.c`

---

### 9. `events/`

**Responsabilidad:** Manejar eventos de teclado, ratón y ventana.

- Configurar handlers de eventos.
- Procesar input del teclado (WASD, flechas, ESC).
- Procesar eventos de ratón (bonus).
- Manejar eventos de ventana (cerrar, redimensionar).

**Archivos sugeridos:**
- `events.c`, `keyboard.c`, `mouse.c`, `window_events.c`

---

### 10. `game/`

**Responsabilidad:** Lógica principal del juego y game loop.

- Bucle principal del juego.
- Actualizar estado del juego.
- Coordinar entre input, lógica y renderizado.
- Gestión del tiempo y frame rate.

**Archivos sugeridos:**
- `game_loop.c`, `game_state.c`, `game_update.c`

---

### 11. `utils/`

**Responsabilidad:** Funciones utilitarias generales.

- Funciones matemáticas (distancia, ángulos, etc.).
- Funciones de string y manipulación de datos.
- Funciones de error y debugging.
- Constantes y definiciones globales.

**Archivos sugeridos:**
- `math_utils.c`, `string_utils.c`, `error.c`, `constants.h`

---

### 12. `memory/`

**Responsabilidad:** Gestión centralizada de memoria.

- Funciones de limpieza y liberación.
- Gestión de leaks de memoria.
- Cleanup de estructuras complejas.
- Debugging de memoria.

**Archivos sugeridos:**
- `cleanup.c`, `memory_manager.c`, `free_all.c`

---

## 🔄 Relación entre módulos (flujo de datos)

```
main → parsing → map → player → game_loop → (raycast → render → graphics) → events → player
                     ↓
                textures → render
```

### Flujo simplificado:

1. **main** inicializa y valida argumentos
2. **parsing** lee y procesa el archivo .cub
3. **map** valida y estructura la información del mapa
4. **player** se inicializa en la posición correcta
5. **game_loop** coordina el bucle principal:
   - **events** procesa input del usuario
   - **player** se actualiza según el input
   - **raycast** calcula la vista 3D
   - **render** dibuja la escena usando **textures**
   - **graphics** actualiza la ventana

---

## 🎮 Módulos Bonus (Opcionales)

### 13. `collision/`
- Detección de colisiones con muros
- Validación de movimientos del jugador

### 14. `minimap/`
- Renderizado del minimapa
- Representación de jugador y orientación

### 15. `doors/`
- Gestión de puertas interactivas
- Estados de puertas (abierta/cerrada)

### 16. `sprites/`
- Gestión de sprites 2D
- Animaciones y renderizado con profundidad

---

Esta estructura modular facilita el desarrollo incremental, testing independiente de componentes y mantenimiento del código a largo plazo.