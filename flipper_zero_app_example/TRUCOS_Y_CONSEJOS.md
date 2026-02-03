# 💡 Trucos y Consejos para Desarrollo en Flipper Zero

Colección de trucos, consejos y soluciones a problemas comunes.

## 🚀 Inicio Rápido

### Configuración del Entorno

```bash
# Clonar firmware (¡importante el --recursive!)
git clone --recursive https://github.com/flipperdevices/flipperzero-firmware.git
cd flipperzero-firmware

# Primera compilación (instala dependencias)
./fbt

# Actualizar submódulos si es necesario
git submodule update --init --recursive
```

### Compilación Rápida

```bash
# Compilar solo tu app (rápido)
./fbt fap_nombre_app

# Compilar todas las apps externas
./fbt faps

# Limpiar y recompilar
./fbt -c fap_nombre_app

# Compilar y flashear firmware completo
./fbt flash_usb_full
```

## 🐛 Depuración

### Ver Logs en Tiempo Real

```bash
# Conectar CLI
./fbt cli

# En la consola, activar logs
log

# Filtrar por tag
log TAG

# Niveles de log
log_level debug
log_level info
log_level warn
log_level error
```

### Debugging Avanzado

```c
// Assert para validación
furi_assert(ptr != NULL);
furi_check(condicion);

// Breakpoint manual
furi_crash("Debug point");

// Contar recursos (detectar leaks)
FURI_LOG_I("TAG", "Malloc count: %zu", memmgr_get_alloc_count());
```

### Herramientas de Desarrollo

```bash
# Ver uso de memoria
./fbt cli
> free

# Ver procesos
> ps

# Información del sistema
> sysinfo

# Reiniciar
> reboot
```

## 🎨 UI/UX

### Paleta de Colores

El Flipper Zero tiene pantalla monocromática (blanco y negro), pero puedes simular "grises" con patterns:

```c
// Crear efecto de gris con líneas
for(int y = 0; y < altura; y += 2) {
    canvas_draw_line(canvas, x, y, x + ancho, y);
}

// Patrón de puntos
for(int y = 0; y < altura; y += 2) {
    for(int x_pos = x + (y % 4); x_pos < x + ancho; x_pos += 4) {
        canvas_draw_dot(canvas, x_pos, y);
    }
}
```

### Animaciones Suaves

```c
// Timer para animación a 30 FPS
#define ANIMATION_FPS 30
#define ANIMATION_INTERVAL (1000 / ANIMATION_FPS)

// En tu timer callback
static uint8_t frame = 0;
frame = (frame + 1) % MAX_FRAMES;
view_port_update(view_port);
```

### Fuentes y Tamaños

```c
// Tamaños de fuentes
FontPrimary     // 8px - Títulos
FontSecondary   // 7px - Texto normal
FontKeyboard    // 6px - Texto pequeño
FontBigNumbers  // 15px - Números grandes

// Medir texto
uint16_t width = canvas_string_width(canvas, "Texto");
uint8_t height = canvas_current_font_height(canvas);

// Centrar texto
uint8_t x = (128 - width) / 2;
canvas_draw_str(canvas, x, y, "Texto");

// O usar helper
canvas_draw_str_aligned(canvas, 64, 32, AlignCenter, AlignCenter, "Centrado");
```

## 💾 Almacenamiento

### Rutas Comunes

```c
// Tarjeta SD (externa) - usar para datos de usuario
#define APP_DATA_PATH EXT_PATH("apps_data/mi_app")
#define CONFIG_PATH EXT_PATH("apps_data/mi_app/config.txt")

// Memoria interna - solo para datos críticos
#define INT_DATA_PATH INT_PATH("mi_app")

// Rutas de sistema
ANY_PATH("logs/mi_app.log")  // Intenta externa primero, luego interna
```

### Manejo Robusto de Archivos

```c
bool save_data_safe(const char* path, void* data, size_t size) {
    // Crear archivo temporal
    FuriString* temp_path = furi_string_alloc();
    furi_string_printf(temp_path, "%s.tmp", path);
    
    Storage* storage = furi_record_open(RECORD_STORAGE);
    File* file = storage_file_alloc(storage);
    
    bool success = false;
    
    // Escribir a temporal
    if(storage_file_open(file, furi_string_get_cstr(temp_path), 
                         FSAM_WRITE, FSOM_CREATE_ALWAYS)) {
        if(storage_file_write(file, data, size) == size) {
            storage_file_close(file);
            
            // Renombrar temporal a final (atómico)
            if(storage_common_rename(storage, 
                                    furi_string_get_cstr(temp_path), 
                                    path) == FSE_OK) {
                success = true;
            }
        }
    }
    
    storage_file_free(file);
    furi_record_close(RECORD_STORAGE);
    furi_string_free(temp_path);
    
    return success;
}
```

