/**
 * Mi Primera Aplicación para Flipper Zero
 * 
 * Esta aplicación demuestra los conceptos básicos del desarrollo
 * para Flipper Zero incluyendo:
 * - Manejo de la interfaz gráfica (GUI)
 * - Procesamiento de entrada del usuario
 * - Gestión de memoria
 * - Bucle principal de la aplicación
 * 
 * Autor: Tu Nombre
 * Versión: 1.0
 */

#include <furi.h>
#include <furi_hal.h>
#include <gui/gui.h>
#include <gui/elements.h>
#include <input/input.h>
#include <notification/notification_messages.h>
#include <stdlib.h>

// ============================================================================
// DEFINICIONES Y CONSTANTES
// ============================================================================

#define TAG "MiPrimeraApp"

// Dimensiones de la pantalla del Flipper Zero
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// ============================================================================
// ESTRUCTURAS
// ============================================================================

/**
 * Estructura principal que contiene todo el estado de la aplicación
 */
typedef struct {
    // Componentes del sistema
    FuriMessageQueue* event_queue;  // Cola para eventos de entrada
    ViewPort* view_port;            // Puerto de vista para renderizado
    Gui* gui;                       // Servicio de interfaz gráfica
    NotificationApp* notifications; // Servicio de notificaciones
    
    // Estado de la aplicación
    bool running;                   // Indica si la app está ejecutándose
    int32_t contador;               // Contador de ejemplo
    uint8_t pos_x;                  // Posición X del cursor
    uint8_t pos_y;                  // Posición Y del cursor
} MiPrimeraApp;

// ============================================================================
// FUNCIONES DE CALLBACK
// ============================================================================

/**
 * Callback de renderizado
 * Se llama cada vez que se necesita actualizar la pantalla
 * 
 * @param canvas Lienzo donde dibujar
 * @param context Puntero a la estructura de la aplicación
 */
static void mi_primera_app_draw_callback(Canvas* canvas, void* context) {
    furi_assert(context);
    MiPrimeraApp* app = context;
    
    // Limpiar el canvas
    canvas_clear(canvas);
    
    // ========================================
    // TÍTULO
    // ========================================
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str_aligned(
        canvas, 
        SCREEN_WIDTH / 2,  // Centro horizontal
        8,                  // Cerca del borde superior
        AlignCenter, 
        AlignCenter, 
        "¡Hola Flipper!"
    );
    
    // Línea separadora
    canvas_draw_line(canvas, 0, 15, SCREEN_WIDTH, 15);
    
    // ========================================
    // CONTENIDO PRINCIPAL
    // ========================================
    canvas_set_font(canvas, FontSecondary);
    
    // Mostrar el contador
    FuriString* temp_str = furi_string_alloc();
    furi_string_printf(temp_str, "Contador: %ld", app->contador);
    canvas_draw_str_aligned(
        canvas, 
        SCREEN_WIDTH / 2, 
        25, 
        AlignCenter, 
        AlignCenter, 
        furi_string_get_cstr(temp_str)
    );
    
    // Mostrar posición del cursor
    furi_string_printf(temp_str, "Posicion: X=%d Y=%d", app->pos_x, app->pos_y);
    canvas_draw_str_aligned(
        canvas, 
        SCREEN_WIDTH / 2, 
        36, 
        AlignCenter, 
        AlignCenter, 
        furi_string_get_cstr(temp_str)
    );
    furi_string_free(temp_str);
    
    // Dibujar un pequeño cursor/punto
    canvas_draw_disc(canvas, app->pos_x, app->pos_y, 3);
    
    // ========================================
    // INSTRUCCIONES
    // ========================================
    canvas_draw_line(canvas, 0, 48, SCREEN_WIDTH, 48);
    
    canvas_set_font(canvas, FontSecondary);
    canvas_draw_str_aligned(canvas, SCREEN_WIDTH / 2, 54, AlignCenter, AlignCenter, 
                           "Flechas: Mover | OK: Reset");
    canvas_draw_str_aligned(canvas, SCREEN_WIDTH / 2, 62, AlignCenter, AlignCenter, 
                           "Atras: Salir");
}

/**
 * Callback de entrada
 * Se llama cuando el usuario presiona un botón
 * 
 * @param input_event Evento de entrada
 * @param context Puntero a la estructura de la aplicación
 */
static void mi_primera_app_input_callback(InputEvent* input_event, void* context) {
    furi_assert(context);
    MiPrimeraApp* app = context;
    
    // Agregar el evento a la cola para procesarlo en el bucle principal
    furi_message_queue_put(app->event_queue, input_event, FuriWaitForever);
}

// ============================================================================
// FUNCIONES DE LA APLICACIÓN
// ============================================================================

/**
 * Inicializa la aplicación
 * 
 * @return Puntero a la estructura de la aplicación o NULL si falla
 */
