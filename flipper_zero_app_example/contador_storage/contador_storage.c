/**
 * @file contador_storage.c
 * @brief Aplicación que demuestra el uso del sistema de almacenamiento
 * 
 * Esta aplicación guarda y carga el contador desde un archivo en la SD
 */

#include <furi.h>
#include <gui/gui.h>
#include <input/input.h>
#include <storage/storage.h>
#include <notification/notification_messages.h>

// Ruta del archivo donde se guardará el contador
#define STORAGE_FILE_PATH EXT_PATH("apps_data/contador/contador.txt")
#define STORAGE_DIR_PATH EXT_PATH("apps_data/contador")

/** Estructura del estado de la aplicación */
typedef struct {
    int counter;
    bool saved;
    char status_message[64];
} ContadorStorageState;

/**
 * Guarda el contador en un archivo
 * @param state Estado de la aplicación
 * @return true si se guardó correctamente, false en caso de error
 */
static bool contador_save(ContadorStorageState* state) {
    Storage* storage = furi_record_open(RECORD_STORAGE);
    
    // Crear directorio si no existe
    storage_common_mkdir(storage, STORAGE_DIR_PATH);
    
    // Abrir archivo para escritura
    File* file = storage_file_alloc(storage);
    bool result = false;
    
    if(storage_file_open(file, STORAGE_FILE_PATH, FSAM_WRITE, FSOM_CREATE_ALWAYS)) {
        // Convertir el contador a string y escribir
        char buffer[32];
        int length = snprintf(buffer, sizeof(buffer), "%d", state->counter);
        
        if(storage_file_write(file, buffer, length) == (uint16_t)length) {
            result = true;
            state->saved = true;
            snprintf(state->status_message, sizeof(state->status_message), "Guardado: %d", state->counter);
            FURI_LOG_I("ContadorStorage", "Contador guardado: %d", state->counter);
        } else {
            FURI_LOG_E("ContadorStorage", "Error al escribir el archivo");
            snprintf(state->status_message, sizeof(state->status_message), "Error al guardar");
        }
        
        storage_file_close(file);
    } else {
        FURI_LOG_E("ContadorStorage", "No se pudo abrir el archivo para escritura");
        snprintf(state->status_message, sizeof(state->status_message), "Error al abrir archivo");
    }
    
    storage_file_free(file);
    furi_record_close(RECORD_STORAGE);
    
    return result;
}

/**
 * Carga el contador desde un archivo
 * @param state Estado de la aplicación
 * @return true si se cargó correctamente, false en caso de error
 */
static bool contador_load(ContadorStorageState* state) {
    Storage* storage = furi_record_open(RECORD_STORAGE);
    File* file = storage_file_alloc(storage);
    bool result = false;
    
    if(storage_file_open(file, STORAGE_FILE_PATH, FSAM_READ, FSOM_OPEN_EXISTING)) {
        char buffer[32];
        uint16_t bytes_read = storage_file_read(file, buffer, sizeof(buffer) - 1);
        
        if(bytes_read > 0) {
            buffer[bytes_read] = '\0';
            state->counter = atoi(buffer);
            result = true;
            snprintf(state->status_message, sizeof(state->status_message), "Cargado: %d", state->counter);
            FURI_LOG_I("ContadorStorage", "Contador cargado: %d", state->counter);
        }
        
        storage_file_close(file);
    } else {
        FURI_LOG_W("ContadorStorage", "No existe archivo guardado, iniciando en 0");
        snprintf(state->status_message, sizeof(state->status_message), "Nuevo contador");
    }
    
    storage_file_free(file);
    furi_record_close(RECORD_STORAGE);
    
    return result;
}

/**
 * Callback de dibujo
 */
