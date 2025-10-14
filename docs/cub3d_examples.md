# cub3D - Ejemplos y Casos de Test

Este documento proporciona ejemplos de archivos .cub válidos e inválidos para testing, así como casos de prueba específicos para validar la implementación.

---

## ✅ Ejemplos de Archivos .cub Válidos

### 1. Mapa Básico - `basic.cub`
```
NO ./textures/wall_north.xpm
SO ./textures/wall_south.xpm
WE ./textures/wall_west.xpm
EA ./textures/wall_east.xpm

F 220,100,0
C 225,30,0

1111111111111111111111111
1000000000110000000000001
1011000001110000000000001
1001000000000000000000001
111111111011000001110000000000001
100000000011000001110111111111111
11110111111111011100000010001
11110111111111011101010010001
11000000110101011100000010001
10000000000000001100000010001
10000000000000001101010010001
11000001110101011111011110N0111
11110111 1110101 101111010001
11111111 1111111 111111111111
```

### 2. Mapa Pequeño - `small.cub`
```
NO ./textures/brick.xpm
SO ./textures/stone.xpm  
WE ./textures/wood.xpm
EA ./textures/metal.xpm

F 50,50,50
C 135,206,235

111111
100001
10E001
100001
100001
111111
```

### 3. Mapa con Espacios - `spaces.cub`
```
NO ./textures/north.xpm
SO ./textures/south.xpm
WE ./textures/west.xpm
EA ./textures/east.xpm

F 139,69,19
C 70,130,180

111111111
1000000 1
1000S0001
1        1
111111111
```

### 4. Mapa Complejo - `complex.cub`
```
NO ./textures/brick_wall.xpm
SO ./textures/stone_wall.xpm
WE ./textures/wooden_wall.xpm
EA ./textures/metal_wall.xpm

F 101,67,33
C 173,216,230

111111111111111111111111111111111111
100000000000000000000000000000000001
100000000000000000000000000000000001
100000000111111111111111000000000001
100000000100000000000001000000000001
100000000100000000000001000000000001
100000000100000W00000001000000000001
100000000100000000000001000000000001
100000000100000000000001000000000001
100000000111111111111111000000000001
100000000000000000000000000000000001
100000000000000000000000000000000001
111111111111111111111111111111111111
```

---

## ❌ Ejemplos de Archivos .cub Inválidos

### 1. Textura Faltante - `missing_texture.cub`
```
NO ./textures/north.xpm
SO ./textures/south.xpm
WE ./textures/west.xpm
// EA falta

F 220,100,0
C 225,30,0

11111
10001
100N1
10001
11111
```
**Error esperado**: "Error\nMissing texture: EA"

### 2. Color Inválido - `invalid_color.cub`
```
NO ./textures/north.xpm
SO ./textures/south.xpm
WE ./textures/west.xpm
EA ./textures/east.xpm

F 220,300,0    // 300 > 255
C 225,30,0

11111
10001
100N1
10001
11111
```
**Error esperado**: "Error\nInvalid RGB value: must be 0-255"

### 3. Mapa Abierto - `open_map.cub`
```
NO ./textures/north.xpm
SO ./textures/south.xpm
WE ./textures/west.xpm
EA ./textures/east.xpm

F 220,100,0
C 225,30,0

11111
10001
100N0   // Abierto por la derecha
10001
11111
```
**Error esperado**: "Error\nMap is not closed"

### 4. Sin Jugador - `no_player.cub`
```
NO ./textures/north.xpm
SO ./textures/south.xpm
WE ./textures/west.xpm
EA ./textures/east.xpm

F 220,100,0
C 225,30,0

11111
10001
10001  // No hay N, S, E, W
10001
11111
```
**Error esperado**: "Error\nNo player position found"

