/**
 * @file hello_flipper.c
 * @brief Aplicación de ejemplo para Flipper Zero
 * 
 * Esta es una aplicación simple que demuestra:
 * - Cómo dibujar en la pantalla
 * - Cómo manejar entradas del usuario
 * - Cómo gestionar el estado de la aplicación
 */

#include <furi.h>
#include <gui/gui.h>
#include <input/input.h>
#include <notification/notification_messages.h>

/** Estructura que mantiene el estado de la aplicación */
typedef struct {
    int counter;              // Contador que se incrementa/decrementa
    bool show_message;        // Controla si se muestra un mensaje especial
    uint32_t button_presses;  // Total de botones presionados
} HelloFlipperState;

/**
 * Callback de dibujo - Se llama cada vez que la pantalla necesita actualizarse
 * @param canvas El canvas donde dibujar
 * @param context Puntero al estado de la aplicación
 */
static void hello_flipper_draw_callback(Canvas* canvas, void* context) {
    furi_assert(context);
    HelloFlipperState* state = (HelloFlipperState*)context;
    
    // Limpiar la pantalla
    canvas_clear(canvas);
    
    // Configurar fuente para el título
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str_aligned(canvas, 64, 10, AlignCenter, AlignCenter, "Hello Flipper Zero!");
    
    // Dibujar línea separadora
    canvas_draw_line(canvas, 0, 15, 128, 15);
    
    // Configurar fuente para el contenido
    canvas_set_font(canvas, FontSecondary);
    
    // Mostrar contador
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "Contador: %d", state->counter);
    canvas_draw_str(canvas, 10, 28, buffer);
    
    // Mostrar total de pulsaciones
    snprintf(buffer, sizeof(buffer), "Pulsaciones: %lu", state->button_presses);
    canvas_draw_str(canvas, 10, 38, buffer);
    
    // Mostrar mensaje especial si está activado
    if(state->show_message) {
        canvas_draw_frame(canvas, 5, 44, 118, 16);
        canvas_draw_str_aligned(canvas, 64, 52, AlignCenter, AlignCenter, "¡Genial!");
    }
    
    // Instrucciones
    canvas_set_font(canvas, FontKeyboard);
    canvas_draw_str(canvas, 5, 62, "Arriba: +1  Abajo: -1");
    canvas_draw_str(canvas, 5, 64, "OK: Reset  Back: Salir");
}

/**
 * Callback de entrada - Maneja las pulsaciones de botones
 * @param input Evento de entrada
 * @param context Cola de mensajes para comunicación
 */
static void hello_flipper_input_callback(InputEvent* input, void* context) {
    furi_assert(context);
    FuriMessageQueue* queue = (FuriMessageQueue*)context;
    furi_message_queue_put(queue, input, FuriWaitForever);
}

/**
 * Punto de entrada principal de la aplicación
 * @param p Parámetros (no usado)
 * @return Código de salida
 */
int32_t hello_flipper_app(void* p) {
    UNUSED(p);
    
    // Crear cola de mensajes para eventos de entrada
    FuriMessageQueue* queue = furi_message_queue_alloc(8, sizeof(InputEvent));
    
    // Inicializar el estado de la aplicación
    HelloFlipperState* state = malloc(sizeof(HelloFlipperState));
    state->counter = 0;
    state->show_message = false;
    state->button_presses = 0;
    
    // Configurar el ViewPort (área de visualización)
    ViewPort* view_port = view_port_alloc();
    view_port_draw_callback_set(view_port, hello_flipper_draw_callback, state);
    view_port_input_callback_set(view_port, hello_flipper_input_callback, queue);
    
    // Obtener acceso a la GUI
    Gui* gui = furi_record_open(RECORD_GUI);
    gui_add_view_port(gui, view_port, GuiLayerFullscreen);
    
    // Obtener acceso al sistema de notificaciones
    NotificationApp* notifications = furi_record_open(RECORD_NOTIFICATION);
    
    // Log de inicio
    FURI_LOG_I("HelloFlipper", "Aplicación iniciada");
    
    // Bucle principal de la aplicación
    InputEvent event;
    bool running = true;
    
    while(running) {
        // Esperar evento de entrada (timeout de 100ms)
        if(furi_message_queue_get(queue, &event, 100) == FuriStatusOk) {
            // Solo procesar eventos de tipo "presionado"
            if(event.type == InputTypePress) {
                state->button_presses++;
                
                switch(event.key) {
                    case InputKeyUp:
                        // Incrementar contador
                        state->counter++;
                        FURI_LOG_D("HelloFlipper", "Contador incrementado: %d", state->counter);
                        
                        // Mostrar mensaje si el contador es múltiplo de 5
                        if(state->counter % 5 == 0 && state->counter != 0) {
                            state->show_message = true;
                            notification_message(notifications, &sequence_single_vibro);
                        } else {
                            state->show_message = false;
                        }
                        break;
                        
                    case InputKeyDown:
                        // Decrementar contador
                        state->counter--;
                        state->show_message = false;
                        FURI_LOG_D("HelloFlipper", "Contador decrementado: %d", state->counter);
                        break;
                        
                    case InputKeyOk:
                        // Resetear contador
                        state->counter = 0;
                        state->show_message = false;
                        FURI_LOG_I("HelloFlipper", "Contador reseteado");
                        
                        // Reproducir secuencia de notificación
                        notification_message(notifications, &sequence_blink_green_100);
                        break;
                        
                    case InputKeyBack:
                        // Salir de la aplicación
                        FURI_LOG_I("HelloFlipper", "Saliendo de la aplicación");
                        running = false;
                        break;
                        
                    case InputKeyLeft:
                        // Botón izquierdo - funcionalidad extra
                        notification_message(notifications, &sequence_blink_blue_100);
                        break;
                        
                    case InputKeyRight:
                        // Botón derecho - funcionalidad extra
                        notification_message(notifications, &sequence_blink_yellow_100);
                        break;
                        
                    default:
                        break;
                }
                
                // Actualizar la pantalla
                view_port_update(view_port);
            }
        }
    }
    
    // Limpieza de recursos
    FURI_LOG_I("HelloFlipper", "Limpiando recursos...");
    
    gui_remove_view_port(gui, view_port);
    view_port_free(view_port);
    furi_record_close(RECORD_GUI);
    furi_record_close(RECORD_NOTIFICATION);
    furi_message_queue_free(queue);
    free(state);
    
    FURI_LOG_I("HelloFlipper", "Aplicación finalizada correctamente");
    
    return 0;
}