### Verificar Espacio Disponible

```c
Storage* storage = furi_record_open(RECORD_STORAGE);

uint64_t total_space, free_space;
storage_common_fs_info(storage, "/ext", &total_space, &free_space);

FURI_LOG_I("TAG", "Espacio libre: %llu bytes", free_space);

furi_record_close(RECORD_STORAGE);
```

## ⚡ Optimización

### Reducir Uso de Memoria

```c
// Usar stack en lugar de heap para datos pequeños
char buffer[64];  // Stack (rápido)
// vs
char* buffer = malloc(64);  // Heap (lento, necesita free)

// Usar constantes para strings
static const char* const MENU_ITEMS[] = {
    "Opción 1",
    "Opción 2",
    "Opción 3",
};

// Liberar recursos inmediatamente
{
    FuriString* temp = furi_string_alloc();
    // usar temp
    furi_string_free(temp);
} // temp liberado aquí
```

### Optimizar Dibujo

```c
// Evitar redibujar todo en cada frame
static int last_value = -1;
if(value != last_value) {
    // Solo redibujar si cambió
    last_value = value;
    view_port_update(view_port);
}

// Usar buffering manual para animaciones complejas
static uint8_t framebuffer[128 * 64 / 8];
// Dibujar en framebuffer
// Copiar a canvas de una vez
canvas_draw_bitmap(canvas, 0, 0, 128, 64, framebuffer);
```

### Reducir Consumo de Batería

```c
// Usar delays apropiados en bucles
while(running) {
    // Procesar eventos con timeout
    if(furi_message_queue_get(queue, &event, 100) == FuriStatusOk) {
        // Procesar evento
    }
    // El timeout permite que el CPU entre en sleep
}

// Apagar retroiluminación cuando no se usa
notification_message(notifications, &sequence_display_backlight_off);

// Reactivarla al recibir entrada
notification_message(notifications, &sequence_display_backlight_on);
```

## 🔒 Seguridad y Validación

### Validar Entradas

```c
// Siempre validar punteros
furi_assert(ptr != NULL);

// Validar rangos
if(index >= 0 && index < MAX_ITEMS) {
    // Usar index
}

// Validar tamaños de buffer
size_t len = strlen(input);
if(len < sizeof(buffer)) {
    strncpy(buffer, input, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';
}
```

### Prevenir Leaks de Memoria

```c
// Patrón RAII (Resource Acquisition Is Initialization)
void process_data() {
    Storage* storage = furi_record_open(RECORD_STORAGE);
    File* file = storage_file_alloc(storage);
    char* buffer = malloc(1024);
    
    // ... usar recursos ...
    
    // Limpiar en orden inverso
    free(buffer);
    storage_file_free(file);
    furi_record_close(RECORD_STORAGE);
}

// Usar goto para limpieza en caso de errores
bool complex_operation() {
    Storage* storage = NULL;
    File* file = NULL;
    bool result = false;
    
    storage = furi_record_open(RECORD_STORAGE);
    if(!storage) goto cleanup;
    
    file = storage_file_alloc(storage);
    if(!file) goto cleanup;
    
    // ... operaciones ...
    
    result = true;
    
cleanup:
    if(file) storage_file_free(file);
    if(storage) furi_record_close(RECORD_STORAGE);
    return result;
}
```

## 🎯 Patrones de Diseño

### Singleton para Estado Global

```c
typedef struct {
    int counter;
    bool initialized;
} AppState;

static AppState* instance = NULL;

AppState* app_state_get() {
    if(!instance) {
        instance = malloc(sizeof(AppState));
        instance->counter = 0;
        instance->initialized = true;
    }
    return instance;
}

void app_state_free() {
    if(instance) {
        free(instance);
        instance = NULL;
    }
}
```

### Observer Pattern para Eventos

```c
typedef void (*EventCallback)(void* context, uint32_t event);

typedef struct {
    EventCallback callback;
    void* context;
} Observer;

typedef struct {
    Observer observers[10];
    uint8_t observer_count;
} EventManager;

void event_manager_subscribe(EventManager* mgr, EventCallback cb, void* ctx) {
    if(mgr->observer_count < 10) {
        mgr->observers[mgr->observer_count].callback = cb;
        mgr->observers[mgr->observer_count].context = ctx;
        mgr->observer_count++;
    }
}

void event_manager_notify(EventManager* mgr, uint32_t event) {
    for(uint8_t i = 0; i < mgr->observer_count; i++) {
        mgr->observers[i].callback(mgr->observers[i].context, event);
    }
}
```

