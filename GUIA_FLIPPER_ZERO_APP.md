# Guía Completa: Cómo Crear tu Propia Aplicación para Flipper Zero

## 📱 ¿Qué es Flipper Zero?

Flipper Zero es un dispositivo portátil multi-herramienta para pentesters y geeks que permite interactuar con sistemas digitales como controles de acceso, radio, RFID, infrarrojo, y más.

## 🛠️ Requisitos Previos

### 1. Clonar el Firmware Oficial
```bash
git clone --recursive https://github.com/flipperdevices/flipperzero-firmware.git
cd flipperzero-firmware
```

### 2. Instalar Dependencias

#### En Linux/macOS:
```bash
./fbt
```

#### En Windows:
- Instalar Git
- Instalar Python 3.8+
- Ejecutar: `.\fbt.cmd`

## 📂 Estructura de una Aplicación

Las aplicaciones de Flipper Zero tienen la siguiente estructura:

```
applications_user/
└── mi_app/
    ├── application.fam         # Manifiesto de la aplicación
    ├── mi_app.c               # Código principal
    ├── mi_app_icons.c         # Iconos (opcional)
    └── views/                 # Vistas personalizadas (opcional)
```

## 📝 Componentes Principales

### 1. application.fam
Archivo de manifiesto que define los metadatos de tu aplicación:

```python
App(
    appid="mi_app",
    name="Mi Aplicación",
    apptype=FlipperAppType.EXTERNAL,
    entry_point="mi_app_main",
    stack_size=2 * 1024,
    fap_category="Misc",
    fap_icon="mi_app.png",
    fap_description="Descripción de mi aplicación",
    fap_author="Tu Nombre",
    fap_version="1.0",
    fap_icon_assets="images",
)
```

### 2. Código Principal (mi_app.c)

Estructura básica de una aplicación:

```c
#include <furi.h>
#include <gui/gui.h>
#include <input/input.h>

typedef struct {
    // Tu estado de aplicación aquí
    int counter;
} MiAppState;

// Callback de dibujo
static void mi_app_draw_callback(Canvas* canvas, void* context) {
    MiAppState* state = context;
    
    canvas_clear(canvas);
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str(canvas, 10, 30, "¡Hola Flipper Zero!");
    
    char buffer[32];
    snprintf(buffer, sizeof(buffer), "Contador: %d", state->counter);
    canvas_draw_str(canvas, 10, 45, buffer);
}

// Callback de entrada
static void mi_app_input_callback(InputEvent* input, void* context) {
    furi_assert(context);
    FuriMessageQueue* queue = context;
    furi_message_queue_put(queue, input, FuriWaitForever);
}

// Punto de entrada principal
int32_t mi_app_main(void* p) {
    UNUSED(p);
    
    FuriMessageQueue* queue = furi_message_queue_alloc(8, sizeof(InputEvent));
    MiAppState* state = malloc(sizeof(MiAppState));
    state->counter = 0;
    
    ViewPort* view_port = view_port_alloc();
    view_port_draw_callback_set(view_port, mi_app_draw_callback, state);
    view_port_input_callback_set(view_port, mi_app_input_callback, queue);
    
    Gui* gui = furi_record_open(RECORD_GUI);
    gui_add_view_port(gui, view_port, GuiLayerFullscreen);
    
    InputEvent event;
    bool running = true;
    
    while(running) {
        if(furi_message_queue_get(queue, &event, 100) == FuriStatusOk) {
            if(event.type == InputTypePress) {
                switch(event.key) {
                    case InputKeyUp:
                        state->counter++;
                        break;
                    case InputKeyDown:
                        state->counter--;
                        break;
                    case InputKeyBack:
                        running = false;
                        break;
                    default:
                        break;
                }
                view_port_update(view_port);
            }
        }
    }
    
    gui_remove_view_port(gui, view_port);
    view_port_free(view_port);
    furi_record_close(RECORD_GUI);
    furi_message_queue_free(queue);
    free(state);
    
    return 0;
}
```

## 🎨 Sistema de GUI

Flipper Zero ofrece varias opciones para crear interfaces:

### 1. Canvas (Bajo Nivel)
- Dibujo directo en pantalla
- Mayor control pero más trabajo

### 2. Views (Medio Nivel)
- Componentes reutilizables
- Balance entre control y facilidad

### 3. Scenes (Alto Nivel)
- Sistema de navegación entre pantallas
- Ideal para aplicaciones complejas

## 🔧 APIs Principales

