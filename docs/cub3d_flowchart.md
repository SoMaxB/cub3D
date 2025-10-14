# cub3D - Diagrama de Flujo General

Este documento describe el flujo general de ejecución del programa cub3D, desde la inicialización hasta el bucle principal de renderizado y manejo de eventos.

---

## 🔄 Diagrama de Flujo General

```mermaid
flowchart TD
    A[Inicio del programa] --> B[Validar argumentos]
    B --> C{¿Archivo .cub válido?}
    C -- No --> X[Error: archivo inválido]
    C -- Sí --> D[Inicializar miniLibX]
    D --> E[Parsear archivo .cub]
    E --> F{¿Parsing exitoso?}
    F -- No --> Y[Error: configuración inválida]
    F -- Sí --> G[Validar mapa]
    G --> H{¿Mapa válido?}
    H -- No --> Z[Error: mapa inválido]
    H -- Sí --> I[Cargar texturas]
    I --> J{¿Texturas cargadas?}
    J -- No --> W[Error: texturas no encontradas]
    J -- Sí --> K[Inicializar jugador]
    K --> L[Crear ventana]
    L --> M[Configurar eventos]
    M --> N[GAME LOOP]
    
    N --> O[Procesar eventos]
    O --> P{¿ESC o cerrar ventana?}
    P -- Sí --> Q[Cleanup y salir]
    P -- No --> R[Actualizar jugador]
    R --> S[Ray-casting]
    S --> T[Renderizar escena]
    T --> U[Mostrar frame]
    U --> N
    
    X --> V[Mostrar error y salir]
    Y --> V
    Z --> V  
    W --> V
    Q --> V[Fin del programa]
```

---

## 🎮 Diagrama del Game Loop Detallado

```mermaid
flowchart TD
    A[INICIO GAME LOOP] --> B[Procesar eventos de teclado]
    B --> C[Procesar eventos de ratón - bonus]
    C --> D{¿Tecla presionada?}
    
    D -- W --> E[Mover hacia adelante]
    D -- S --> F[Mover hacia atrás]
    D -- A --> G[Mover hacia izquierda]
    D -- D --> H[Mover hacia derecha]
    D -- ← --> I[Rotar izquierda]
    D -- → --> J[Rotar derecha]
    D -- ESC --> K[Salir del programa]
    D -- Ninguna --> L[Mantener posición]
    
    E --> M[Validar movimiento - bonus collision]
    F --> M
    G --> M
    H --> M
    I --> N[Actualizar orientación]
    J --> N
    L --> O[Ray-casting: calcular rayos]
    
    M --> O
    N --> O
    
    O --> P[DDA: detectar intersecciones]
    P --> Q[Calcular distancias y alturas]
    Q --> R[Determinar texturas según orientación]
    R --> S[Renderizar suelo y techo]
    S --> T[Renderizar muros con texturas]
    T --> U[Renderizar minimap - bonus]
    U --> V[Renderizar sprites - bonus]
    V --> W[Actualizar buffer de imagen]
    W --> X[Mostrar frame en ventana]
    X --> A
    
    K --> Y[Cleanup y salir]
```

---

## 🧠 Descripción Detallada del Flujo

### 1. Inicialización del Programa

1. **Validación de argumentos**
   - Verificar que se pasó exactamente un archivo .cub
   - Comprobar que el archivo existe y es legible

2. **Inicialización de miniLibX**
   - Inicializar conexión con el sistema gráfico
   - Preparar estructuras básicas para ventana e imagen

3. **Parsing del archivo .cub**
   - Leer línea por línea el archivo
   - Extraer texturas (NO, SO, WE, EA)
   - Extraer colores (F, C)
   - Extraer y parsear el mapa

4. **Validaciones**
   - Verificar que todas las texturas existen
   - Validar formato de colores RGB
   - Comprobar que el mapa esté cerrado
   - Encontrar posición inicial del jugador

5. **Carga de recursos**
   - Cargar texturas en memoria
   - Inicializar estructuras del jugador
   - Crear ventana y configurar eventos

### 2. Game Loop Principal

**Fase de Input:**
- Capturar eventos de teclado y ratón
- Procesar comandos de movimiento y rotación
- Detectar comandos de salida (ESC, ventana)

**Fase de Actualización:**
- Actualizar posición del jugador según input
- Validar movimientos (colisiones en bonus)
- Actualizar orientación y vectores de dirección

**Fase de Ray-casting:**
- Lanzar rayos desde la posición del jugador
- Usar algoritmo DDA para detectar intersecciones
- Calcular distancias perpendiculares para evitar distorsión
- Determinar qué textura aplicar según la cara impactada

**Fase de Renderizado:**
- Limpiar buffer de imagen
- Dibujar suelo y techo con colores sólidos
- Dibujar muros con texturas aplicadas y perspectiva
- Renderizar elementos bonus (minimap, sprites, etc.)
- Transferir buffer a la ventana

### 3. Manejo de Eventos

**Eventos de Teclado:**
- W, A, S, D: movimiento del jugador
- Flechas izquierda/derecha: rotación de cámara
- ESC: salir del programa

**Eventos de Ventana:**
- Botón de cierre: terminar programa limpiamente
- Minimizar/maximizar: mantener estado

**Eventos de Ratón (Bonus):**
- Movimiento horizontal: rotación de cámara
- Clicks: interacciones (puertas, etc.)

### 4. Gestión de Memoria y Cleanup

- Liberar texturas cargadas
- Destruir ventana y conexión miniLibX
- Liberar estructuras de mapa y jugador
- Limpiar arrays dinámicos y buffers

---

## ⚠️ Puntos Críticos del Flujo

### Control de Errores
- Cada fase debe validar sus precondiciones
- Los errores deben mostrar mensaje descriptivo
- Cleanup adecuado incluso en casos de error

### Optimización de Rendimiento
- El ray-casting debe ser eficiente para mantener fluidez
- Evitar cálculos redundantes en cada frame
- Gestión eficiente de memoria de texturas

### Sincronización
- Coordinar adecuadamente input, lógica y renderizado
- Mantener frame rate consistente
- Respuesta fluida a eventos de usuario

Este flujo asegura una experiencia de usuario estable y un código mantenible y eficiente.