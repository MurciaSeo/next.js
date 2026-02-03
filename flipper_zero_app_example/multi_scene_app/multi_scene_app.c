/**
 * @file multi_scene_app.c
 * @brief Aplicación de ejemplo con múltiples escenas
 * 
 * Demuestra:
 * - ViewDispatcher para gestionar múltiples vistas
 * - Submenu para navegación
 * - TextInput para entrada de texto
 * - Widget para mostrar información
 * - Navegación entre escenas
 */

#include "multi_scene_app.h"

/** Callback para el botón Back del ViewDispatcher */
static bool multi_scene_back_event_callback(void* context) {
    furi_assert(context);
    MultiSceneApp* app = context;
    return view_dispatcher_send_custom_event(app->view_dispatcher, 0);
}

/** Callback para eventos del submenu */
static void multi_scene_submenu_callback(void* context, uint32_t index) {
    furi_assert(context);
    MultiSceneApp* app = context;
    view_dispatcher_send_custom_event(app->view_dispatcher, index);
}

/** Callback para TextInput */
static void multi_scene_text_input_callback(void* context) {
    furi_assert(context);
    MultiSceneApp* app = context;
    
    // Incrementar contador y volver al menú
    app->counter++;
    view_dispatcher_send_custom_event(app->view_dispatcher, 0);
}

/** Callback personalizado para las escenas */
static bool multi_scene_custom_callback(void* context, uint32_t event) {
    furi_assert(context);
    MultiSceneApp* app = context;
    bool consumed = false;
    
    switch(event) {
        case MultiSceneEventShowTextInput:
            multi_scene_text_input_on_enter(app);
            consumed = true;
            break;
            
        case MultiSceneEventShowAbout:
            multi_scene_about_on_enter(app);
            consumed = true;
            break;
            
        case 0:
            // Volver al menú principal
            multi_scene_start_on_enter(app);
            consumed = true;
            break;
    }
    
    return consumed;
}

/**
 * Escena de inicio - Menú principal
 */
void multi_scene_start_on_enter(void* context) {
    MultiSceneApp* app = context;
    
    submenu_reset(app->submenu);
    submenu_set_header(app->submenu, "Menu Principal");
    
    submenu_add_item(
        app->submenu,
        "Ingresar Texto",
        MultiSceneEventShowTextInput,
        multi_scene_submenu_callback,
        app
    );
    
    char counter_text[32];
    snprintf(counter_text, sizeof(counter_text), "Contador: %d", app->counter);
    submenu_add_item(
        app->submenu,
        counter_text,
        MultiSceneEventShowAbout,
        multi_scene_submenu_callback,
        app
    );
    
    submenu_add_item(
        app->submenu,
        "Acerca de",
        MultiSceneEventShowAbout,
        multi_scene_submenu_callback,
        app
    );
    
    view_dispatcher_switch_to_view(app->view_dispatcher, MultiSceneViewSubmenu);
}

/**
 * Escena de entrada de texto
 */
void multi_scene_text_input_on_enter(void* context) {
    MultiSceneApp* app = context;
    
    // Configurar TextInput
    text_input_reset(app->text_input);
    text_input_set_header_text(app->text_input, "Ingresa tu nombre:");
    
    text_input_set_result_callback(
        app->text_input,
        multi_scene_text_input_callback,
        app,
        app->text_buffer,
        sizeof(app->text_buffer),
        true // Clear default text
    );
    
    view_dispatcher_switch_to_view(app->view_dispatcher, MultiSceneViewTextInput);
    
    // Notificación
    notification_message(app->notifications, &sequence_blink_cyan_100);
}

/**
 * Escena "Acerca de"
 */
