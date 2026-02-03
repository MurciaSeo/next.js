# Guía Rápida de Desarrollo para Flipper Zero

## Configuración en 5 Minutos

### 1. Clonar el Firmware
```bash
git clone --recursive https://github.com/flipperdevices/flipperzero-firmware.git
cd flipperzero-firmware
```

### 2. Copiar tu App
```bash
# Copiar la carpeta de tu app a applications_user
cp -r /ruta/a/mi_primera_app applications_user/
```

### 3. Compilar
```bash
# Compilar solo tu app
./fbt fap_mi_primera_app

# El archivo .fap estará en:
# build/f7-firmware-D/.extapps/mi_primera_app.fap
```

### 4. Instalar
```bash
# Opción A: Instalar y ejecutar directamente
./fbt launch_app APPSRC=applications_user/mi_primera_app

# Opción B: Copiar manualmente a la SD
# Copia el .fap a /ext/apps/Tools/ en tu tarjeta SD
```

---

## Comandos FBT Útiles

```bash
# Compilar firmware completo
./fbt firmware_all

# Compilar todas las apps externas
./fbt fap_dist

# Compilar app específica
./fbt fap_NOMBRE_APP

# Instalar y ejecutar app
./fbt launch_app APPSRC=applications_user/mi_app

# Flashear firmware
./fbt flash

# Generar documentación
./fbt doxygen

# Limpiar build
./fbt clean

# Actualizar SDK
./fbt update
```

---

## Estructura Mínima de una App

```
mi_app/
├── application.fam      # REQUERIDO: Manifiesto
├── mi_app.c            # REQUERIDO: Código fuente
└── icons/              # OPCIONAL: Iconos
    └── icon_10x10.png
```

### application.fam Mínimo
```python
App(
    appid="mi_app",
    name="Mi App",
    apptype=FlipperAppType.EXTERNAL,
    entry_point="mi_app_main",
    requires=["gui"],
    stack_size=2 * 1024,
    fap_category="Tools",
)
```

### Código C Mínimo
```c
#include <furi.h>
#include <gui/gui.h>

int32_t mi_app_main(void* p) {
    UNUSED(p);
    
    // Tu código aquí
    
    return 0;
}
```

---

## Patrones Comunes

### Patrón: App con ViewPort (simple)
```c
// 1. Crear estructura de estado
typedef struct { bool running; } MyApp;

// 2. Callbacks de dibujo e input
static void draw_cb(Canvas* c, void* ctx) { /*...*/ }
static void input_cb(InputEvent* e, void* ctx) { /*...*/ }

// 3. Main
int32_t app_main(void* p) {
    MyApp* app = malloc(sizeof(MyApp));
    app->running = true;
    
    // Crear cola de eventos
    FuriMessageQueue* queue = furi_message_queue_alloc(8, sizeof(InputEvent));
    
    // Crear viewport
    ViewPort* vp = view_port_alloc();
    view_port_draw_callback_set(vp, draw_cb, app);
    view_port_input_callback_set(vp, input_cb, queue);
    
    // Registrar en GUI
    Gui* gui = furi_record_open(RECORD_GUI);
    gui_add_view_port(gui, vp, GuiLayerFullscreen);
    
    // Bucle principal
    InputEvent event;
    while(app->running) {
        if(furi_message_queue_get(queue, &event, 100) == FuriStatusOk) {
            if(event.key == InputKeyBack) app->running = false;
        }
        view_port_update(vp);
    }
    
    // Limpieza
    gui_remove_view_port(gui, vp);
    furi_record_close(RECORD_GUI);
    view_port_free(vp);
    furi_message_queue_free(queue);
    free(app);
    
    return 0;
}
```

### Patrón: App con View Dispatcher (compleja)
```c
// Usar scene_manager + view_dispatcher
// Ver ejemplo en app_con_menu.c
```

---

## APIs Más Usadas

| API | Include | Uso |
|-----|---------|-----|
| GUI | `<gui/gui.h>` | Interfaz gráfica |
| Input | `<input/input.h>` | Botones |
| Storage | `<storage/storage.h>` | Archivos |
| Notification | `<notification/notification_messages.h>` | Sonido, vibración, LED |
| SubGHz | `<lib/subghz/subghz.h>` | Radio |
| Infrared | `<infrared.h>` | IR |
| GPIO | `<furi_hal_gpio.h>` | Pines GPIO |
| NFC | `<lib/nfc/nfc.h>` | NFC |
| RFID | `<lib/lfrfid/lfrfid.h>` | RFID 125kHz |

---

## Recursos

- **Documentación**: https://developer.flipper.net/
- **GitHub**: https://github.com/flipperdevices/flipperzero-firmware
- **Discord**: https://discord.gg/flipper
- **Forum**: https://forum.flipper.net/
