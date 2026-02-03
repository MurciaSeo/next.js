/**
 * Aplicación Avanzada con Menú para Flipper Zero
 * 
 * Esta aplicación demuestra conceptos más avanzados:
 * - Sistema de menús con Submenu
 * - View Dispatcher para múltiples vistas
 * - Almacenamiento de datos en archivo
 * - Diálogos de confirmación
 * - Scene Manager (gestor de escenas)
 * 
 * Autor: Tu Nombre
 * Versión: 1.0
 */

#include <furi.h>
#include <furi_hal.h>
#include <gui/gui.h>
#include <gui/view_dispatcher.h>
#include <gui/scene_manager.h>
#include <gui/modules/submenu.h>
#include <gui/modules/popup.h>
#include <gui/modules/text_input.h>
#include <gui/modules/variable_item_list.h>
#include <notification/notification_messages.h>
#include <storage/storage.h>
#include <dialogs/dialogs.h>
#include <stdlib.h>
#include <string.h>

// ============================================================================
// CONSTANTES Y DEFINICIONES
// ============================================================================

#define TAG "AppConMenu"

// Archivo de configuración
#define CONFIG_FILE_PATH APP_DATA_PATH("config.txt")

// IDs de vistas
typedef enum {
    AppViewMenu,        // Vista del menú principal
    AppViewPopup,       // Vista de popup/mensaje
    AppViewTextInput,   // Vista de entrada de texto
    AppViewSettings,    // Vista de configuración
} AppView;

// IDs de escenas
typedef enum {
    AppSceneMenu,       // Escena del menú
    AppSceneAbout,      // Escena de información
    AppSceneSettings,   // Escena de configuración
    AppSceneTextInput,  // Escena de entrada de texto
    AppSceneCount,      // Total de escenas (mantener al final)
} AppScene;

// IDs de items del menú
typedef enum {
    MenuItemHello,
    MenuItemCounter,
    MenuItemSettings,
    MenuItemAbout,
    MenuItemExit,
} MenuItems;

// ============================================================================
// ESTRUCTURA DE LA APLICACIÓN
// ============================================================================

typedef struct {
    // Servicios del sistema
    Gui* gui;
    NotificationApp* notifications;
    Storage* storage;
    DialogsApp* dialogs;
    
    // Gestor de vistas
    ViewDispatcher* view_dispatcher;
    SceneManager* scene_manager;
    
    // Módulos de UI
    Submenu* submenu;
    Popup* popup;
    TextInput* text_input;
    VariableItemList* variable_item_list;
    
    // Estado de la aplicación
    uint32_t counter;
    char username[32];
    uint8_t brightness;
    bool sound_enabled;
    
    // Buffer para entrada de texto
    char text_buffer[64];
} AppConMenu;

// ============================================================================
// DECLARACIONES ADELANTADAS
// ============================================================================

// Handlers de escenas
void app_scene_menu_on_enter(void* context);
bool app_scene_menu_on_event(void* context, SceneManagerEvent event);
void app_scene_menu_on_exit(void* context);

void app_scene_about_on_enter(void* context);
bool app_scene_about_on_event(void* context, SceneManagerEvent event);
void app_scene_about_on_exit(void* context);

void app_scene_settings_on_enter(void* context);
bool app_scene_settings_on_event(void* context, SceneManagerEvent event);
void app_scene_settings_on_exit(void* context);

void app_scene_text_input_on_enter(void* context);
bool app_scene_text_input_on_event(void* context, SceneManagerEvent event);
void app_scene_text_input_on_exit(void* context);

// ============================================================================
// TABLA DE ESCENAS
// ============================================================================

// Handlers de entrada a escenas
void (*const app_scene_on_enter_handlers[])(void*) = {
    app_scene_menu_on_enter,
    app_scene_about_on_enter,
    app_scene_settings_on_enter,
    app_scene_text_input_on_enter,
};

// Handlers de eventos de escenas
bool (*const app_scene_on_event_handlers[])(void*, SceneManagerEvent) = {
    app_scene_menu_on_event,
    app_scene_about_on_event,
    app_scene_settings_on_event,
    app_scene_text_input_on_event,
};

// Handlers de salida de escenas
void (*const app_scene_on_exit_handlers[])(void*) = {
    app_scene_menu_on_exit,
    app_scene_about_on_exit,
    app_scene_settings_on_exit,
    app_scene_text_input_on_exit,
};