### 5. Múltiples Jugadores - `multiple_players.cub`
```
NO ./textures/north.xpm
SO ./textures/south.xpm
WE ./textures/west.xpm
EA ./textures/east.xpm

F 220,100,0
C 225,30,0

11111
10N01
100S1  // Dos posiciones de jugador
10001
11111
```
**Error esperado**: "Error\nMultiple player positions found"

### 6. Carácter Inválido - `invalid_char.cub`
```
NO ./textures/north.xpm
SO ./textures/south.xpm
WE ./textures/west.xpm
EA ./textures/east.xpm

F 220,100,0
C 225,30,0

11111
10001
10XN1  // X es inválido
10001
11111
```
**Error esperado**: "Error\nInvalid character in map: X"

---

## 🧪 Casos de Test Sistemáticos

### 1. Tests de Parser

#### Test de Texturas:
```c
// Test 1: Texturas válidas
test_file("valid_textures.cub", SHOULD_PASS);

// Test 2: Ruta inexistente
test_file("nonexistent_texture.cub", SHOULD_FAIL);

// Test 3: Textura duplicada
test_file("duplicate_texture.cub", SHOULD_FAIL);
```

#### Test de Colores:
```c
// Test 1: Colores válidos
test_color("F 0,0,0", SHOULD_PASS);
test_color("C 255,255,255", SHOULD_PASS);

// Test 2: Fuera de rango
test_color("F 256,0,0", SHOULD_FAIL);
test_color("C -1,100,200", SHOULD_FAIL);

// Test 3: Formato inválido
test_color("F 100,100", SHOULD_FAIL);
test_color("C 100,100,100,100", SHOULD_FAIL);
```

### 2. Tests de Validación de Mapa

#### Test de Cierre:
```c
char *open_maps[] = {
    "0111\n1001\n1N01\n1111",     // Abierto arriba
    "1111\n100N\n1001\n1111",     // Abierto derecha
    "1111\n1001\n1N01\n0111",     // Abierto abajo
    "1111\n001\n1N01\n1111",      // Abierto izquierda
    NULL
};

test_map_closure(open_maps, SHOULD_FAIL);
```

#### Test de Jugador:
```c
// Test posiciones válidas
test_player_position("N", NORTH, SHOULD_PASS);
test_player_position("S", SOUTH, SHOULD_PASS);
test_player_position("E", EAST, SHOULD_PASS);
test_player_position("W", WEST, SHOULD_PASS);

// Test sin jugador
test_player_position("", NO_PLAYER, SHOULD_FAIL);

// Test múltiples jugadores
test_player_position("NE", MULTIPLE_PLAYERS, SHOULD_FAIL);
```

### 3. Tests de Ray-casting

#### Test de Detección de Muros:
```c
// Configurar jugador en posición conocida
t_player player = {2.5, 2.5, 0.0, -1.0, 0.66, 0.0};

// Test rayo directo hacia muro
t_ray ray = cast_ray(&player, 0);
assert(ray.hit == 1);
assert(ray.mapX == 2 && ray.mapY == 1);
```

#### Test de Cálculo de Distancias:
```c
// Test distancia conocida
double expected_distance = 1.5;
double calculated_distance = calculate_distance(&ray);
assert(fabs(calculated_distance - expected_distance) < 0.001);
```

### 4. Tests de Movimiento

#### Test de Movimiento Válido:
```c
t_player player = {2.5, 2.5, 0.0, -1.0, 0.66, 0.0};

// Mover hacia espacio libre
move_player(&player, FORWARD, map);
assert(player.posX == 2.5 && player.posY < 2.5);
```

#### Test de Colisión:
```c
t_player player = {1.5, 1.1, 0.0, -1.0, 0.66, 0.0};

// Intentar mover hacia muro
move_player(&player, FORWARD, map);
assert(player.posX == 1.5 && player.posY == 1.1); // Sin movimiento
```

### 5. Tests de Renderizado

