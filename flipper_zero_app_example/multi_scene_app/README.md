# App Multi-Escena

## 📖 Descripción

Esta aplicación demuestra cómo crear una aplicación compleja con múltiples pantallas (escenas) usando el sistema ViewDispatcher de Flipper Zero.

## ✨ Características

- **Navegación entre escenas**: Sistema profesional de navegación
- **Múltiples vistas**: Submenu, TextInput y Widget
- **Estado compartido**: El estado se mantiene entre escenas
- **Eventos personalizados**: Sistema de eventos para comunicación
- **Arquitectura escalable**: Fácil de extender con más escenas

## 🏗️ Arquitectura

### ViewDispatcher

Es el componente central que gestiona:
- Cambio entre vistas
- Eventos de navegación (botón Back)
- Eventos personalizados
- Ciclo de vida de las vistas

### Vistas (Views)

1. **Submenu**: Menú de opciones
2. **TextInput**: Entrada de texto del usuario
3. **Widget**: Pantalla de información estática

### Escenas (Scenes)

1. **Start**: Menú principal
2. **TextInput**: Captura el nombre del usuario
3. **About**: Muestra información y el nombre ingresado

## 🎮 Flujo de Navegación

```
┌─────────────────┐
│  Menú Principal │ ← Inicio
└────────┬────────┘
         │
    ┌────┴────┬──────────────┐
    │         │              │
    ▼         ▼              ▼
┌────────┐ ┌────────┐ ┌──────────┐
│ Texto  │ │ About  │ │ Contador │
└────────┘ └────────┘ └──────────┘
    │         │              │
    └─────────┴──────────────┘
              │
              ▼
      [Botón Back]
```

## 💻 Componentes Principales

### 1. ViewDispatcher

```c
// Crear
ViewDispatcher* dispatcher = view_dispatcher_alloc();
view_dispatcher_enable_queue(dispatcher);

// Configurar callbacks
view_dispatcher_set_event_callback_context(dispatcher, app);
view_dispatcher_set_custom_event_callback(dispatcher, custom_callback);
view_dispatcher_set_navigation_event_callback(dispatcher, back_callback);

// Agregar vistas
view_dispatcher_add_view(dispatcher, ViewIndex, view);

// Cambiar de vista
view_dispatcher_switch_to_view(dispatcher, ViewIndex);

// Ejecutar (bucle principal)
view_dispatcher_run(dispatcher);
```

### 2. Submenu

```c
// Crear
Submenu* submenu = submenu_alloc();

// Configurar
submenu_reset(submenu);
submenu_set_header(submenu, "Título");

// Agregar items
submenu_add_item(
    submenu,
    "Opción 1",
    EventId,
    callback,
    context
);

// Obtener vista
View* view = submenu_get_view(submenu);
```

### 3. TextInput

```c
// Crear
TextInput* text_input = text_input_alloc();

// Configurar
text_input_reset(text_input);
text_input_set_header_text(text_input, "Ingresa texto:");

text_input_set_result_callback(
    text_input,
    callback,
    context,
    buffer,
    buffer_size,
    clear_default
);

// Obtener vista
View* view = text_input_get_view(text_input);
```

### 4. Widget

```c
// Crear
Widget* widget = widget_alloc();

// Configurar
widget_reset(widget);

// Agregar elementos
widget_add_string_element(
    widget,
    x, y,
    AlignCenter, AlignCenter,
    FontPrimary,
    "Texto"
);

widget_add_button_element(
    widget,
    GuiButtonTypeLeft,
    "Atrás",
    callback,
    context
);

// Obtener vista
View* view = widget_get_view(widget);
```

## 🔄 Sistema de Eventos

### Eventos Personalizados

```c
typedef enum {
    MyEventAction1,
    MyEventAction2,
} MyEvents;

// Enviar evento
view_dispatcher_send_custom_event(dispatcher, MyEventAction1);

// Manejar evento
static bool custom_event_callback(void* context, uint32_t event) {
    MyApp* app = context;
    bool consumed = false;
    
    switch(event) {
        case MyEventAction1:
            // Manejar acción 1
            consumed = true;
            break;
        case MyEventAction2:
            // Manejar acción 2
            consumed = true;
            break;
    }
    
    return consumed;
}
```