// Configuración del gestor de escenas
const SceneManagerHandlers app_scene_handlers = {
    .on_enter_handlers = app_scene_on_enter_handlers,
    .on_event_handlers = app_scene_on_event_handlers,
    .on_exit_handlers = app_scene_on_exit_handlers,
    .scene_num = AppSceneCount,
};

// ============================================================================
// FUNCIONES DE ALMACENAMIENTO
// ============================================================================

/**
 * Guarda la configuración en un archivo
 */
static void app_save_config(AppConMenu* app) {
    Storage* storage = app->storage;
    File* file = storage_file_alloc(storage);
    
    if(storage_file_open(file, CONFIG_FILE_PATH, FSAM_WRITE, FSOM_CREATE_ALWAYS)) {
        FuriString* data = furi_string_alloc();
        furi_string_printf(data, "%lu\n%s\n%d\n%d\n",
            app->counter,
            app->username,
            app->brightness,
            app->sound_enabled ? 1 : 0
        );
        
        storage_file_write(file, furi_string_get_cstr(data), furi_string_size(data));
        storage_file_close(file);
        furi_string_free(data);
        
        FURI_LOG_I(TAG, "Configuración guardada");
    } else {
        FURI_LOG_E(TAG, "Error al guardar configuración");
    }
    
    storage_file_free(file);
}

/**
 * Carga la configuración desde un archivo
 */
static void app_load_config(AppConMenu* app) {
    Storage* storage = app->storage;
    File* file = storage_file_alloc(storage);
    
    // Valores por defecto
    app->counter = 0;
    strcpy(app->username, "Usuario");
    app->brightness = 100;
    app->sound_enabled = true;
    
    if(storage_file_open(file, CONFIG_FILE_PATH, FSAM_READ, FSOM_OPEN_EXISTING)) {
        char buffer[128];
        uint16_t bytes_read = storage_file_read(file, buffer, sizeof(buffer) - 1);
        buffer[bytes_read] = '\0';
        
        // Parsear datos (formato simple: una línea por valor)
        char* line = strtok(buffer, "\n");
        if(line) app->counter = atol(line);
        
        line = strtok(NULL, "\n");
        if(line) strncpy(app->username, line, sizeof(app->username) - 1);
        
        line = strtok(NULL, "\n");
        if(line) app->brightness = atoi(line);
        
        line = strtok(NULL, "\n");
        if(line) app->sound_enabled = (atoi(line) == 1);
        
        storage_file_close(file);
        FURI_LOG_I(TAG, "Configuración cargada");
    } else {
        FURI_LOG_I(TAG, "No existe configuración, usando valores por defecto");
    }
    
    storage_file_free(file);
}

// ============================================================================
// CALLBACKS DEL MENÚ
// ============================================================================

/**
 * Callback cuando se selecciona un item del menú
 */
static void app_submenu_callback(void* context, uint32_t index) {
    furi_assert(context);
    AppConMenu* app = context;
    
    // Enviar evento personalizado al scene manager
    scene_manager_handle_custom_event(app->scene_manager, index);
}

// ============================================================================
// CALLBACKS DEL POPUP
// ============================================================================

/**
 * Callback cuando se cierra el popup
 */
static void app_popup_callback(void* context) {
    furi_assert(context);
    AppConMenu* app = context;
    
    scene_manager_search_and_switch_to_previous_scene(app->scene_manager, AppSceneMenu);
}

// ============================================================================
// CALLBACKS DE TEXT INPUT
// ============================================================================

/**
 * Callback cuando se completa la entrada de texto
 */
static void app_text_input_callback(void* context) {
    furi_assert(context);
    AppConMenu* app = context;
    
    // Guardar el texto ingresado
    strncpy(app->username, app->text_buffer, sizeof(app->username) - 1);
    app_save_config(app);
    
    // Volver al menú
    scene_manager_search_and_switch_to_previous_scene(app->scene_manager, AppSceneMenu);
}

// ============================================================================
// IMPLEMENTACIÓN DE ESCENAS
// ============================================================================

// --- ESCENA: MENÚ ---

void app_scene_menu_on_enter(void* context) {
    AppConMenu* app = context;
    
    submenu_reset(app->submenu);
    
    // Agregar items al menú
    submenu_add_item(app->submenu, "Saludar", MenuItemHello, app_submenu_callback, app);
    
    FuriString* counter_text = furi_string_alloc();
    furi_string_printf(counter_text, "Contador: %lu", app->counter);
    submenu_add_item(app->submenu, furi_string_get_cstr(counter_text), 
                     MenuItemCounter, app_submenu_callback, app);
    furi_string_free(counter_text);
    
    submenu_add_item(app->submenu, "Configuracion", MenuItemSettings, app_submenu_callback, app);
    submenu_add_item(app->submenu, "Acerca de", MenuItemAbout, app_submenu_callback, app);
    submenu_add_item(app->submenu, "Salir", MenuItemExit, app_submenu_callback, app);
    
    view_dispatcher_switch_to_view(app->view_dispatcher, AppViewMenu);
}