## 🧪 Testing

### Simular en Desktop

```bash
# Compilar para PC
./fbt launch APPSRC=applications_user/mi_app

# Con debugger
./fbt launch_app APPSRC=applications_user/mi_app DEBUG=1
```

### Unit Tests

```c
// Crear test
// applications_user/mi_app/test/mi_app_test.c

#include <furi.h>
#include "../mi_app.h"

void test_suma() {
    furi_check(suma(2, 2) == 4);
}

void mi_app_test() {
    test_suma();
    FURI_LOG_I("Test", "Todos los tests pasaron");
}
```

## 📦 Distribución

### Crear Release

```bash
# Compilar release
./fbt fap_nombre_app COMPACT=1

# El .fap estará optimizado para tamaño
```

### Metadata para la App

```python
# application.fam
App(
    appid="mi_app",
    name="Mi App Increíble",
    apptype=FlipperAppType.EXTERNAL,
    entry_point="mi_app_main",
    stack_size=2 * 1024,
    
    # Metadata importante
    fap_category="Tools",  # Aparecerá en esta categoría
    fap_icon="mi_app_10px.png",  # Icono 10x10
    fap_description="Descripción corta y clara",
    fap_author="Tu Nombre o GitHub",
    fap_weburl="https://github.com/usuario/repo",
    fap_version="1.0",
    
    # Dependencias
    requires=["storage", "notification"],
    
    # Assets
    fap_icon_assets="icons",  # Carpeta con iconos
)
```

## 🎨 Iconos

### Crear Iconos

```bash
# Los iconos deben ser PNG 1-bit (B/N)
# Tamaños comunes: 10x10 (app icon), custom para UI

# Convertir con ImageMagick
convert icon.png -monochrome -depth 1 icon_1bit.png

# El sistema de build los convertirá automáticamente
```

### Usar Iconos en Código

```c
// Los iconos se generan automáticamente con prefijo I_
canvas_draw_icon(canvas, x, y, &I_NombreIcon_10px);
```

## 🔧 Solución de Problemas Comunes

### "Symbol not found" al compilar

```bash
# Limpiar y recompilar
./fbt -c
./fbt fap_nombre_app
```

### App no aparece en el menú

- Verificar `fap_category` en application.fam
- Verificar que el .fap esté en la carpeta correcta
- Reiniciar Flipper Zero

### App crashea al iniciar

- Verificar que todos los punteros estén inicializados
- Revisar el tamaño del stack en application.fam
- Ver logs con `./fbt cli` y `log`

### Pantalla parpadea

- Estás llamando `view_port_update()` muy frecuente
- Usar timer con FPS limitado

### Consumo alto de batería

- Verificar que no haya bucles ocupados (busy loops)
- Usar delays apropiados
- Apagar hardware no usado (LED, retroiluminación)

## 📚 Recursos de la Comunidad

### Apps Populares para Estudiar

1. **Calculator** - GUI simple
2. **GPIO Reader** - Uso de GPIO
3. **Music Player** - Audio
4. **Snake Game** - Juegos
5. **File Browser** - Sistema de archivos

### Firmwares Alternativos

- **Momentum** - Funcionalidades extra
- **Unleashed** - Más libertad
- **Xtreme** - Características avanzadas

Estudiar estos firmwares puede enseñarte mucho sobre desarrollo avanzado.

## 🎓 Siguiente Nivel

### APIs Avanzadas para Explorar

1. **Bluetooth** - Comunicación BLE
2. **USB** - Emulación HID, Serial
3. **Expansion Modules** - Hardware externo
4. **Protocols** - Sub-GHz personalizado, NFC
5. **Crypto** - Encriptación, hashing

### Proyectos Desafiantes

- 🎮 Emulador de consola retro
- 📡 Scanner multi-protocolo
- 🔐 Gestor de contraseñas
- 📱 Cliente de mensajería
- 🤖 Framework de automatización

## 💬 Obtener Ayuda

1. **Discord oficial** - Comunidad activa
2. **GitHub Issues** - Bugs y preguntas técnicas
3. **Foro** - Discusiones extensas
4. **Reddit** - Compartir proyectos

Recuerda: ¡No hay preguntas tontas! La comunidad de Flipper Zero es muy acogedora.

---

## 🌟 Contribuir a Esta Guía

¿Encontraste un truco útil? ¡Compártelo!

---

<p align="center">
  💡 Sigue aprendiendo y experimentando - ¡El límite es tu creatividad!
</p>
