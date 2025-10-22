# cub3D - Checklist Completo

## 1. Diseño y Análisis
- [ ] **Definir Especificaciones**
  - [x] Requisitos funcionales y no funcionales
  - [ ] Lista de controles y eventos (WASD, flechas, ESC, etc.)
  - [ ] Comportamiento esperado del ray-casting
  - [ ] Especificaciones de formato del archivo .cub
- [ ] **Planificación de la Arquitectura**
  - [x] Diagrama de flujo general del programa
  - [ ] Estructura modular: parsing, ray-casting, renderizado, eventos
  - [ ] Definir estructuras de datos principales (mapa, jugador, texturas)
- [ ] **Análisis de Casos de Uso**
  - [x] Ejemplos de archivos .cub válidos e inválidos
  - [x] Escenarios de error (texturas inexistentes, mapas abiertos, etc.)
  - [ ] Testing con diferentes configuraciones de mapa

## 2. Configuración del Proyecto
- [x] Inicializar repositorio Git
- [x] Configurar Makefile con reglas obligatorias (all, clean, fclean, re, bonus)
- [x] Configurar flags de compilación (-Wall, -Wextra, -Werror)
- [ ] Configurar enlace con libft, miniLibX y libmath (-lm)
- [ ] Establecer estructura de directorios
- [x] Crear documentación inicial (README)

## 3. Configuración de miniLibX
- [x] **Instalación y Configuración**
  - [x] Instalar miniLibX en el sistema o compilar desde fuentes
  - [x] Verificar compatibilidad y funciones disponibles
  - [x] Crear programa de test básico (ventana + pixel)
- [ ] **Funciones Básicas**
  - [ ] Inicialización: `mlx_init()`
  - [ ] Ventana: `mlx_new_window()`
  - [ ] Imagen: `mlx_new_image()`, `mlx_get_data_addr()`
  - [ ] Eventos: `mlx_hook()`, `mlx_loop()`
  - [ ] Cleanup: `mlx_destroy_image()`, `mlx_destroy_window()`

## 4. Implementación del Parser
- [ ] **Diseño del Parser**
  - [x] Estructura para almacenar información del .cub
  - [ ] Enum para tipos de elementos (texturas, colores, mapa)
- [ ] **Parsing de Texturas**
  - [x] Identificar líneas NO, SO, WE, EA
  - [ ] Validar formato: identificador + ruta
  - [ ] Verificar que los archivos existen
  - [ ] Almacenar rutas en estructura
- [x] **Parsing de Colores**
  - [x] Identificar líneas F (floor) y C (ceiling)
  - [x] Validar formato RGB: R,G,B (0-255)
  - [x] Convertir a formato interno (int o struct)
- [ ] **Parsing de Mapa**
  - [ ] Identificar inicio del mapa (después de texturas/colores)
  - [ ] Leer líneas hasta EOF
  - [ ] Almacenar en array 2D o lista
  - [ ] Manejar espacios y líneas vacías
- [ ] **Validación y Errores**
  - [ ] Detectar elementos duplicados o faltantes
  - [ ] Validar orden de elementos (mapa al final)
  - [ ] Mostrar "Error\n" + mensaje descriptivo
- [ ] **Tests del Parser**
  - [ ] Archivos válidos con diferentes configuraciones
  - [ ] Archivos con errores (elementos faltantes, formato incorrecto)

## 5. Validación del Mapa
- [x] **Análisis Básico**
  - [x] Verificar caracteres válidos (0, 1, N, S, E, W, espacios)
  - [x] Encontrar posición inicial del jugador (N, S, E, W)
  - [x] Verificar que hay exactamente una posición inicial
- [ ] **Validación de Cierre**
  - [ ] Implementar flood-fill o algoritmo similar
  - [ ] Verificar que todos los espacios accesibles están rodeados de muros
  - [ ] Detectar "agujeros" en los bordes del mapa
- [ ] **Gestión de Espacios**
  - [ ] Decidir cómo tratar espacios en el mapa
  - [ ] Implementar lógica consistente para espacios
- [ ] **Tests de Validación**
  - [ ] Mapas válidos cerrados
  - [ ] Mapas inválidos (abiertos, sin jugador, múltiples jugadores)

## 6. Sistema de Texturas
- [ ] **Carga de Texturas**
  - [ ] Usar `mlx_xpm_file_to_image()` o función equivalente
  - [ ] Obtener datos de imagen con `mlx_get_data_addr()`
  - [ ] Almacenar ancho, alto y datos de píxeles
  - [ ] Manejar errores de carga
- [ ] **Gestión de Texturas**
  - [ ] Estructura para almacenar múltiples texturas
  - [ ] Funciones para obtener píxeles de texturas
  - [ ] Sistema de identificación por orientación (N, S, E, W)
- [ ] **Tests de Texturas**
  - [ ] Cargar texturas de diferentes formatos (.xpm recomendado)
  - [ ] Verificar correcta carga y acceso a datos

