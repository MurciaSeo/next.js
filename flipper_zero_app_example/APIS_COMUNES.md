# 📚 APIs Comunes de Flipper Zero

Guía de referencia rápida de las APIs más utilizadas en el desarrollo de aplicaciones para Flipper Zero.

## 📑 Índice

1. [Furi (Sistema Operativo)](#furi-sistema-operativo)
2. [GUI (Interfaz Gráfica)](#gui-interfaz-gráfica)
3. [Storage (Almacenamiento)](#storage-almacenamiento)
4. [Notifications (Notificaciones)](#notifications-notificaciones)
5. [Input (Entrada)](#input-entrada)
6. [FuriString (Cadenas)](#furistring-cadenas)
7. [DateTime (Fecha y Hora)](#datetime-fecha-y-hora)
8. [GPIO (Pines)](#gpio-pines)
9. [Sub-GHz (Radio)](#sub-ghz-radio)
10. [NFC](#nfc)
11. [RFID](#rfid)
12. [Infrared (IR)](#infrared-ir)

---

## 🔷 Furi (Sistema Operativo)

El sistema operativo en tiempo real de Flipper Zero.

### Threads (Hilos)

```c
#include <furi.h>

// Crear hilo
FuriThread* thread = furi_thread_alloc();
furi_thread_set_name(thread, "MiHilo");
furi_thread_set_stack_size(thread, 2048);
furi_thread_set_callback(thread, mi_callback);
furi_thread_set_context(thread, contexto);

// Iniciar hilo
furi_thread_start(thread);

// Esperar que termine
furi_thread_join(thread);

// Liberar
furi_thread_free(thread);

// Callback del hilo
int32_t mi_callback(void* context) {
    // Tu código aquí
    return 0;
}
```

### Message Queues (Colas de Mensajes)

```c
// Crear cola
FuriMessageQueue* queue = furi_message_queue_alloc(8, sizeof(MiMensaje));

// Enviar mensaje
MiMensaje msg;
furi_message_queue_put(queue, &msg, FuriWaitForever);

// Recibir mensaje (con timeout)
MiMensaje msg;
if(furi_message_queue_get(queue, &msg, 100) == FuriStatusOk) {
    // Procesar mensaje
}

// Liberar
furi_message_queue_free(queue);
```

### Timers

```c
// Crear timer
FuriTimer* timer = furi_timer_alloc(mi_callback, FuriTimerTypePeriodic, contexto);

// Iniciar timer (intervalo en ticks, 1000 ticks = 1 segundo)
furi_timer_start(timer, 1000);

// Detener
furi_timer_stop(timer);

// Liberar
furi_timer_free(timer);

// Callback
void mi_callback(void* context) {
    // Se ejecuta cada intervalo
}
```

### Mutexes

```c
// Crear mutex
FuriMutex* mutex = furi_mutex_alloc(FuriMutexTypeNormal);

// Bloquear
furi_mutex_acquire(mutex, FuriWaitForever);

// Código crítico aquí

// Desbloquear
furi_mutex_release(mutex);

// Liberar
furi_mutex_free(mutex);
```

### Semáforos

```c
// Crear semáforo
FuriSemaphore* semaphore = furi_semaphore_alloc(1, 1); // (max_count, initial_count)

// Adquirir
furi_semaphore_acquire(semaphore, FuriWaitForever);

// Liberar
furi_semaphore_release(semaphore);

// Liberar semáforo
furi_semaphore_free(semaphore);
```

### Logging

```c
#include <furi.h>

// Niveles de log
FURI_LOG_E("TAG", "Error: %s", mensaje);      // Error
FURI_LOG_W("TAG", "Warning: %d", valor);      // Warning
FURI_LOG_I("TAG", "Info: iniciando...");      // Info
FURI_LOG_D("TAG", "Debug: valor=%d", val);    // Debug
FURI_LOG_T("TAG", "Trace: detalle");          // Trace

// Con formato
FURI_LOG_I("MiApp", "Usuario: %s, Edad: %d", nombre, edad);
```

### Delays

```c
// Delay en milisegundos
furi_delay_ms(1000); // 1 segundo

// Delay en microsegundos
furi_delay_us(500); // 500 microsegundos

// Delay en ticks (1 tick = 1ms por defecto)
furi_delay_tick(500); // 500 ticks
```

---

## 🎨 GUI (Interfaz Gráfica)

### Canvas (Dibujo)

```c
#include <gui/canvas.h>

void draw_callback(Canvas* canvas, void* context) {
    // Limpiar pantalla
    canvas_clear(canvas);
    
    // Configurar fuente
    canvas_set_font(canvas, FontPrimary);      // Grande
    canvas_set_font(canvas, FontSecondary);    // Media
    canvas_set_font(canvas, FontKeyboard);     // Pequeña
    canvas_set_font(canvas, FontBigNumbers);   // Números grandes
    
    // Dibujar texto
    canvas_draw_str(canvas, x, y, "Texto");
    canvas_draw_str_aligned(canvas, x, y, AlignCenter, AlignTop, "Centrado");
    
    // Formas
    canvas_draw_line(canvas, x1, y1, x2, y2);
    canvas_draw_circle(canvas, x, y, radio);
    canvas_draw_disc(canvas, x, y, radio);  // Círculo relleno
    canvas_draw_box(canvas, x, y, ancho, alto);       // Rectángulo relleno
    canvas_draw_frame(canvas, x, y, ancho, alto);     // Rectángulo vacío
    canvas_draw_rbox(canvas, x, y, w, h, radio);      // Rectángulo redondeado
    canvas_draw_dot(canvas, x, y);
    
    // Iconos
    canvas_draw_icon(canvas, x, y, &I_Icon_name);
    
    // Bitmap
    canvas_draw_bitmap(canvas, x, y, ancho, alto, bitmap_data);
    
    // Color (solo B/N)
    canvas_set_color(canvas, ColorBlack);
    canvas_set_color(canvas, ColorWhite);
    canvas_invert_color(canvas);
    
    // Información del canvas
    uint8_t ancho = canvas_width(canvas);    // 128
    uint8_t alto = canvas_height(canvas);    // 64
}
```

### ViewPort

```c
#include <gui/view_port.h>

// Crear viewport
ViewPort* view_port = view_port_alloc();

// Callbacks
view_port_draw_callback_set(view_port, draw_callback, contexto);
view_port_input_callback_set(view_port, input_callback, contexto);

// Agregar a GUI
Gui* gui = furi_record_open(RECORD_GUI);
gui_add_view_port(gui, view_port, GuiLayerFullscreen);

// Actualizar
view_port_update(view_port);

// Limpiar
gui_remove_view_port(gui, view_port);
view_port_free(view_port);
furi_record_close(RECORD_GUI);
```

### ViewDispatcher

```c
#include <gui/view_dispatcher.h>

// Crear
ViewDispatcher* dispatcher = view_dispatcher_alloc();
view_dispatcher_enable_queue(dispatcher);

// Callbacks
view_dispatcher_set_event_callback_context(dispatcher, app);
view_dispatcher_set_custom_event_callback(dispatcher, event_callback);
view_dispatcher_set_navigation_event_callback(dispatcher, back_callback);

// Agregar vistas
view_dispatcher_add_view(dispatcher, ViewId, view);

// Cambiar vista
view_dispatcher_switch_to_view(dispatcher, ViewId);

// Conectar a GUI
Gui* gui = furi_record_open(RECORD_GUI);
view_dispatcher_attach_to_gui(dispatcher, gui, ViewDispatcherTypeFullscreen);

// Ejecutar
view_dispatcher_run(dispatcher);

// Limpiar
view_dispatcher_remove_view(dispatcher, ViewId);
view_dispatcher_free(dispatcher);
furi_record_close(RECORD_GUI);
```

---

## 💾 Storage (Almacenamiento)

### Archivos

```c
#include <storage/storage.h>

// Abrir storage
Storage* storage = furi_record_open(RECORD_STORAGE);

// Crear directorio
storage_common_mkdir(storage, "/ext/mi_app");

// Archivo
File* file = storage_file_alloc(storage);

// Abrir para escribir
if(storage_file_open(file, "/ext/mi_app/datos.txt", FSAM_WRITE, FSOM_CREATE_ALWAYS)) {
    // Escribir
    char* datos = "Hola mundo";
    storage_file_write(file, datos, strlen(datos));
    storage_file_close(file);
}

// Abrir para leer
if(storage_file_open(file, "/ext/mi_app/datos.txt", FSAM_READ, FSOM_OPEN_EXISTING)) {
    // Leer
    char buffer[256];
    uint16_t bytes = storage_file_read(file, buffer, sizeof(buffer) - 1);
    buffer[bytes] = '\0';
    storage_file_close(file);
}

// Verificar existencia
bool exists = storage_file_exists(storage, "/ext/mi_app/datos.txt");

// Eliminar
storage_common_remove(storage, "/ext/mi_app/datos.txt");

// Información del archivo
FileInfo info;
storage_common_stat(storage, "/ext/mi_app/datos.txt", &info);
uint64_t size = info.size;

// Limpiar
storage_file_free(file);
furi_record_close(RECORD_STORAGE);
```

### Directorios

```c
// Crear
storage_common_mkdir(storage, "/ext/mi_app");

// Verificar si es directorio
bool is_dir = storage_common_stat(storage, path, &info) && 
              file_info_is_dir(&info);

// Listar contenido
File* dir = storage_file_alloc(storage);
if(storage_dir_open(dir, "/ext/mi_app")) {
    FileInfo info;
    char name[256];
    
    while(storage_dir_read(dir, &info, name, sizeof(name))) {
        FURI_LOG_I("TAG", "Archivo: %s, Tamaño: %llu", name, info.size);
    }
    
    storage_dir_close(dir);
}
storage_file_free(dir);
```

---

## 🔔 Notifications (Notificaciones)

```c
#include <notification/notification_messages.h>

// Abrir servicio
NotificationApp* notifications = furi_record_open(RECORD_NOTIFICATION);

// Secuencias predefinidas
notification_message(notifications, &sequence_success);           // Éxito
notification_message(notifications, &sequence_error);             // Error
notification_message(notifications, &sequence_single_vibro);      // Vibración
notification_message(notifications, &sequence_double_vibro);      // Doble vibración
notification_message(notifications, &sequence_blink_red_100);     // LED rojo
notification_message(notifications, &sequence_blink_green_100);   // LED verde
notification_message(notifications, &sequence_blink_blue_100);    // LED azul
notification_message(notifications, &sequence_blink_yellow_100);  // LED amarillo
notification_message(notifications, &sequence_blink_cyan_100);    // LED cian
notification_message(notifications, &sequence_blink_magenta_100); // LED magenta
notification_message(notifications, &sequence_blink_white_100);   // LED blanco

// Secuencia personalizada
const NotificationSequence mi_secuencia = {
    &message_vibro_on,
    &message_delay_50,
    &message_vibro_off,
    &message_red_255,
    &message_delay_250,
    &message_do_not_reset,
    NULL,
};
notification_message(notifications, &mi_secuencia);

// Cerrar
furi_record_close(RECORD_NOTIFICATION);
```

---

## 🎮 Input (Entrada)

```c
#include <input/input.h>

// Estructura de evento
typedef struct {
    InputKey key;      // Tecla presionada
    InputType type;    // Tipo de evento
    uint32_t sequence; // Número de secuencia
} InputEvent;

// Teclas disponibles
InputKeyUp      // ↑
InputKeyDown    // ↓
InputKeyRight   // →
InputKeyLeft    // ←
InputKeyOk      // OK (centro)
InputKeyBack    // Atrás

// Tipos de eventos
InputTypePress      // Tecla presionada
InputTypeRelease    // Tecla liberada
InputTypeLong       // Presión larga
InputTypeShort      // Presión corta
InputTypeRepeat     // Repetición (mantener presionado)

// Callback de entrada
void input_callback(InputEvent* input, void* context) {
    if(input->type == InputTypePress) {
        switch(input->key) {
            case InputKeyUp:
                // Manejar arriba
                break;
            case InputKeyOk:
                // Manejar OK
                break;
            case InputKeyBack:
                // Manejar atrás
                break;
            default:
                break;
        }
    }
}
```

---

## 📝 FuriString (Cadenas)

```c
#include <furi.h>

// Crear
FuriString* str = furi_string_alloc();

// Asignar
furi_string_set(str, "Hola");
furi_string_set_str(str, "Mundo");

// Formatear
furi_string_printf(str, "Valor: %d", 42);
furi_string_cat_printf(str, ", Extra: %s", "texto");

// Obtener C string
const char* cstr = furi_string_get_cstr(str);

// Longitud
size_t len = furi_string_size(str);

// Limpiar
furi_string_reset(str);

// Liberar
furi_string_free(str);

// Operaciones
furi_string_cat(str, otra_str);           // Concatenar
furi_string_cat_str(str, "texto");        // Concatenar C string
furi_string_trim(str);                    // Eliminar espacios
furi_string_left(str, 5);                 // Primeros 5 caracteres
furi_string_right(str, 5);                // Últimos 5 caracteres
furi_string_search(str, "buscar");        // Buscar substring
```

---

## 📅 DateTime (Fecha y Hora)

```c
#include <furi_hal_rtc.h>

// Obtener fecha y hora actual
DateTime datetime;
furi_hal_rtc_get_datetime(&datetime);

// Acceder a campos
uint16_t year = datetime.year;
uint8_t month = datetime.month;
uint8_t day = datetime.day;
uint8_t hour = datetime.hour;
uint8_t minute = datetime.minute;
uint8_t second = datetime.second;
uint8_t weekday = datetime.weekday;

// Establecer fecha y hora
DateTime nueva;
nueva.year = 2024;
nueva.month = 3;
nueva.day = 15;
nueva.hour = 14;
nueva.minute = 30;
nueva.second = 0;
furi_hal_rtc_set_datetime(&nueva);

// Formatear
FuriString* str = furi_string_alloc();
furi_string_printf(
    str, 
    "%02d/%02d/%04d %02d:%02d:%02d",
    datetime.day, datetime.month, datetime.year,
    datetime.hour, datetime.minute, datetime.second
);
```

---

## 🔌 GPIO (Pines)

```c
#include <furi_hal_gpio.h>

// Configurar como salida
furi_hal_gpio_init_simple(&gpio_ext_pa7, GpioModeOutputPushPull);

// Escribir
furi_hal_gpio_write(&gpio_ext_pa7, true);   // HIGH
furi_hal_gpio_write(&gpio_ext_pa7, false);  // LOW

// Configurar como entrada
furi_hal_gpio_init_simple(&gpio_ext_pa7, GpioModeInput);

// Leer
bool state = furi_hal_gpio_read(&gpio_ext_pa7);

// PWM
furi_hal_gpio_init(&gpio_ext_pa7, GpioModeAltFunctionPushPull, GpioPullNo, GpioSpeedVeryHigh);

// Pines disponibles
gpio_ext_pa7  // Pin 2
gpio_ext_pa6  // Pin 3
gpio_ext_pa4  // Pin 4
gpio_ext_pb3  // Pin 5
gpio_ext_pb2  // Pin 6
gpio_ext_pc3  // Pin 7
// ... etc
```

---

## 📡 Sub-GHz (Radio)

```c
#include <lib/subghz/subghz_worker.h>

// Inicializar
furi_hal_subghz_reset();
furi_hal_subghz_load_preset(FuriHalSubGhzPresetOok650Async);
furi_hal_subghz_set_frequency_and_path(433920000); // 433.92 MHz

// Transmitir
furi_hal_subghz_start_async_tx(buffer, size);

// Detener
furi_hal_subghz_stop_async_tx();

// Recibir
furi_hal_subghz_start_async_rx(callback, context);

// Callback de recepción
void rx_callback(bool level, uint32_t duration, void* context) {
    // Procesar señal recibida
}
```

---

## 💳 NFC

```c
#include <lib/nfc/nfc_device.h>

// Por implementar - API compleja
// Ver ejemplos en: applications/main/nfc/
```

---

## 🏷️ RFID

```c
#include <lib/rfid/rfid_reader.h>

// Por implementar - API compleja  
// Ver ejemplos en: applications/main/lfrfid/
```

---

## 📺 Infrared (IR)

```c
#include <infrared.h>

// Transmitir
InfraredMessage message;
message.protocol = InfraredProtocolNEC;
message.address = 0x00;
message.command = 0x01;
message.repeat = false;

// Enviar
furi_hal_infrared_async_tx_start(frequency);
furi_hal_infrared_async_tx_wait_termination();
furi_hal_infrared_async_tx_stop();
```

---

## 🔧 Utilidades Comunes

### Conversiones

```c
// String a entero
int valor = atoi("123");

// String a float
float valor = atof("123.45");

// Entero a string
char buffer[32];
snprintf(buffer, sizeof(buffer), "%d", 123);

// Float a string
snprintf(buffer, sizeof(buffer), "%.2f", 123.45);

// Hex a string
snprintf(buffer, sizeof(buffer), "0x%02X", 255);
```

### Memoria

```c
// Asignar
void* ptr = malloc(size);

// Re-asignar
ptr = realloc(ptr, new_size);

// Liberar
free(ptr);

// Copiar
memcpy(dest, src, size);

// Establecer
memset(buffer, 0, size);

// Comparar
if(memcmp(buf1, buf2, size) == 0) {
    // Son iguales
}
```

---

## 📖 Referencias

- [Documentación Oficial](https://developer.flipper.net/)
- [Doxygen API Reference](https://developer.flipper.net/flipperzero/doxygen/)
- [GitHub Firmware](https://github.com/flipperdevices/flipperzero-firmware)

---

<p align="center">
  🐬 Guía de referencia rápida para desarrollo en Flipper Zero
</p>