### Evento de Navegación (Back)

```c
static bool back_event_callback(void* context) {
    MyApp* app = context;
    
    // Manejar el botón Back
    // Retornar true para consumir el evento
    // Retornar false para permitir comportamiento por defecto
    
    return view_dispatcher_send_custom_event(app->view_dispatcher, EventBack);
}
```

## 📚 Vistas Disponibles en Flipper

### Módulos Pre-construidos

1. **Submenu** - Menús de opciones
2. **Menu** - Menú con iconos
3. **TextInput** - Entrada de texto
4. **ByteInput** - Entrada de bytes/hex
5. **Widget** - Información estática con elementos
6. **Popup** - Mensajes emergentes
7. **DialogEx** - Diálogos con botones
8. **Loading** - Indicador de carga
9. **TextBox** - Texto desplazable
10. **EmptyScreen** - Pantalla vacía con mensaje

### Vistas Personalizadas

Puedes crear tus propias vistas:

```c
View* custom_view = view_alloc();
view_set_draw_callback(custom_view, draw_callback);
view_set_input_callback(custom_view, input_callback);
view_set_context(custom_view, app);
```

## 🎯 Patrones de Diseño

### Patrón Scene Manager (Avanzado)

Para aplicaciones muy complejas, usa SceneManager:

```c
#include <gui/scene_manager.h>

// Definir escenas
typedef enum {
    MySceneStart,
    MySceneSettings,
    MySceneCount
} MyScene;

// Crear scene manager
SceneManager* scene_manager = scene_manager_alloc(&scene_handlers, app);

// Handlers de escenas
bool my_scene_start_on_event(void* context, SceneManagerEvent event);
void my_scene_start_on_enter(void* context);
void my_scene_start_on_exit(void* context);

// Array de handlers
const SceneManagerHandlers scene_handlers = {
    .on_enter_handlers = {
        [MySceneStart] = my_scene_start_on_enter,
    },
    .on_event_handlers = {
        [MySceneStart] = my_scene_start_on_event,
    },
    .on_exit_handlers = {
        [MySceneStart] = my_scene_start_on_exit,
    },
    .scene_num = MySceneCount,
};
```

## 🛠️ Estructura de Proyecto

```
multi_scene_app/
├── application.fam          # Manifiesto
├── multi_scene_app.h        # Definiciones
├── multi_scene_app.c        # Código principal
├── scenes/                  # Directorio de escenas (opcional)
│   ├── scene_start.c
│   ├── scene_text_input.c
│   └── scene_about.c
└── views/                   # Vistas personalizadas (opcional)
    └── custom_view.c
```

## 💡 Consejos

1. **Un ViewDispatcher por aplicación**: Gestiona todas las vistas
2. **Estado compartido**: Usa una estructura global para el estado
3. **Eventos claros**: Define enums para eventos personalizados
4. **Limpieza adecuada**: Siempre libera recursos en orden inverso
5. **Separación de responsabilidades**: Una función por escena

## 🚀 Extensiones Posibles

1. **Más escenas**: Agregar configuración, juegos, etc.
2. **Persistencia**: Guardar el nombre y contador
3. **Animaciones**: Transiciones entre escenas
4. **Validación**: Validar entrada de texto
5. **Confirmaciones**: Diálogos de confirmación al salir

## 📖 Referencias

- [ViewDispatcher API](https://developer.flipper.net/flipperzero/doxygen/view__dispatcher_8h.html)
- [GUI Modules](https://developer.flipper.net/flipperzero/doxygen/group__gui__modules.html)
- [Scene Manager](https://developer.flipper.net/flipperzero/doxygen/scene__manager_8h.html)

## 🎓 Siguientes Pasos

1. Estudia aplicaciones oficiales como "Settings"
2. Experimenta agregando más vistas
3. Implementa tu propia vista personalizada
4. Migra a SceneManager para mayor control

¡Este es el patrón que usan las aplicaciones profesionales de Flipper Zero! 🚀
