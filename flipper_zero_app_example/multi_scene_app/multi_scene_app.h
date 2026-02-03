/**
 * @file multi_scene_app.h
 * @brief Definiciones para aplicación multi-escena
 */

#pragma once

#include <furi.h>
#include <gui/gui.h>
#include <gui/view.h>
#include <gui/view_dispatcher.h>
#include <gui/modules/submenu.h>
#include <gui/modules/text_input.h>
#include <gui/modules/widget.h>
#include <notification/notification_messages.h>

/** Vistas disponibles en la aplicación */
typedef enum {
    MultiSceneViewSubmenu,
    MultiSceneViewTextInput,
    MultiSceneViewWidget,
} MultiSceneView;

/** Escenas disponibles en la aplicación */
typedef enum {
    MultiSceneStart,
    MultiSceneTextInput,
    MultiSceneAbout,
    MultiSceneCount
} MultiSceneIndex;

/** Eventos personalizados de la aplicación */
typedef enum {
    MultiSceneEventShowTextInput,
    MultiSceneEventShowAbout,
} MultiSceneEvent;

/** Estructura principal de la aplicación */
typedef struct {
    ViewDispatcher* view_dispatcher;
    Submenu* submenu;
    TextInput* text_input;
    Widget* widget;
    NotificationApp* notifications;
    
    char text_buffer[64];
    int counter;
} MultiSceneApp;

/** Callbacks de escenas */
void multi_scene_start_on_enter(void* context);
void multi_scene_text_input_on_enter(void* context);
void multi_scene_about_on_enter(void* context);

/** Función auxiliar para cambiar de escena */
void multi_scene_switch_to_next_scene(MultiSceneApp* app, uint32_t scene_index);