## 7. Inicialización del Jugador
- [ ] **Estructura del Jugador**
  - [ ] Posición (x, y) en coordenadas del mapa
  - [ ] Vector de dirección (dirX, dirY)
  - [ ] Plano de cámara (planeX, planeY)
- [ ] **Configuración Inicial**
  - [ ] Extraer posición del mapa (N, S, E, W)
  - [ ] Configurar orientación inicial según carácter
  - [ ] Calcular vectores de dirección y plano
- [ ] **Funciones de Movimiento**
  - [ ] Movimiento hacia adelante/atrás
  - [ ] Movimiento lateral (strafing)
  - [ ] Rotación izquierda/derecha
  - [ ] Validación de límites del mapa

## 8. Motor de Ray-casting
- [ ] **Algoritmo Básico**
  - [ ] Configurar loop para cada columna de la pantalla
  - [ ] Calcular dirección del rayo por columna
  - [ ] Implementar algoritmo DDA (Digital Differential Analyzer)
- [ ] **Detección de Intersecciones**
  - [ ] Calcular paso del rayo en X e Y
  - [ ] Avanzar el rayo hasta colisionar con muro
  - [ ] Determinar qué lado del muro fue impactado
- [ ] **Cálculo de Distancias**
  - [ ] Calcular distancia perpendicular (evitar fish-eye)
  - [ ] Calcular altura del muro en pantalla
  - [ ] Determinar píxeles de inicio y fin del muro
- [ ] **Aplicación de Texturas**
  - [ ] Calcular coordenada de textura X
  - [ ] Mapear altura del muro a coordenadas Y de textura
  - [ ] Obtener color de píxel correspondiente
- [ ] **Tests de Ray-casting**
  - [ ] Verificar correcta detección de muros
  - [ ] Comprobar perspectiva y distorsiones
  - [ ] Testear con diferentes orientaciones

## 9. Sistema de Renderizado
- [ ] **Buffer de Imagen**
  - [ ] Crear imagen con `mlx_new_image()`
  - [ ] Obtener puntero al buffer de píxeles
  - [ ] Implementar función para establecer píxeles
- [ ] **Renderizado de Suelo y Techo**
  - [ ] Aplicar color sólido a mitad inferior (suelo)
  - [ ] Aplicar color sólido a mitad superior (techo)
- [ ] **Renderizado de Muros**
  - [ ] Para cada columna, dibujar muro con textura
  - [ ] Aplicar textura correcta según orientación
  - [ ] Manejar diferentes alturas de muro
- [ ] **Optimizaciones**
  - [ ] Limitar cálculos innecesarios
  - [ ] Reutilizar cálculos comunes
  - [ ] Buffer de profundidad si es necesario (sprites)
- [ ] **Tests de Renderizado**
  - [ ] Verificar correcta aplicación de texturas
  - [ ] Comprobar colores de suelo y techo
  - [ ] Testear con diferentes resoluciones

## 10. Sistema de Eventos
- [ ] **Configuración de Eventos**
  - [ ] Configurar hooks de teclado con `mlx_hook()`
  - [ ] Configurar evento de cierre de ventana
  - [ ] Configurar loop principal con `mlx_loop()`
- [ ] **Eventos de Teclado**
  - [ ] Tecla W: mover hacia adelante
  - [ ] Tecla S: mover hacia atrás
  - [ ] Tecla A: mover hacia la izquierda
  - [ ] Tecla D: mover hacia la derecha
  - [ ] Flecha izquierda: rotar hacia la izquierda
  - [ ] Flecha derecha: rotar hacia la derecha
  - [ ] Tecla ESC: cerrar programa
- [ ] **Eventos de Ventana**
  - [ ] Botón de cierre (X): terminar programa limpiamente
  - [ ] Mantener ventana responsive
- [ ] **Tests de Eventos**
  - [ ] Verificar respuesta a todas las teclas
  - [ ] Comprobar suavidad de movimiento
  - [ ] Testear cierre correcto del programa

## 11. Game Loop Principal
- [ ] **Estructura del Loop**
  - [ ] Bucle principal que no bloquee eventos
  - [ ] Procesamiento de input
  - [ ] Actualización de estado del juego
  - [ ] Renderizado de frame
- [ ] **Gestión de Tiempo**
  - [ ] Control de frame rate si es necesario
  - [ ] Movimiento suave independiente del frame rate
- [ ] **Sincronización**
  - [ ] Coordinar input, lógica y renderizado
  - [ ] Evitar condiciones de carrera
- [ ] **Tests del Game Loop**
  - [ ] Verificar fluidez del movimiento
  - [ ] Comprobar respuesta inmediata a input
  - [ ] Testear estabilidad a largo plazo

## 12. Gestión de Memoria
- [ ] **Liberación de Recursos**
  - [ ] Liberar texturas cargadas
  - [ ] Liberar estructuras de mapa
  - [ ] Liberar arrays dinámicos
  - [ ] Destruir ventana e imágenes
