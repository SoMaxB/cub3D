# cub3D - Checklist Completo

## 1. Diseño y Análisis
- [x] **Definir Especificaciones**
  - [x] Requisitos funcionales y no funcionales
  - [x] Lista de controles y eventos (WASD, flechas, ESC, etc.)
  - [x] Comportamiento esperado del ray-casting
  - [x] Especificaciones de formato del archivo .cub
- [x] **Planificación de la Arquitectura**
  - [x] Diagrama de flujo general del programa
  - [x] Estructura modular: parsing, ray-casting, renderizado, eventos
  - [x] Definir estructuras de datos principales (mapa, jugador, texturas)
- [ ] **Análisis de Casos de Uso**
  - [x] Ejemplos de archivos .cub válidos e inválidos
  - [x] Escenarios de error (texturas inexistentes, mapas abiertos, etc.)
  - [ ] Testing con diferentes configuraciones de mapa

## 2. Configuración del Proyecto
- [x] Inicializar repositorio Git
- [x] Configurar Makefile con reglas obligatorias (all, clean, fclean, re, bonus)
- [x] Configurar flags de compilación (-Wall, -Wextra, -Werror)
- [x] Configurar enlace con libft, miniLibX y libmath (-lm)
- [x] Establecer estructura de directorios
- [x] Crear documentación inicial (README)

## 3. Configuración de miniLibX
- [x] **Instalación y Configuración**
  - [x] Instalar miniLibX en el sistema o compilar desde fuentes
  - [x] Verificar compatibilidad y funciones disponibles
  - [x] Crear programa de test básico (ventana + pixel)
- [x] **Funciones Básicas**
  - [x] Inicialización: `mlx_init()`
  - [x] Ventana: `mlx_new_window()`
  - [x] Imagen: `mlx_new_image()`, `mlx_get_data_addr()`
  - [x] Eventos: `mlx_hook()`, `mlx_loop()`
  - [x] Cleanup: `mlx_destroy_image()`, `mlx_destroy_window()`

## 4. Implementación del Parser
- [x] **Diseño del Parser**
  - [x] Estructura para almacenar información del .cub
  - [x] Enum para tipos de elementos (texturas, colores, mapa)
- [x] **Parsing de Texturas**
  - [x] Identificar líneas NO, SO, WE, EA
  - [x] Validar formato: identificador + ruta
  - [x] Verificar que los archivos existen
  - [x] Almacenar rutas en estructura
- [x] **Parsing de Colores**
  - [x] Identificar líneas F (floor) y C (ceiling)
  - [x] Validar formato RGB: R,G,B (0-255)
  - [x] Convertir a formato interno (int o struct)
- [x] **Parsing de Mapa**
  - [x] Identificar inicio del mapa (después de texturas/colores)
  - [x] Leer líneas hasta EOF
  - [x] Almacenar en array 2D o lista
  - [x] Manejar espacios y líneas vacías
- [x] **Validación y Errores**
  - [x] Detectar elementos duplicados o faltantes
  - [x] Validar orden de elementos (mapa al final)
  - [x] Mostrar "Error\n" + mensaje descriptivo
- [x] **Tests del Parser**
  - [x] Archivos válidos con diferentes configuraciones
  - [x] Archivos con errores (elementos faltantes, formato incorrecto)

## 5. Validación del Mapa
- [x] **Análisis Básico**
  - [x] Verificar caracteres válidos (0, 1, N, S, E, W, espacios)
  - [x] Encontrar posición inicial del jugador (N, S, E, W)
  - [x] Verificar que hay exactamente una posición inicial
- [x] **Validación de Cierre**
  - [x] Implementar flood-fill o algoritmo similar
  - [x] Verificar que todos los espacios accesibles están rodeados de muros
  - [x] Detectar "agujeros" en los bordes del mapa
- [x] **Gestión de Espacios**
  - [x] Decidir cómo tratar espacios en el mapa
  - [x] Implementar lógica consistente para espacios
- [x] **Tests de Validación**
  - [x] Mapas válidos cerrados
  - [x] Mapas inválidos (abiertos, sin jugador, múltiples jugadores)

## 6. Sistema de Texturas
- [x] **Carga de Texturas**
  - [x] Usar `mlx_xpm_file_to_image()` o función equivalente
  - [x] Obtener datos de imagen con `mlx_get_data_addr()`
  - [x] Almacenar ancho, alto y datos de píxeles
  - [x] Manejar errores de carga
- [x] **Gestión de Texturas**
  - [x] Estructura para almacenar múltiples texturas
  - [x] Funciones para obtener píxeles de texturas
  - [x] Sistema de identificación por orientación (N, S, E, W)
- [x] **Tests de Texturas**
  - [x] Cargar texturas de diferentes formatos (.xpm recomendado)
  - [x] Verificar correcta carga y acceso a datos

## 7. Inicialización del Jugador
- [x] **Estructura del Jugador**
  - [x] Posición (x, y) en coordenadas del mapa
  - [x] Vector de dirección (dirX, dirY)
  - [x] Plano de cámara (planeX, planeY)
- [x] **Configuración Inicial**
  - [x] Extraer posición del mapa (N, S, E, W)
  - [x] Configurar orientación inicial según carácter
  - [x] Calcular vectores de dirección y plano
- [x] **Funciones de Movimiento**
  - [x] Movimiento hacia adelante/atrás
  - [x] Movimiento lateral (strafing)
  - [x] Rotación izquierda/derecha
  - [x] Validación de límites del mapa

## 8. Motor de Ray-casting
- [x] **Algoritmo Básico**
  - [x] Configurar loop para cada columna de la pantalla
  - [x] Calcular dirección del rayo por columna
  - [x] Implementar algoritmo DDA (Digital Differential Analyzer)
- [x] **Detección de Intersecciones**
  - [x] Calcular paso del rayo en X e Y
  - [x] Avanzar el rayo hasta colisionar con muro
  - [x] Determinar qué lado del muro fue impactado
- [x] **Cálculo de Distancias**
  - [x] Calcular distancia perpendicular (evitar fish-eye)
  - [x] Calcular altura del muro en pantalla
  - [x] Determinar píxeles de inicio y fin del muro
- [x] **Aplicación de Texturas**
  - [x] Calcular coordenada de textura X
  - [x] Mapear altura del muro a coordenadas Y de textura
  - [x] Obtener color de píxel correspondiente
- [x] **Tests de Ray-casting**
  - [x] Verificar correcta detección de muros
  - [x] Comprobar perspectiva y distorsiones
  - [x] Testear con diferentes orientaciones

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
  - [ ] Configurar loop principal con `mlx_loop()`
- [ ] **Eventos de Teclado**
  - [ ] Configurar evento de cierre de ventana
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