### Furi (Sistema Operativo)
```c
#include <furi.h>

// Hilos
FuriThread* thread = furi_thread_alloc();

// Colas de mensajes
FuriMessageQueue* queue = furi_message_queue_alloc(8, sizeof(Message));

// Timers
FuriTimer* timer = furi_timer_alloc(callback, FuriTimerTypePeriodic, context);

// Logs
FURI_LOG_I("TAG", "Mensaje informativo");
FURI_LOG_E("TAG", "Mensaje de error");
```

### Storage (Almacenamiento)
```c
#include <storage/storage.h>

Storage* storage = furi_record_open(RECORD_STORAGE);
File* file = storage_file_alloc(storage);

// Leer archivo
storage_file_open(file, "/ext/mi_archivo.txt", FSAM_READ, FSOM_OPEN_EXISTING);
storage_file_read(file, buffer, sizeof(buffer));
storage_file_close(file);

// Escribir archivo
storage_file_open(file, "/ext/mi_archivo.txt", FSAM_WRITE, FSOM_CREATE_ALWAYS);
storage_file_write(file, data, data_size);
storage_file_close(file);

storage_file_free(file);
furi_record_close(RECORD_STORAGE);
```

### Notificaciones
```c
#include <notification/notification_messages.h>

NotificationApp* notifications = furi_record_open(RECORD_NOTIFICATION);

// Vibración
notification_message(notifications, &sequence_single_vibro);

// LED
notification_message(notifications, &sequence_blink_red_100);

furi_record_close(RECORD_NOTIFICATION);
```

## 🏗️ Compilación

### Compilar tu Aplicación
```bash
# Desde el directorio raíz del firmware
./fbt fap_mi_app

# El archivo .fap se generará en:
# build/f7-firmware-D/.extapps/mi_app.fap
```

### Compilar Todo el Firmware
```bash
./fbt updater_package
```

### Flashear al Dispositivo
```bash
./fbt flash_usb_full
```

## 📦 Instalación de Aplicaciones

### Método 1: vía qFlipper
1. Abre qFlipper
2. Conecta tu Flipper Zero
3. Ve a "File Manager"
4. Navega a `/ext/apps/`
5. Copia tu archivo `.fap`

### Método 2: vía SD Card
1. Extrae la tarjeta SD
2. Copia el `.fap` a `SD:/apps/NombreCategoria/`
3. Reinserta la tarjeta SD

### Método 3: vía Comando
```bash
./fbt launch_app APPSRC=applications_user/mi_app
```

## 🎯 Categorías de Aplicaciones

- `Main` - Aplicaciones principales
- `GPIO` - Control de pines GPIO
- `Sub-GHz` - Radio sub-gigahertz
- `RFID` - Lectores RFID
- `NFC` - Tecnología NFC
- `Infrared` - Control infrarrojo
- `Bluetooth` - Comunicación Bluetooth
- `Tools` - Herramientas útiles
- `Games` - Juegos
- `Misc` - Misceláneos

## 🐛 Depuración

### Logs
```c
FURI_LOG_D("TAG", "Debug: %d", value);
FURI_LOG_I("TAG", "Info: %s", text);
FURI_LOG_W("TAG", "Warning");
FURI_LOG_E("TAG", "Error");
```

### Ver Logs en Tiempo Real
```bash
./fbt cli
# Luego en la consola:
log
```

## 📚 Recursos Útiles

- **Documentación Oficial**: https://developer.flipper.net/
- **Repositorio GitHub**: https://github.com/flipperdevices/flipperzero-firmware
- **Awesome Flipper**: https://github.com/djsime1/awesome-flipperzero
- **Discord Oficial**: https://flipperzero.one/discord
- **Foro**: https://forum.flipperzero.one/

## 💡 Consejos

1. **Comienza Simple**: Empieza con aplicaciones básicas y ve agregando funcionalidad
2. **Estudia Ejemplos**: Revisa las aplicaciones incluidas en `applications/`
3. **Gestión de Memoria**: Siempre libera la memoria que asignes
4. **Prueba Frecuentemente**: Compila y prueba a menudo para detectar errores temprano
5. **Usa la Comunidad**: La comunidad de Flipper Zero es muy activa y útil

## 🔒 Buenas Prácticas

- Usa `furi_assert()` para validaciones
- Libera todos los recursos antes de salir
- Maneja correctamente los errores
- Respeta las convenciones de código del proyecto
- Documenta tu código
- Prueba en diferentes escenarios

## 🚀 Próximos Pasos

1. Clona el firmware oficial
2. Explora las aplicaciones de ejemplo
3. Modifica una aplicación existente
4. Crea tu primera aplicación simple
5. Comparte tu aplicación con la comunidad

¡Buena suerte con tu desarrollo para Flipper Zero!