static void contador_storage_draw_callback(Canvas* canvas, void* context) {
    furi_assert(context);
    ContadorStorageState* state = (ContadorStorageState*)context;
    
    canvas_clear(canvas);
    
    // Título
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str_aligned(canvas, 64, 8, AlignCenter, AlignCenter, "Contador Persistente");
    
    // Línea separadora
    canvas_draw_line(canvas, 0, 13, 128, 13);
    
    // Contador grande en el centro
    canvas_set_font(canvas, FontBigNumbers);
    char counter_str[16];
    snprintf(counter_str, sizeof(counter_str), "%d", state->counter);
    canvas_draw_str_aligned(canvas, 64, 28, AlignCenter, AlignCenter, counter_str);
    
    // Estado de guardado
    canvas_set_font(canvas, FontSecondary);
    if(state->saved) {
        canvas_draw_icon(canvas, 10, 38, &I_Ok_btn_9x9);
        canvas_draw_str(canvas, 22, 46, "Guardado");
    } else {
        canvas_draw_str(canvas, 10, 46, "No guardado");
    }
    
    // Mensaje de estado
    canvas_draw_str_aligned(canvas, 64, 56, AlignCenter, AlignTop, state->status_message);
    
    // Instrucciones en la parte inferior
    canvas_set_font(canvas, FontKeyboard);
    canvas_draw_str(canvas, 2, 64, "^v:+/- OK:Guardar Back:Salir");
}

/**
 * Callback de entrada
 */
static void contador_storage_input_callback(InputEvent* input, void* context) {
    furi_assert(context);
    FuriMessageQueue* queue = (FuriMessageQueue*)context;
    furi_message_queue_put(queue, input, FuriWaitForever);
}

/**
 * Punto de entrada de la aplicación
 */
int32_t contador_storage_app(void* p) {
    UNUSED(p);
    
    // Configuración inicial
    FuriMessageQueue* queue = furi_message_queue_alloc(8, sizeof(InputEvent));
    ContadorStorageState* state = malloc(sizeof(ContadorStorageState));
    state->counter = 0;
    state->saved = false;
    snprintf(state->status_message, sizeof(state->status_message), "Iniciando...");
    
    // Cargar contador guardado
    contador_load(state);
    
    // Configurar GUI
    ViewPort* view_port = view_port_alloc();
    view_port_draw_callback_set(view_port, contador_storage_draw_callback, state);
    view_port_input_callback_set(view_port, contador_storage_input_callback, queue);
    
    Gui* gui = furi_record_open(RECORD_GUI);
    gui_add_view_port(gui, view_port, GuiLayerFullscreen);
    
    NotificationApp* notifications = furi_record_open(RECORD_NOTIFICATION);
    
    // Bucle principal
    InputEvent event;
    bool running = true;
    
    while(running) {
        if(furi_message_queue_get(queue, &event, 100) == FuriStatusOk) {
            if(event.type == InputTypePress) {
                switch(event.key) {
                    case InputKeyUp:
                        state->counter++;
                        state->saved = false;
                        snprintf(state->status_message, sizeof(state->status_message), "Contador: %d", state->counter);
                        break;
                        
                    case InputKeyDown:
                        state->counter--;
                        state->saved = false;
                        snprintf(state->status_message, sizeof(state->status_message), "Contador: %d", state->counter);
                        break;
                        
                    case InputKeyOk:
                        // Guardar el contador
                        if(contador_save(state)) {
                            notification_message(notifications, &sequence_success);
                        } else {
                            notification_message(notifications, &sequence_error);
                        }
                        break;
                        
                    case InputKeyLeft:
                        // Recargar desde archivo
                        if(contador_load(state)) {
                            notification_message(notifications, &sequence_blink_blue_100);
                        }
                        break;
                        
                    case InputKeyBack:
                        // Preguntar si guardar antes de salir (simplificado: auto-guardar)
                        if(!state->saved) {
                            contador_save(state);
                        }
                        running = false;
                        break;
                        
                    default:
                        break;
                }
                
                view_port_update(view_port);
            }
        }
    }
    
    // Limpieza
    gui_remove_view_port(gui, view_port);
    view_port_free(view_port);
    furi_record_close(RECORD_GUI);
    furi_record_close(RECORD_NOTIFICATION);
    furi_message_queue_free(queue);
    free(state);
    
    return 0;
}
