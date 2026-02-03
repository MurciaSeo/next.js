# Contador con Storage

## 📖 Descripción

Esta aplicación demuestra cómo usar el sistema de almacenamiento de Flipper Zero para guardar y cargar datos de forma persistente en la tarjeta SD.

## ✨ Características

- **Persistencia de datos**: El contador se guarda en un archivo
- **Auto-carga**: Al abrir la app, carga el último valor guardado
- **Auto-guardado**: Guarda automáticamente al salir si hay cambios
- **Feedback visual**: Indica si los datos están guardados o no
- **Manejo de errores**: Gestión robusta de errores de archivo

## 🎮 Controles

- **↑ (Arriba)**: Incrementa el contador
- **↓ (Abajo)**: Decrementa el contador
- **OK**: Guarda manualmente el contador
- **← (Izquierda)**: Recarga desde el archivo guardado
- **🔙 (Back)**: Guarda automáticamente y sale

## 📂 Almacenamiento

La aplicación guarda los datos en:
```
/ext/apps_data/contador/contador.txt
```

Este directorio se crea automáticamente si no existe.

## 💡 Conceptos de Storage

### 1. Rutas de archivo

```c
// Ruta en la SD externa (tarjeta SD)
#define STORAGE_FILE_PATH EXT_PATH("apps_data/mi_app/datos.txt")

// Ruta en la memoria interna
#define STORAGE_FILE_PATH INT_PATH("mi_app/datos.txt")
```

### 2. Crear directorios

```c
Storage* storage = furi_record_open(RECORD_STORAGE);
storage_common_mkdir(storage, STORAGE_DIR_PATH);
furi_record_close(RECORD_STORAGE);
```

### 3. Escribir archivos

```c
Storage* storage = furi_record_open(RECORD_STORAGE);
File* file = storage_file_alloc(storage);

if(storage_file_open(file, path, FSAM_WRITE, FSOM_CREATE_ALWAYS)) {
    storage_file_write(file, data, data_length);
    storage_file_close(file);
}

storage_file_free(file);
furi_record_close(RECORD_STORAGE);
```

### 4. Leer archivos

```c
Storage* storage = furi_record_open(RECORD_STORAGE);
File* file = storage_file_alloc(storage);

if(storage_file_open(file, path, FSAM_READ, FSOM_OPEN_EXISTING)) {
    char buffer[256];
    uint16_t bytes = storage_file_read(file, buffer, sizeof(buffer));
    buffer[bytes] = '\0'; // Null-terminate
    storage_file_close(file);
}

storage_file_free(file);
furi_record_close(RECORD_STORAGE);
```

### 5. Verificar existencia

```c
Storage* storage = furi_record_open(RECORD_STORAGE);
bool exists = storage_file_exists(storage, path);
furi_record_close(RECORD_STORAGE);
```

### 6. Eliminar archivos

```c
Storage* storage = furi_record_open(RECORD_STORAGE);
storage_common_remove(storage, path);
furi_record_close(RECORD_STORAGE);
```

## 🔧 Modos de Apertura

### FSAM (File System Access Mode)
- `FSAM_READ` - Solo lectura
- `FSAM_WRITE` - Solo escritura
- `FSAM_READ_WRITE` - Lectura y escritura

### FSOM (File System Open Mode)
- `FSOM_OPEN_EXISTING` - Abre archivo existente, falla si no existe
- `FSOM_OPEN_ALWAYS` - Abre si existe, crea si no existe
- `FSOM_OPEN_APPEND` - Abre para añadir al final
- `FSOM_CREATE_NEW` - Crea nuevo, falla si existe
- `FSOM_CREATE_ALWAYS` - Crea nuevo, sobrescribe si existe

## 📊 Formatos de Datos

### Texto simple (usado en este ejemplo)
```c
// Escribir
char buffer[32];
int length = snprintf(buffer, sizeof(buffer), "%d", value);
storage_file_write(file, buffer, length);

// Leer
char buffer[32];
uint16_t bytes = storage_file_read(file, buffer, sizeof(buffer) - 1);
buffer[bytes] = '\0';
int value = atoi(buffer);
```

### Binario
```c
// Escribir estructura
MyStruct data;
storage_file_write(file, &data, sizeof(MyStruct));

// Leer estructura
MyStruct data;
storage_file_read(file, &data, sizeof(MyStruct));
```

### JSON (usando FuriString)
```c
// Escribir JSON
FuriString* json = furi_string_alloc();
furi_string_printf(json, "{\"counter\":%d,\"name\":\"%s\"}", counter, name);
storage_file_write(file, furi_string_get_cstr(json), furi_string_size(json));
furi_string_free(json);
```

## 🛡️ Buenas Prácticas

1. **Siempre cierra archivos y libera recursos**
```c
storage_file_close(file);
storage_file_free(file);
furi_record_close(RECORD_STORAGE);
```

2. **Verifica los valores de retorno**
```c
if(!storage_file_open(...)) {
    FURI_LOG_E("TAG", "Error abriendo archivo");
    return false;
}
```

3. **Crea directorios antes de escribir**
```c
storage_common_mkdir(storage, STORAGE_DIR_PATH);
```

4. **Usa rutas en EXT para datos de usuario**
```c
// Correcto - datos persistentes en SD
#define PATH EXT_PATH("apps_data/mi_app/datos.txt")

// Evitar - memoria interna limitada
#define PATH INT_PATH("datos.txt")
```

5. **Maneja archivos que no existen**
```c
if(storage_file_exists(storage, path)) {
    // Cargar datos
} else {
    // Usar valores por defecto
}
```

## 🐛 Depuración

Logs útiles para depurar storage:

```c
FURI_LOG_I("TAG", "Guardando en: %s", path);
FURI_LOG_D("TAG", "Bytes escritos: %d", bytes);
FURI_LOG_E("TAG", "Error al abrir archivo");
```

## 🚀 Extensiones Posibles

1. **Múltiples archivos**: Guardar diferentes tipos de datos
2. **Configuración**: Archivo de configuración JSON
3. **Logs**: Guardar historial de acciones
4. **Exportar datos**: Generar reportes en formato legible
5. **Backup**: Crear copias de seguridad automáticas

## 📚 Referencias

- [Storage API](https://developer.flipper.net/flipperzero/doxygen/group__storage.html)
- [File System](https://developer.flipper.net/flipperzero/doxygen/structFile.html)

¡Ahora puedes crear aplicaciones que recuerden datos entre sesiones! 💾