- [ ] **Detección de Leaks**
  - [ ] Configurar y usar Valgrind
  - [ ] Crear funciones de cleanup centralizadas
  - [ ] Testear diferentes escenarios de salida
- [ ] **Manejo de Errores**
  - [ ] Cleanup adecuado en casos de error
  - [ ] Evitar double-free y invalid reads
- [ ] **Tests de Memoria**
  - [ ] Ejecutar con Valgrind sin errores
  - [ ] Testear múltiples inicializaciones/cleanups
  - [ ] Verificar cleanup en todos los exit points

## 13. Integración y Tests Completos
- [ ] **Tests de Integración**
  - [ ] Probar con archivos .cub complejos
  - [ ] Testear movimiento en mapas grandes
  - [ ] Verificar rendimiento en escenarios diversos
- [ ] **Tests de Edge Cases**
  - [ ] Archivos .cub malformados
  - [ ] Texturas inexistentes o corruptas
  - [ ] Mapas con formas irregulares
  - [ ] Comportamiento en esquinas y bordes
- [ ] **Tests de Usabilidad**
  - [ ] Controles intuitivos y responsivos
  - [ ] Mensajes de error claros
  - [ ] Comportamiento predecible

## 14. Parte Bonus (Opcional)
- [ ] **Colisiones con Muros**
  - [ ] Detectar colisiones antes del movimiento
  - [ ] Permitir deslizamiento suave contra muros
  - [ ] Mantener distancia mínima de muros
- [ ] **Sistema de Minimap**
  - [ ] Renderizar vista superior del mapa
  - [ ] Mostrar posición actual del jugador
  - [ ] Indicar orientación con flecha o punto
  - [ ] Escalar apropiadamente
- [ ] **Puertas Interactivas**
  - [ ] Añadir carácter de puerta al parser ('D')
  - [ ] Estado abierto/cerrado de puertas
  - [ ] Interacción con tecla (ej: barra espaciadora)
  - [ ] Animación de apertura/cierre
- [ ] **Sprites Animados**
  - [ ] Sistema de sprites 2D en mundo 3D
  - [ ] Ordenamiento por profundidad
  - [ ] Animaciones frame-based
  - [ ] Detección de sprites visibles
- [ ] **Control con Ratón**
  - [ ] Capturar movimiento del ratón
  - [ ] Convertir a rotación de cámara
  - [ ] Sensibilidad configurable
  - [ ] Ocultar cursor durante juego
- [ ] **Tests de Bonus**
  - [ ] Verificar cada feature bonus independientemente
  - [ ] Comprobar compatibilidad entre features
  - [ ] Testear rendimiento con todos los bonus activos

## 15. Optimización y Pulido
- [ ] **Optimización de Rendimiento**
  - [ ] Profiling de funciones críticas
  - [ ] Optimizar cálculos de ray-casting
  - [ ] Reducir calls innecesarias a funciones gráficas
  - [ ] Cache de cálculos frecuentes
- [ ] **Mejoras de Código**
  - [ ] Refactoring para mejor legibilidad
  - [ ] Eliminación de código duplicado
  - [ ] Comentarios claros y documentación
  - [ ] Consistencia en naming conventions
- [ ] **Pulido Visual**
  - [ ] Verificar que no hay artifacts visuales
  - [ ] Suavizar movimiento y rotación
  - [ ] Ajustar colores y texturas si es necesario

## 16. Documentación y Preparación para Entrega
- [ ] **Documentación de Código**
  - [ ] Comentarios en funciones complejas
  - [ ] Headers con descripciones de módulos
  - [ ] Documentar algoritmos no obvios
- [ ] **README Completo**
  - [ ] Instrucciones de compilación
  - [ ] Descripción del proyecto
  - [ ] Ejemplos de uso
  - [ ] Controles del juego
  - [ ] Formato de archivos .cub
- [ ] **Archivos de Ejemplo**
  - [ ] Crear varios archivos .cub de ejemplo
  - [ ] Incluir texturas de ejemplo
  - [ ] Mapas de diferentes complejidades

## 17. Revisión Final y Testing
- [ ] **Code Review**
  - [ ] Verificar cumplimiento de Norminette
  - [ ] Revisar todas las funciones autorizadas
  - [ ] Comprobar límites de líneas por función (25)
- [ ] **Testing Exhaustivo**
  - [ ] Todos los casos de uso documentados
  - [ ] Verificar comportamiento en diferentes sistemas
  - [ ] Testear con archivos .cub del evaluador
- [ ] **Verificación de Requisitos**
  - [ ] Todas las funcionalidades obligatorias
  - [ ] Manejo correcto de errores
  - [ ] Compilación sin warnings
  - [ ] Sin memory leaks (Valgrind clean)
- [ ] **Preparación para Evaluación**
  - [ ] Preparar explicación del algoritmo de ray-casting
  - [ ] Conocer el código para poder modificarlo si se requiere
  - [ ] Tener ejemplos preparados para demostrar funcionalidades
