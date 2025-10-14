# cub3D - Guía Técnica de Ray-casting

Este documento explica los conceptos técnicos fundamentales del ray-casting necesarios para implementar el motor 3D de cub3D.

---

## 🔍 ¿Qué es el Ray-casting?

El ray-casting es una técnica de renderizado 3D que simula la vista en primera persona lanzando "rayos" desde la posición del jugador hacia la escena. Cada rayo representa una columna vertical de píxeles en la pantalla.

**Principio básico:**
1. Para cada columna de la pantalla (x = 0 hasta ancho)
2. Calcular la dirección del rayo desde el jugador
3. Avanzar el rayo hasta que colisione con un muro
4. Calcular la distancia y altura del muro
5. Renderizar la columna con la textura apropiada

---

## 📐 Sistema de Coordenadas

### Coordenadas del Mundo
- **Mapa**: grid 2D donde (0,0) está en la esquina superior izquierda
- **Jugador**: posición (x, y) en coordenadas reales (ej: 1.5, 2.3)
- **Dirección**: vector unitario que indica hacia dónde mira el jugador

### Coordenadas de Pantalla
- **Ancho**: típicamente 640, 800, 1024 píxeles
- **Alto**: típicamente 480, 600, 768 píxeles
- **Columnas**: cada columna x representa un rayo individual

---

## 🧭 Vectores del Jugador

### Vector de Dirección (dir)
```c
typedef struct {
    double x;
    double y;
} t_vector;

// Ejemplo: jugador mirando hacia el norte
t_vector dir = {0.0, -1.0};
```

### Vector del Plano de Cámara (plane)
```c
// Perpendicular a la dirección, define el campo de visión
// Ejemplo: para dir = {0, -1}, plane = {0.66, 0}
t_vector plane = {0.66, 0.0};
```

El **field of view (FOV)** se calcula como: `FOV = 2 * atan(|plane|/|dir|)`

---

## 📊 Cálculo de Rayos

### Para cada columna x de la pantalla:

1. **Calcular coordenada de cámara**:
```c
// x va de 0 a width-1, cameraX va de -1 a 1
double cameraX = 2 * x / (double)width - 1;
```

2. **Dirección del rayo**:
```c
double rayDirX = dirX + planeX * cameraX;
double rayDirY = dirY + planeY * cameraX;
```

3. **Distancia entre intersecciones**:
```c
double deltaDistX = fabs(1 / rayDirX);
double deltaDistY = fabs(1 / rayDirY);
```

---

## 🎯 Algoritmo DDA (Digital Differential Analyzer)

El DDA permite avanzar el rayo eficientemente por el grid del mapa.

### Inicialización:
```c
// Posición actual en el grid
int mapX = (int)posX;
int mapY = (int)posY;

// Distancia al próximo lado del grid
double sideDistX, sideDistY;

// Dirección de avance (+1 o -1)
int stepX, stepY;

if (rayDirX < 0) {
    stepX = -1;
    sideDistX = (posX - mapX) * deltaDistX;
} else {
    stepX = 1;
    sideDistX = (mapX + 1.0 - posX) * deltaDistX;
}

if (rayDirY < 0) {
    stepY = -1;
    sideDistY = (posY - mapY) * deltaDistY;
} else {
    stepY = 1;
    sideDistY = (mapY + 1.0 - posY) * deltaDistY;
}
```

### Loop principal del DDA:
```c
int hit = 0;  // ¿El rayo golpeó un muro?
int side;     // ¿Qué lado fue golpeado? (0=X, 1=Y)

while (hit == 0) {
    // Avanzar al próximo lado del grid
    if (sideDistX < sideDistY) {
        sideDistX += deltaDistX;
        mapX += stepX;
        side = 0;
    } else {
        sideDistY += deltaDistY;
        mapY += stepY;
        side = 1;
    }
    
    // Verificar si golpeamos un muro
    if (map[mapX][mapY] == '1') {
        hit = 1;
    }
}
```

---

## 📏 Cálculo de Distancias

### Distancia Perpendicular (evita el efecto fish-eye):
```c
double perpWallDist;

if (side == 0) {
    perpWallDist = (mapX - posX + (1 - stepX) / 2) / rayDirX;
} else {
    perpWallDist = (mapY - posY + (1 - stepY) / 2) / rayDirY;
}
```

### Altura del Muro en Pantalla:
```c
int lineHeight = (int)(height / perpWallDist);

// Píxeles de inicio y fin del muro
int drawStart = -lineHeight / 2 + height / 2;
int drawEnd = lineHeight / 2 + height / 2;

// Ajustar a límites de pantalla
if (drawStart < 0) drawStart = 0;
if (drawEnd >= height) drawEnd = height - 1;
```

---