bool app_scene_menu_on_event(void* context, SceneManagerEvent event) {
    AppConMenu* app = context;
    bool consumed = false;
    
    if(event.type == SceneManagerEventTypeCustom) {
        switch(event.event) {
            case MenuItemHello:
                // Mostrar saludo
                scene_manager_next_scene(app->scene_manager, AppSceneAbout);
                consumed = true;
                break;
                
            case MenuItemCounter:
                // Incrementar contador
                app->counter++;
                app_save_config(app);
                
                // Vibrar
                notification_message(app->notifications, &sequence_single_vibro);
                
                // Refrescar menú
                scene_manager_next_scene(app->scene_manager, AppSceneMenu);
                consumed = true;
                break;
                
            case MenuItemSettings:
                scene_manager_next_scene(app->scene_manager, AppSceneTextInput);
                consumed = true;
                break;
                
            case MenuItemAbout:
                scene_manager_next_scene(app->scene_manager, AppSceneAbout);
                consumed = true;
                break;
                
            case MenuItemExit:
                // Salir de la aplicación
                view_dispatcher_stop(app->view_dispatcher);
                consumed = true;
                break;
        }
    }
    
    return consumed;
}

void app_scene_menu_on_exit(void* context) {
    AppConMenu* app = context;
    submenu_reset(app->submenu);
}

// --- ESCENA: ACERCA DE ---

void app_scene_about_on_enter(void* context) {
    AppConMenu* app = context;
    
    popup_reset(app->popup);
    
    FuriString* text = furi_string_alloc();
    furi_string_printf(text, 
        "Hola %s!\n\n"
        "App con Menu v1.0\n"
        "Tutorial Flipper Zero",
        app->username
    );
    
    popup_set_header(app->popup, "Informacion", 64, 10, AlignCenter, AlignTop);
    popup_set_text(app->popup, furi_string_get_cstr(text), 64, 30, AlignCenter, AlignTop);
    popup_set_callback(app->popup, app_popup_callback);
    popup_set_context(app->popup, app);
    popup_set_timeout(app->popup, 3000);  // 3 segundos
    popup_enable_timeout(app->popup);
    
    furi_string_free(text);
    
    view_dispatcher_switch_to_view(app->view_dispatcher, AppViewPopup);
}

bool app_scene_about_on_event(void* context, SceneManagerEvent event) {
    UNUSED(context);
    UNUSED(event);
    return false;
}

void app_scene_about_on_exit(void* context) {
    AppConMenu* app = context;
    popup_reset(app->popup);
}

// --- ESCENA: CONFIGURACIÓN (entrada de texto) ---

void app_scene_text_input_on_enter(void* context) {
    AppConMenu* app = context;
    
    text_input_reset(app->text_input);
    
    // Copiar nombre actual al buffer
    strncpy(app->text_buffer, app->username, sizeof(app->text_buffer) - 1);
    
    text_input_set_header_text(app->text_input, "Ingresa tu nombre:");
    text_input_set_result_callback(
        app->text_input,
        app_text_input_callback,
        app,
        app->text_buffer,
        sizeof(app->text_buffer),
        true  // Limpiar buffer al iniciar
    );
    
    view_dispatcher_switch_to_view(app->view_dispatcher, AppViewTextInput);
}

bool app_scene_text_input_on_event(void* context, SceneManagerEvent event) {
    UNUSED(context);
    UNUSED(event);
    return false;
}

void app_scene_text_input_on_exit(void* context) {
    AppConMenu* app = context;
    text_input_reset(app->text_input);
}

// --- ESCENA: CONFIGURACIÓN (placeholder) ---

void app_scene_settings_on_enter(void* context) {
    UNUSED(context);
    // Implementar configuración avanzada aquí
}

bool app_scene_settings_on_event(void* context, SceneManagerEvent event) {
    UNUSED(context);
    UNUSED(event);
    return false;
}

void app_scene_settings_on_exit(void* context) {
    UNUSED(context);
}

// ============================================================================
// CALLBACKS DEL VIEW DISPATCHER
// ============================================================================

