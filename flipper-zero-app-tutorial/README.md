# Guía Completa: Cómo Crear tu Propia Aplicación para Flipper Zero

## Índice
1. [Introducción](#introducción)
2. [Requisitos Previos](#requisitos-previos)
3. [Configuración del Entorno de Desarrollo](#configuración-del-entorno-de-desarrollo)
4. [Estructura de una Aplicación](#estructura-de-una-aplicación)
5. [Tu Primera Aplicación](#tu-primera-aplicación)
6. [APIs Principales](#apis-principales)
7. [Compilación e Instalación](#compilación-e-instalación)
8. [Ejemplos Avanzados](#ejemplos-avanzados)
9. [Recursos Adicionales](#recursos-adicionales)

---

## Introducción

Flipper Zero es un dispositivo multifuncional portátil diseñado para interactuar con sistemas de control de acceso, RFID, protocolos de radio, infrarrojo, GPIO y más. Las aplicaciones (FAP - Flipper Application Package) se desarrollan en **C** utilizando el SDK oficial.

### Tipos de Aplicaciones

- **FAP (Flipper Application Package)**: Aplicaciones externas que se cargan desde la tarjeta SD
- **Aplicaciones integradas**: Forman parte del firmware principal
- **Plugins**: Extensiones para funcionalidades existentes

---

## Requisitos Previos

### Hardware
- Flipper Zero con firmware actualizado
- Tarjeta microSD (recomendado 32GB o más)
- Cable USB-C

### Software
- **Sistema Operativo**: Linux (recomendado), macOS, o Windows con WSL2
- **Git**: Para clonar el firmware
- **Python 3.8+**: Requerido por el sistema de compilación
- **Toolchain ARM**: Se instala automáticamente con el SDK

---

## Configuración del Entorno de Desarrollo

### Paso 1: Clonar el Firmware Oficial

```bash
# Clonar el repositorio oficial
git clone --recursive https://github.com/flipperdevices/flipperzero-firmware.git
cd flipperzero-firmware

# Actualizar submódulos
git submodule update --init --recursive
```

### Paso 2: Instalar el Toolchain

```bash
# El script FBT (Flipper Build Tool) instalará todo automáticamente
./fbt

# En Windows (PowerShell)
.\fbt.cmd
```

### Paso 3: Verificar la Instalación

```bash
# Compilar el firmware completo para verificar
./fbt firmware_all

# O compilar solo las aplicaciones externas
./fbt fap_dist
```

---

## Estructura de una Aplicación

Una aplicación FAP típica tiene la siguiente estructura:

```
mi_aplicacion/
├── application.fam      # Manifiesto de la aplicación
├── mi_aplicacion.c      # Código fuente principal
├── mi_aplicacion.h      # Headers (opcional)
├── icons/               # Iconos de la aplicación
│   └── mi_icono_10x10.png
├── images/              # Imágenes adicionales
└── README.md            # Documentación
```

### Archivo application.fam

Este archivo define los metadatos de tu aplicación:

```python
App(
    appid="mi_aplicacion",
    name="Mi Aplicación",
    apptype=FlipperAppType.EXTERNAL,
    entry_point="mi_aplicacion_app",
    requires=["gui"],
    stack_size=2 * 1024,
    fap_icon="icons/mi_icono_10x10.png",
    fap_category="Tools",
    fap_author="Tu Nombre",
    fap_version="1.0",
    fap_description="Descripción de mi aplicación",
)
```

---

## Tu Primera Aplicación

Vamos a crear una aplicación simple que muestra "¡Hola Flipper!" en la pantalla.

### Código Completo (mi_primera_app.c)

```c
#include <furi.h>
#include <furi_hal.h>
#include <gui/gui.h>
#include <input/input.h>
#include <stdlib.h>

// Estructura para almacenar el estado de la aplicación
typedef struct {
    FuriMessageQueue* event_queue;  // Cola de eventos
    ViewPort* view_port;            // Puerto de vista
    Gui* gui;                       // Interfaz gráfica
    bool running;                   // Estado de ejecución
    int contador;                   // Contador de ejemplo
} MiApp;

// Función de renderizado - dibuja en la pantalla
static void mi_app_draw_callback(Canvas* canvas, void* context) {
    MiApp* app = context;
    
    // Limpiar el canvas
    canvas_clear(canvas);
    
    // Configurar la fuente
    canvas_set_font(canvas, FontPrimary);
    
    // Dibujar texto centrado
    canvas_draw_str_aligned(
        canvas, 
        64,  // X (centro de pantalla 128px)
        20,  // Y
        AlignCenter, 
        AlignCenter, 
        "¡Hola Flipper!"
    );
    
    // Mostrar el contador
    canvas_set_font(canvas, FontSecondary);
    
    char buffer[32];
    snprintf(buffer, sizeof(buffer), "Contador: %d", app->contador);
    canvas_draw_str_aligned(canvas, 64, 35, AlignCenter, AlignCenter, buffer);
    
    // Instrucciones
    canvas_draw_str_aligned(canvas, 64, 50, AlignCenter, AlignCenter, "Arriba/Abajo: +/-");
    canvas_draw_str_aligned(canvas, 64, 60, AlignCenter, AlignCenter, "Atras: Salir");
}

// Función de entrada - maneja los botones
static void mi_app_input_callback(InputEvent* input_event, void* context) {
    MiApp* app = context;
    furi_message_queue_put(app->event_queue, input_event, FuriWaitForever);
}

// Función principal de la aplicación
int32_t mi_primera_app(void* p) {
    UNUSED(p);
    
    // Reservar memoria para la aplicación
    MiApp* app = malloc(sizeof(MiApp));
    app->running = true;
    app->contador = 0;
    
    // Crear la cola de eventos
    app->event_queue = furi_message_queue_alloc(8, sizeof(InputEvent));
    
    // Configurar el viewport
    app->view_port = view_port_alloc();
    view_port_draw_callback_set(app->view_port, mi_app_draw_callback, app);
    view_port_input_callback_set(app->view_port, mi_app_input_callback, app);
    
    // Registrar el viewport con la GUI
    app->gui = furi_record_open(RECORD_GUI);
    gui_add_view_port(app->gui, app->view_port, GuiLayerFullscreen);
    
    // Bucle principal
    InputEvent event;
    while(app->running) {
        // Esperar evento con timeout de 100ms
        if(furi_message_queue_get(app->event_queue, &event, 100) == FuriStatusOk) {
            // Procesar solo cuando se presiona el botón
            if(event.type == InputTypePress || event.type == InputTypeRepeat) {
                switch(event.key) {
                    case InputKeyUp:
                        app->contador++;
                        break;
                    case InputKeyDown:
                        app->contador--;
                        break;
                    case InputKeyOk:
                        // Acción del botón central
                        app->contador = 0;
                        break;
                    case InputKeyBack:
                        app->running = false;
                        break;
                    default:
                        break;
                }
            }
        }
        
        // Actualizar la pantalla
        view_port_update(app->view_port);
    }
    
    // Limpieza
    gui_remove_view_port(app->gui, app->view_port);
    furi_record_close(RECORD_GUI);
    view_port_free(app->view_port);
    furi_message_queue_free(app->event_queue);
    free(app);
    
    return 0;
}
```

---

## APIs Principales

### 1. GUI (Interfaz Gráfica)

```c
#include <gui/gui.h>
#include <gui/canvas.h>

// Funciones de dibujo
canvas_clear(canvas);                              // Limpiar pantalla
canvas_draw_str(canvas, x, y, "texto");           // Dibujar texto
canvas_draw_line(canvas, x1, y1, x2, y2);         // Dibujar línea
canvas_draw_frame(canvas, x, y, width, height);   // Dibujar rectángulo
canvas_draw_box(canvas, x, y, width, height);     // Rectángulo relleno
canvas_draw_circle(canvas, x, y, radius);         // Dibujar círculo

// Fuentes disponibles
canvas_set_font(canvas, FontPrimary);      // Fuente principal (grande)
canvas_set_font(canvas, FontSecondary);    // Fuente secundaria (pequeña)
canvas_set_font(canvas, FontKeyboard);     // Fuente de teclado
canvas_set_font(canvas, FontBigNumbers);   // Números grandes
```

### 2. Input (Entrada de Usuario)

```c
#include <input/input.h>

// Teclas disponibles
InputKeyUp      // Botón arriba
InputKeyDown    // Botón abajo
InputKeyLeft    // Botón izquierda
InputKeyRight   // Botón derecha
InputKeyOk      // Botón central
InputKeyBack    // Botón atrás

// Tipos de evento
InputTypePress   // Presión inicial
InputTypeRelease // Soltar botón
InputTypeShort   // Presión corta
InputTypeLong    // Presión larga
InputTypeRepeat  // Repetición (mantener presionado)
```

### 3. Almacenamiento

```c
#include <storage/storage.h>

// Abrir almacenamiento
Storage* storage = furi_record_open(RECORD_STORAGE);

// Escribir archivo
File* file = storage_file_alloc(storage);
if(storage_file_open(file, "/ext/mi_archivo.txt", FSAM_WRITE, FSOM_CREATE_ALWAYS)) {
    storage_file_write(file, "Hola", 4);
    storage_file_close(file);
}
storage_file_free(file);

// Cerrar almacenamiento
furi_record_close(RECORD_STORAGE);
```

### 4. Notificaciones

```c
#include <notification/notification_messages.h>

// Obtener servicio de notificaciones
NotificationApp* notifications = furi_record_open(RECORD_NOTIFICATION);

// Reproducir sonido
notification_message(notifications, &sequence_success);
notification_message(notifications, &sequence_error);

// Vibrar
notification_message(notifications, &sequence_single_vibro);

// LED
notification_message(notifications, &sequence_blink_blue_100);

furi_record_close(RECORD_NOTIFICATION);
```

### 5. Sub-GHz (Radio)

```c
#include <lib/subghz/subghz.h>

// Para transmisión/recepción de radio
// Requiere configuración avanzada y conocimiento de protocolos
```

### 6. Infrarrojo

```c
#include <infrared.h>

// Para control de dispositivos IR
// Soporta protocolos como NEC, Samsung, RC5, RC6, etc.
```

### 7. GPIO

```c
#include <furi_hal_gpio.h>

// Configurar pin como salida
furi_hal_gpio_init_simple(&gpio_ext_pa7, GpioModeOutputPushPull);

// Escribir valor
furi_hal_gpio_write(&gpio_ext_pa7, true);  // HIGH
furi_hal_gpio_write(&gpio_ext_pa7, false); // LOW

// Leer pin
bool value = furi_hal_gpio_read(&gpio_ext_pa7);
```

---

## Compilación e Instalación

### Compilar tu Aplicación

```bash
# Desde el directorio del firmware
cd flipperzero-firmware

# Copiar tu app a applications_user/
cp -r mi_primera_app applications_user/

# Compilar solo tu aplicación
./fbt fap_mi_primera_app

# O compilar todas las apps externas
./fbt fap_dist
```

### Instalar en Flipper Zero

**Método 1: USB**
```bash
# Compilar e instalar directamente
./fbt launch_app APPSRC=applications_user/mi_primera_app
```

**Método 2: Tarjeta SD**
1. Compila con `./fbt fap_mi_primera_app`
2. Copia el archivo `.fap` generado a `/ext/apps/` en tu SD
3. El archivo estará en `build/f7-firmware-D/.extapps/mi_primera_app.fap`

**Método 3: qFlipper**
1. Abre qFlipper
2. Ve a "File Manager"
3. Navega a SD Card → apps
4. Arrastra tu archivo `.fap`

---

## Ejemplos Avanzados

### Ejemplo: Aplicación con Menú

```c
#include <furi.h>
#include <gui/gui.h>
#include <gui/view_dispatcher.h>
#include <gui/modules/submenu.h>

typedef struct {
    Gui* gui;
    ViewDispatcher* view_dispatcher;
    Submenu* submenu;
} MenuApp;

// Callbacks del menú
static void menu_callback(void* context, uint32_t index) {
    UNUSED(context);
    // Manejar selección del menú según index
}

int32_t menu_app(void* p) {
    UNUSED(p);
    
    MenuApp* app = malloc(sizeof(MenuApp));
    
    // Inicializar
    app->gui = furi_record_open(RECORD_GUI);
    app->view_dispatcher = view_dispatcher_alloc();
    app->submenu = submenu_alloc();
    
    // Agregar items al menú
    submenu_add_item(app->submenu, "Opción 1", 0, menu_callback, app);
    submenu_add_item(app->submenu, "Opción 2", 1, menu_callback, app);
    submenu_add_item(app->submenu, "Opción 3", 2, menu_callback, app);
    
    // Configurar view dispatcher
    view_dispatcher_add_view(app->view_dispatcher, 0, submenu_get_view(app->submenu));
    view_dispatcher_attach_to_gui(app->view_dispatcher, app->gui, ViewDispatcherTypeFullscreen);
    view_dispatcher_switch_to_view(app->view_dispatcher, 0);
    
    // Ejecutar
    view_dispatcher_run(app->view_dispatcher);
    
    // Limpieza
    view_dispatcher_remove_view(app->view_dispatcher, 0);
    submenu_free(app->submenu);
    view_dispatcher_free(app->view_dispatcher);
    furi_record_close(RECORD_GUI);
    free(app);
    
    return 0;
}
```

### Ejemplo: Leer/Escribir Archivos

```c
#include <storage/storage.h>

void guardar_configuracion(const char* data) {
    Storage* storage = furi_record_open(RECORD_STORAGE);
    File* file = storage_file_alloc(storage);
    
    if(storage_file_open(file, APP_DATA_PATH("config.txt"), 
                         FSAM_WRITE, FSOM_CREATE_ALWAYS)) {
        storage_file_write(file, data, strlen(data));
        storage_file_close(file);
    }
    
    storage_file_free(file);
    furi_record_close(RECORD_STORAGE);
}

char* cargar_configuracion() {
    Storage* storage = furi_record_open(RECORD_STORAGE);
    File* file = storage_file_alloc(storage);
    char* buffer = malloc(256);
    
    if(storage_file_open(file, APP_DATA_PATH("config.txt"), 
                         FSAM_READ, FSOM_OPEN_EXISTING)) {
        storage_file_read(file, buffer, 255);
        storage_file_close(file);
    }
    
    storage_file_free(file);
    furi_record_close(RECORD_STORAGE);
    
    return buffer;
}
```

---

## Recursos Adicionales

### Documentación Oficial
- [Flipper Zero Documentation](https://docs.flipper.net/)
- [Firmware GitHub](https://github.com/flipperdevices/flipperzero-firmware)
- [API Documentation](https://developer.flipper.net/)

### Herramientas de Desarrollo
- **qFlipper**: Aplicación oficial para gestionar tu Flipper
- **FBT (Flipper Build Tool)**: Sistema de compilación
- **Visual Studio Code**: Editor recomendado con extensión C/C++

### Comunidad
- [Discord Oficial](https://discord.gg/flipper)
- [Forum Oficial](https://forum.flipper.net/)
- [Reddit r/flipperzero](https://reddit.com/r/flipperzero)
- [Awesome Flipper Zero](https://github.com/djsime1/awesome-flipperzero)

### Repositorios de Ejemplo
- [Aplicaciones de la Comunidad](https://github.com/flipperdevices/flipperzero-catalog)
- [Unleashed Firmware](https://github.com/DarkFlippers/unleashed-firmware)
- [RogueMaster Firmware](https://github.com/RogueMaster/flipperzero-firmware-wPlugins)

---

## Consejos Finales

1. **Empieza simple**: Tu primera app debería ser básica
2. **Lee el código existente**: Las apps incluidas son excelentes ejemplos
3. **Usa el debugger**: El firmware incluye soporte para debugging
4. **Gestiona la memoria**: El Flipper tiene recursos limitados
5. **Prueba frecuentemente**: Compila y prueba cambios pequeños
6. **Únete a la comunidad**: Hay mucha ayuda disponible

---

¡Buena suerte con tu desarrollo para Flipper Zero! 🐬