## 🖼️ Aplicación de Texturas

### Determinar qué textura usar:
```c
int texNum;
if (side == 0) {  // Lado X
    if (stepX == 1) texNum = EAST;   // Pared este
    else texNum = WEST;              // Pared oeste
} else {          // Lado Y
    if (stepY == 1) texNum = SOUTH;  // Pared sur
    else texNum = NORTH;             // Pared norte
}
```

### Calcular coordenada X de la textura:
```c
double wallX;  // Coordenada exacta donde golpeó el rayo

if (side == 0) {
    wallX = posY + perpWallDist * rayDirY;
} else {
    wallX = posX + perpWallDist * rayDirX;
}
wallX -= floor(wallX);

// Convertir a coordenada de textura
int texX = (int)(wallX * (double)TEX_WIDTH);

// Ajustar para orientación correcta
if (side == 0 && rayDirX > 0) texX = TEX_WIDTH - texX - 1;
if (side == 1 && rayDirY < 0) texX = TEX_WIDTH - texX - 1;
```

### Renderizar la columna:
```c
// Factor de escala para mapear altura de muro a altura de textura
double step = 1.0 * TEX_HEIGHT / lineHeight;
double texPos = (drawStart - height / 2 + lineHeight / 2) * step;

for (int y = drawStart; y < drawEnd; y++) {
    int texY = (int)texPos & (TEX_HEIGHT - 1);
    texPos += step;
    
    int color = texture[texNum][TEX_HEIGHT * texY + texX];
    buffer[y][x] = color;
}
```

---

## 🎮 Movimiento del Jugador

### Movimiento hacia adelante/atrás:
```c
// Adelante (W)
if (map[(int)(posX + dirX * moveSpeed)][(int)posY] == '0')
    posX += dirX * moveSpeed;
if (map[(int)posX][(int)(posY + dirY * moveSpeed)] == '0')
    posY += dirY * moveSpeed;

// Atrás (S)
if (map[(int)(posX - dirX * moveSpeed)][(int)posY] == '0')
    posX -= dirX * moveSpeed;
if (map[(int)posX][(int)(posY - dirY * moveSpeed)] == '0')
    posY -= dirY * moveSpeed;
```

### Movimiento lateral (strafing):
```c
// Izquierda (A)
if (map[(int)(posX - planeX * moveSpeed)][(int)posY] == '0')
    posX -= planeX * moveSpeed;
if (map[(int)posX][(int)(posY - planeY * moveSpeed)] == '0')
    posY -= planeY * moveSpeed;

// Derecha (D)
if (map[(int)(posX + planeX * moveSpeed)][(int)posY] == '0')
    posX += planeX * moveSpeed;
if (map[(int)posX][(int)(posY + planeY * moveSpeed)] == '0')
    posY += planeY * moveSpeed;
```

### Rotación:
```c
// Rotar hacia la derecha
double oldDirX = dirX;
dirX = dirX * cos(-rotSpeed) - dirY * sin(-rotSpeed);
dirY = oldDirX * sin(-rotSpeed) + dirY * cos(-rotSpeed);

double oldPlaneX = planeX;
planeX = planeX * cos(-rotSpeed) - planeY * sin(-rotSpeed);
planeY = oldPlaneX * sin(-rotSpeed) + planeY * cos(-rotSpeed);
```

---

## 🔧 Optimizaciones Importantes

### 1. Evitar División por Cero:
```c
if (rayDirX == 0) rayDirX = 1e-30;
if (rayDirY == 0) rayDirY = 1e-30;
```

### 2. Usar Enteros para Coordenadas de Textura:
```c
int texX = (int)(wallX * TEX_WIDTH) % TEX_WIDTH;
int texY = (int)texPos % TEX_HEIGHT;
```

### 3. Buffer de Doble Precisión:
- Usar buffer temporal para renderizado
- Copiar buffer completo a imagen una sola vez

### 4. Precalcular Constantes:
- Tablas de seno/coseno para rotación
- Factores de escala comunes

---

## 🐛 Problemas Comunes y Soluciones

### Fish-eye Effect:
- **Problema**: Muros curvos en los bordes
- **Solución**: Usar distancia perpendicular, no euclidiana

### Texturas Invertidas:
- **Problema**: Texturas al revés en ciertos lados
- **Solución**: Ajustar texX según lado y dirección del rayo

### Gaps entre Muros:
- **Problema**: Líneas negras entre muros adyacentes
- **Solución**: Asegurar que drawEnd de un muro conecte con drawStart del siguiente

### Rendimiento:
- **Problema**: Frame rate bajo
- **Solución**: Optimizar loop interno, usar lookup tables, minimizar llamadas a funciones

Este conocimiento técnico es fundamental para implementar correctamente el motor de ray-casting de cub3D.