/**
 * Callback de navegación (botón atrás)
 */
static bool app_navigation_callback(void* context) {
    furi_assert(context);
    AppConMenu* app = context;
    return scene_manager_handle_back_event(app->scene_manager);
}

/**
 * Callback de eventos personalizados
 */
static bool app_custom_event_callback(void* context, uint32_t event) {
    furi_assert(context);
    AppConMenu* app = context;
    return scene_manager_handle_custom_event(app->scene_manager, event);
}

// ============================================================================
// INICIALIZACIÓN Y LIMPIEZA
// ============================================================================

/**
 * Inicializa la aplicación
 */
static AppConMenu* app_alloc() {
    AppConMenu* app = malloc(sizeof(AppConMenu));
    
    // Abrir servicios del sistema
    app->gui = furi_record_open(RECORD_GUI);
    app->notifications = furi_record_open(RECORD_NOTIFICATION);
    app->storage = furi_record_open(RECORD_STORAGE);
    app->dialogs = furi_record_open(RECORD_DIALOGS);
    
    // Crear view dispatcher
    app->view_dispatcher = view_dispatcher_alloc();
    view_dispatcher_enable_queue(app->view_dispatcher);
    view_dispatcher_set_event_callback_context(app->view_dispatcher, app);
    view_dispatcher_set_navigation_event_callback(app->view_dispatcher, app_navigation_callback);
    view_dispatcher_set_custom_event_callback(app->view_dispatcher, app_custom_event_callback);
    
    // Crear scene manager
    app->scene_manager = scene_manager_alloc(&app_scene_handlers, app);
    
    // Crear módulos de UI
    app->submenu = submenu_alloc();
    view_dispatcher_add_view(app->view_dispatcher, AppViewMenu, submenu_get_view(app->submenu));
    
    app->popup = popup_alloc();
    view_dispatcher_add_view(app->view_dispatcher, AppViewPopup, popup_get_view(app->popup));
    
    app->text_input = text_input_alloc();
    view_dispatcher_add_view(app->view_dispatcher, AppViewTextInput, 
                             text_input_get_view(app->text_input));
    
    app->variable_item_list = variable_item_list_alloc();
    view_dispatcher_add_view(app->view_dispatcher, AppViewSettings, 
                             variable_item_list_get_view(app->variable_item_list));
    
    // Conectar a la GUI
    view_dispatcher_attach_to_gui(app->view_dispatcher, app->gui, ViewDispatcherTypeFullscreen);
    
    // Cargar configuración
    app_load_config(app);
    
    FURI_LOG_I(TAG, "Aplicación inicializada");
    
    return app;
}

/**
 * Libera los recursos de la aplicación
 */
static void app_free(AppConMenu* app) {
    furi_assert(app);
    
    // Guardar configuración antes de salir
    app_save_config(app);
    
    // Remover y liberar vistas
    view_dispatcher_remove_view(app->view_dispatcher, AppViewMenu);
    view_dispatcher_remove_view(app->view_dispatcher, AppViewPopup);
    view_dispatcher_remove_view(app->view_dispatcher, AppViewTextInput);
    view_dispatcher_remove_view(app->view_dispatcher, AppViewSettings);
    
    submenu_free(app->submenu);
    popup_free(app->popup);
    text_input_free(app->text_input);
    variable_item_list_free(app->variable_item_list);
    
    // Liberar scene manager y view dispatcher
    scene_manager_free(app->scene_manager);
    view_dispatcher_free(app->view_dispatcher);
    
    // Cerrar servicios del sistema
    furi_record_close(RECORD_GUI);
    furi_record_close(RECORD_NOTIFICATION);
    furi_record_close(RECORD_STORAGE);
    furi_record_close(RECORD_DIALOGS);
    
    free(app);
    
    FURI_LOG_I(TAG, "Aplicación liberada");
}

// ============================================================================
// PUNTO DE ENTRADA
// ============================================================================

/**
 * Punto de entrada principal
 */
int32_t app_con_menu(void* p) {
    UNUSED(p);
    
    FURI_LOG_I(TAG, "Iniciando aplicación");
    
    // Inicializar
    AppConMenu* app = app_alloc();
    
    // Iniciar en la escena del menú
    scene_manager_next_scene(app->scene_manager, AppSceneMenu);
    
    // Ejecutar view dispatcher (bucle principal)
    view_dispatcher_run(app->view_dispatcher);
    
    // Limpiar
    app_free(app);
    
    FURI_LOG_I(TAG, "Aplicación terminada");
    
    return 0;
}