void multi_scene_about_on_enter(void* context) {
    MultiSceneApp* app = context;
    
    widget_reset(app->widget);
    
    widget_add_string_element(
        app->widget,
        64, 5,
        AlignCenter, AlignCenter,
        FontPrimary,
        "App Multi-Escena"
    );
    
    widget_add_string_element(
        app->widget,
        64, 20,
        AlignCenter, AlignCenter,
        FontSecondary,
        "Version: 1.0"
    );
    
    if(strlen(app->text_buffer) > 0) {
        widget_add_string_element(
            app->widget,
            64, 32,
            AlignCenter, AlignCenter,
            FontSecondary,
            "Hola,"
        );
        
        widget_add_string_element(
            app->widget,
            64, 42,
            AlignCenter, AlignCenter,
            FontPrimary,
            app->text_buffer
        );
    } else {
        widget_add_string_element(
            app->widget,
            64, 35,
            AlignCenter, AlignCenter,
            FontSecondary,
            "¡Hola! No has ingresado tu nombre"
        );
    }
    
    char counter_str[32];
    snprintf(counter_str, sizeof(counter_str), "Visitas: %d", app->counter);
    widget_add_string_element(
        app->widget,
        64, 55,
        AlignCenter, AlignCenter,
        FontSecondary,
        counter_str
    );
    
    view_dispatcher_switch_to_view(app->view_dispatcher, MultiSceneViewWidget);
}

/** Asignar recursos de la aplicación */
static MultiSceneApp* multi_scene_app_alloc() {
    MultiSceneApp* app = malloc(sizeof(MultiSceneApp));
    
    app->counter = 0;
    app->text_buffer[0] = '\0';
    
    // ViewDispatcher
    app->view_dispatcher = view_dispatcher_alloc();
    view_dispatcher_enable_queue(app->view_dispatcher);
    view_dispatcher_set_event_callback_context(app->view_dispatcher, app);
    view_dispatcher_set_custom_event_callback(app->view_dispatcher, multi_scene_custom_callback);
    view_dispatcher_set_navigation_event_callback(app->view_dispatcher, multi_scene_back_event_callback);
    
    // Submenu
    app->submenu = submenu_alloc();
    view_dispatcher_add_view(
        app->view_dispatcher,
        MultiSceneViewSubmenu,
        submenu_get_view(app->submenu)
    );
    
    // TextInput
    app->text_input = text_input_alloc();
    view_dispatcher_add_view(
        app->view_dispatcher,
        MultiSceneViewTextInput,
        text_input_get_view(app->text_input)
    );
    
    // Widget
    app->widget = widget_alloc();
    view_dispatcher_add_view(
        app->view_dispatcher,
        MultiSceneViewWidget,
        widget_get_view(app->widget)
    );
    
    // Notificaciones
    app->notifications = furi_record_open(RECORD_NOTIFICATION);
    
    return app;
}

/** Liberar recursos de la aplicación */
static void multi_scene_app_free(MultiSceneApp* app) {
    furi_assert(app);
    
    // Liberar vistas
    view_dispatcher_remove_view(app->view_dispatcher, MultiSceneViewSubmenu);
    view_dispatcher_remove_view(app->view_dispatcher, MultiSceneViewTextInput);
    view_dispatcher_remove_view(app->view_dispatcher, MultiSceneViewWidget);
    
    submenu_free(app->submenu);
    text_input_free(app->text_input);
    widget_free(app->widget);
    
    view_dispatcher_free(app->view_dispatcher);
    
    furi_record_close(RECORD_NOTIFICATION);
    
    free(app);
}

/** Punto de entrada de la aplicación */
int32_t multi_scene_app(void* p) {
    UNUSED(p);
    
    MultiSceneApp* app = multi_scene_app_alloc();
    
    // Abrir GUI
    Gui* gui = furi_record_open(RECORD_GUI);
    view_dispatcher_attach_to_gui(app->view_dispatcher, gui, ViewDispatcherTypeFullscreen);
    
    // Ir a la escena de inicio
    multi_scene_start_on_enter(app);
    
    // Ejecutar el dispatcher (bucle principal)
    view_dispatcher_run(app->view_dispatcher);
    
    // Limpieza
    furi_record_close(RECORD_GUI);
    multi_scene_app_free(app);
    
    return 0;
}