#### Test de Aplicación de Texturas:
```c
// Test textura norte
t_ray ray = {.side = 1, .stepY = -1};
int texture = get_texture_id(&ray);
assert(texture == NORTH_TEXTURE);

// Test textura sur
ray.stepY = 1;
texture = get_texture_id(&ray);
assert(texture == SOUTH_TEXTURE);
```

#### Test de Coordenadas de Textura:
```c
double wallX = 0.3;
int texX = calculate_tex_x(wallX, TEX_WIDTH);
assert(texX >= 0 && texX < TEX_WIDTH);
```

---

## 📋 Lista de Verificación para Tests

### Tests Obligatorios:
- [ ] Parser maneja todos los elementos requeridos (NO, SO, WE, EA, F, C)
- [ ] Validación correcta de mapas cerrados
- [ ] Detección de posición única del jugador
- [ ] Manejo correcto de errores con mensajes descriptivos
- [ ] Ray-casting produce vista 3D correcta
- [ ] Texturas se aplican según orientación del muro
- [ ] Controles responden correctamente (WASD, flechas, ESC)
- [ ] Programa cierra limpiamente sin leaks

### Tests de Edge Cases:
- [ ] Archivos .cub vacíos
- [ ] Archivos sin extensión .cub
- [ ] Texturas con formatos no soportados
- [ ] Mapas con solo una celda
- [ ] Mapas muy grandes (stress test)
- [ ] Colores con valores límite (0, 255)
- [ ] Espacios y tabs en lugares inesperados

### Tests de Memoria:
- [ ] Valgrind clean en ejecución normal
- [ ] Valgrind clean en casos de error
- [ ] Cleanup correcto al cerrar ventana
- [ ] Cleanup correcto al presionar ESC
- [ ] No double-free en múltiples cleanups

### Tests de Performance:
- [ ] Frame rate aceptable en mapas grandes
- [ ] Respuesta fluida a controles
- [ ] Sin lag visible durante movimiento
- [ ] Renderizado eficiente de texturas

---

## 🛠️ Herramientas de Testing Recomendadas

### 1. Script de Testing Automático:
```bash
#!/bin/bash

GREEN='\033[0;32m'
RED='\033[0;31m'
NC='\033[0m'

test_file() {
    local file=$1
    local should_pass=$2
    
    echo "Testing $file..."
    
    if ./cub3D "$file" 2>/dev/null; then
        if [ "$should_pass" = "true" ]; then
            echo -e "${GREEN}✓ PASS${NC}: $file"
        else
            echo -e "${RED}✗ FAIL${NC}: $file should have failed"
        fi
    else
        if [ "$should_pass" = "false" ]; then
            echo -e "${GREEN}✓ PASS${NC}: $file correctly failed"
        else
            echo -e "${RED}✗ FAIL${NC}: $file should have passed"
        fi
    fi
}

# Tests válidos
test_file "maps/basic.cub" "true"
test_file "maps/small.cub" "true"
test_file "maps/complex.cub" "true"

# Tests inválidos
test_file "maps/missing_texture.cub" "false"
test_file "maps/invalid_color.cub" "false"
test_file "maps/open_map.cub" "false"
test_file "maps/no_player.cub" "false"
```

### 2. Makefile para Testing:
```makefile
test: $(NAME)
	@echo "Running automated tests..."
	@./test_script.sh
	@echo "Running memory tests..."
	@valgrind --leak-check=full --show-leak-kinds=all ./$(NAME) maps/basic.cub

test_valid:
	@echo "Testing valid maps..."
	@for file in maps/valid/*.cub; do \
		echo "Testing $file..."; \
		./$(NAME) "$file"; \
	done

test_invalid:
	@echo "Testing invalid maps..."
	@for file in maps/invalid/*.cub; do \
		echo "Testing $file..."; \
		if ./$(NAME) "$file" 2>/dev/null; then \
			echo "ERROR: $file should have failed"; \
		else \
			echo "OK: $file correctly failed"; \
		fi \
	done
```