static MiPrimeraApp* mi_primera_app_alloc() {
    MiPrimeraApp* app = malloc(sizeof(MiPrimeraApp));
    
    if(!app) {
        FURI_LOG_E(TAG, "Error al reservar memoria");
        return NULL;
    }
    
    // Inicializar estado
    app->running = true;
    app->contador = 0;
    app->pos_x = SCREEN_WIDTH / 2;
    app->pos_y = SCREEN_HEIGHT / 2;
    
    // Crear cola de eventos (capacidad para 8 eventos)
    app->event_queue = furi_message_queue_alloc(8, sizeof(InputEvent));
    
    // Crear y configurar el viewport
    app->view_port = view_port_alloc();
    view_port_draw_callback_set(app->view_port, mi_primera_app_draw_callback, app);
    view_port_input_callback_set(app->view_port, mi_primera_app_input_callback, app);
    
    // Abrir servicios del sistema
    app->gui = furi_record_open(RECORD_GUI);
    app->notifications = furi_record_open(RECORD_NOTIFICATION);
    
    // Registrar viewport en la GUI (capa de pantalla completa)
    gui_add_view_port(app->gui, app->view_port, GuiLayerFullscreen);
    
    FURI_LOG_I(TAG, "Aplicación inicializada correctamente");
    
    return app;
}

/**
 * Libera los recursos de la aplicación
 * 
 * @param app Puntero a la estructura de la aplicación
 */
static void mi_primera_app_free(MiPrimeraApp* app) {
    furi_assert(app);
    
    // Remover viewport de la GUI
    gui_remove_view_port(app->gui, app->view_port);
    
    // Cerrar servicios del sistema
    furi_record_close(RECORD_GUI);
    furi_record_close(RECORD_NOTIFICATION);
    
    // Liberar recursos
    view_port_free(app->view_port);
    furi_message_queue_free(app->event_queue);
    
    // Liberar estructura principal
    free(app);
    
    FURI_LOG_I(TAG, "Aplicación liberada correctamente");
}

/**
 * Procesa un evento de entrada
 * 
 * @param app Puntero a la estructura de la aplicación
 * @param event Evento a procesar
 */
static void mi_primera_app_process_input(MiPrimeraApp* app, InputEvent* event) {
    // Solo procesar eventos de presión y repetición
    if(event->type != InputTypePress && event->type != InputTypeRepeat) {
        return;
    }
    
    switch(event->key) {
        case InputKeyUp:
            // Mover arriba y aumentar contador
            if(app->pos_y > 20) {
                app->pos_y -= 2;
            }
            app->contador++;
            break;
            
        case InputKeyDown:
            // Mover abajo y disminuir contador
            if(app->pos_y < 45) {
                app->pos_y += 2;
            }
            app->contador--;
            break;
            
        case InputKeyLeft:
            // Mover izquierda
            if(app->pos_x > 5) {
                app->pos_x -= 2;
            }
            break;
            
        case InputKeyRight:
            // Mover derecha
            if(app->pos_x < SCREEN_WIDTH - 5) {
                app->pos_x += 2;
            }
            break;
            
        case InputKeyOk:
            // Resetear posición y contador
            app->pos_x = SCREEN_WIDTH / 2;
            app->pos_y = SCREEN_HEIGHT / 2;
            app->contador = 0;
            
            // Vibrar para feedback
            notification_message(app->notifications, &sequence_single_vibro);
            break;
            
        case InputKeyBack:
            // Salir de la aplicación
            app->running = false;
            break;
            
        default:
            break;
    }
}

/**
 * Bucle principal de la aplicación
 * 
 * @param app Puntero a la estructura de la aplicación
 */
static void mi_primera_app_run(MiPrimeraApp* app) {
    InputEvent event;
    
    FURI_LOG_I(TAG, "Iniciando bucle principal");
    
    while(app->running) {
        // Esperar evento con timeout de 100ms
        FuriStatus status = furi_message_queue_get(
            app->event_queue, 
            &event, 
            100  // Timeout en ms
        );
        
        if(status == FuriStatusOk) {
            // Procesar el evento recibido
            mi_primera_app_process_input(app, &event);
        }
        
        // Actualizar la pantalla
        view_port_update(app->view_port);
    }
    
    FURI_LOG_I(TAG, "Bucle principal terminado");
}

// ============================================================================
// PUNTO DE ENTRADA
// ============================================================================

/**
 * Punto de entrada principal de la aplicación
 * Esta función es llamada por el sistema cuando se inicia la app
 * 
 * @param p Parámetro no utilizado
 * @return Código de retorno (0 = éxito)
 */
int32_t mi_primera_app(void* p) {
    UNUSED(p);
    
    FURI_LOG_I(TAG, "Aplicación iniciada");
    
    // Inicializar la aplicación
    MiPrimeraApp* app = mi_primera_app_alloc();
    
    if(!app) {
        FURI_LOG_E(TAG, "Error al inicializar la aplicación");
        return -1;
    }
    
    // Ejecutar el bucle principal
    mi_primera_app_run(app);
    
    // Liberar recursos
    mi_primera_app_free(app);
    
    FURI_LOG_I(TAG, "Aplicación terminada");
    
    return 0;
}