### 3. Función de Debug para Ray-casting:
```c
void debug_ray(t_ray *ray, int x) {
    printf("Column %d: hit=%d, mapX=%d, mapY=%d, "
           "distance=%.2f, side=%d\n",
           x, ray->hit, ray->mapX, ray->mapY, 
           ray->perpWallDist, ray->side);
}

void debug_player(t_player *player) {
    printf("Player: pos(%.2f,%.2f) dir(%.2f,%.2f) "
           "plane(%.2f,%.2f)\n",
           player->posX, player->posY,
           player->dirX, player->dirY,
           player->planeX, player->planeY);
}
```

---

## 📝 Casos de Test para Evaluación

### 1. Funcionalidad Básica:
```
# Test 1: Archivo básico válido
./cub3D maps/basic.cub
# Expectativa: Ventana se abre, se ve el mapa en 3D

# Test 2: Controles de movimiento
# En la ventana: presionar WASD y flechas
# Expectativa: Movimiento fluido sin crashes

# Test 3: Cierre del programa
# Presionar ESC o X de la ventana
# Expectativa: Programa cierra limpiamente
```

### 2. Manejo de Errores:
```
# Test 4: Archivo inexistente
./cub3D nonexistent.cub
# Expectativa: "Error\n" + mensaje descriptivo

# Test 5: Archivo inválido
./cub3D maps/invalid_map.cub
# Expectativa: "Error\n" + mensaje descriptivo

# Test 6: Sin argumentos
./cub3D
# Expectativa: Mensaje de uso o error
```

### 3. Memory Management:
```
# Test 7: Valgrind en ejecución normal
valgrind --leak-check=full ./cub3D maps/basic.cub

# Test 8: Valgrind con errores
valgrind --leak-check=full ./cub3D maps/invalid.cub

# Test 9: Múltiples ejecuciones
for i in {1..10}; do ./cub3D maps/basic.cub & sleep 1; kill $!; done
```

### 4. Tests Específicos del Subject:
```
# Test 10: Todas las texturas diferentes
# Crear .cub con 4 texturas distintas para N,S,E,W
# Verificar que se aplican correctamente

# Test 11: Colores de suelo y techo
# Verificar que F y C se aplican correctamente

# Test 12: Mapa con espacios
# Verificar que los espacios se manejan apropiadamente
```

---

## 🔍 Debugging Tips

### 1. Visualización del Ray-casting:
```c
// Imprimir información de rayos para debug
#ifdef DEBUG
printf("Ray %d: dir(%.2f,%.2f) hit at (%d,%d) dist=%.2f\n",
       x, rayDirX, rayDirY, mapX, mapY, perpWallDist);
#endif
```

### 2. Verificación de Texturas:
```c
// Verificar que las texturas se cargan correctamente
void debug_textures(t_texture *textures) {
    for (int i = 0; i < 4; i++) {
        printf("Texture %d: %dx%d, data=%p\n",
               i, textures[i].width, textures[i].height,
               textures[i].data);
    }
}
```

### 3. Validación de Mapa:
```c
// Imprimir mapa parseado para verificación visual
void print_map(char **map) {
    for (int y = 0; map[y]; y++) {
        printf("%s\n", map[y]);
    }
}
```

---

## 📊 Métricas de Calidad

### Criterios de Éxito:
- **Funcionalidad**: 100% de features obligatorias implementadas
- **Estabilidad**: 0 crashes en tests normales
- **Memoria**: 0 leaks reportados por Valgrind
- **Performance**: >30 FPS en mapas típicos
- **Code Quality**: Pasa Norminette sin errores

### Red Flags a Evitar:
- Segmentation faults durante uso normal
- Memory leaks detectables
- Texturas que no se muestran correctamente
- Controles que no responden
- Fish-eye effect visible
- Programa que no compila con flags requeridas

Este conjunto completo de tests y ejemplos asegura una implementación robusta y conforme a los requisitos del proyecto cub3D.