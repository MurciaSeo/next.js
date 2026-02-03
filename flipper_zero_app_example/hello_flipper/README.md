# Hello Flipper - Aplicación de Ejemplo

## 📖 Descripción

Esta es una aplicación de ejemplo para Flipper Zero que demuestra los conceptos básicos del desarrollo de aplicaciones.

## ✨ Características

- **Contador interactivo**: Incrementa y decrementa con los botones
- **Notificaciones**: Vibración y LEDs cuando se alcanzan ciertos valores
- **Manejo de estado**: Demuestra cómo mantener el estado de la aplicación
- **Entrada de usuario**: Manejo completo de todos los botones
- **Logging**: Ejemplos de cómo usar el sistema de logs

## 🎮 Controles

- **↑ (Arriba)**: Incrementa el contador en 1
- **↓ (Abajo)**: Decrementa el contador en 1
- **OK**: Resetea el contador a 0
- **← (Izquierda)**: Muestra LED azul
- **→ (Derecha)**: Muestra LED amarillo
- **🔙 (Back)**: Salir de la aplicación

## 🎯 Funcionalidades Especiales

- Cuando el contador alcanza un múltiplo de 5, el Flipper vibra y muestra un mensaje especial
- El contador de pulsaciones rastrea cuántos botones has presionado en total
- Todos los eventos se registran en el log para depuración

## 🔧 Instalación

### Opción 1: Compilar desde el firmware oficial

1. Clona el firmware de Flipper Zero:
```bash
git clone --recursive https://github.com/flipperdevices/flipperzero-firmware.git
cd flipperzero-firmware
```

2. Copia esta aplicación al directorio correcto:
```bash
cp -r hello_flipper applications_user/
```

3. Compila la aplicación:
```bash
./fbt fap_hello_flipper
```

4. El archivo `.fap` se generará en:
```
build/f7-firmware-D/.extapps/hello_flipper.fap
```

### Opción 2: Copiar directamente

Si ya tienes un `.fap` compilado:

1. Conecta tu Flipper Zero
2. Abre qFlipper
3. Ve a File Manager
4. Navega a `/ext/apps/Misc/`
5. Copia `hello_flipper.fap`

## 🚀 Uso

1. En tu Flipper Zero, ve a: **Applications → Misc → Hello Flipper**
2. Presiona OK para abrir la aplicación
3. Usa los controles descritos arriba
4. Presiona Back para salir

## 📚 Aprendizaje

Esta aplicación enseña:

### 1. Estructura básica
- Cómo definir el punto de entrada (`hello_flipper_app`)
- Cómo estructurar el bucle principal
- Cómo limpiar recursos al salir

### 2. Gestión de GUI
- Uso de Canvas para dibujar
- Configuración de ViewPort
- Actualización de la pantalla

### 3. Manejo de entrada
- Sistema de colas de mensajes
- Procesamiento de eventos de botones
- Diferenciación de tipos de eventos

### 4. Estado de aplicación
- Estructura de estado personalizada
- Pasar contexto a callbacks
- Mantener datos entre eventos

### 5. Notificaciones
- Vibración del dispositivo
- Control de LEDs
- Secuencias predefinidas

### 6. Logging
- Diferentes niveles de log (Debug, Info)
- Depuración de aplicaciones
- Rastreo de flujo de ejecución

## 🎨 Personalización

Puedes modificar esta aplicación para:

- Cambiar los textos mostrados
- Agregar más contadores
- Implementar diferentes acciones para cada botón
- Guardar datos en archivos
- Agregar más pantallas con el sistema de Scenes
- Crear animaciones personalizadas

## 📝 Código Comentado

El código está completamente comentado en español para facilitar el aprendizaje. Cada función incluye:
- Descripción de qué hace
- Parámetros que recibe
- Valor de retorno

## 🐛 Depuración

Para ver los logs en tiempo real:

1. Conecta tu Flipper Zero por USB
2. En el directorio del firmware ejecuta:
```bash
./fbt cli
```
3. En la consola escribe:
```
log
```

Verás todos los mensajes de log de la aplicación.

## 🔄 Próximos Pasos

Una vez que entiendas esta aplicación, puedes:

1. **Agregar almacenamiento**: Guardar el contador en un archivo
2. **Crear múltiples pantallas**: Usar el sistema de Scenes
3. **Agregar menús**: Implementar opciones configurables
4. **Usar sensores**: Leer datos de sensores del Flipper
5. **Comunicación**: Agregar funcionalidad Sub-GHz, NFC, etc.

## 📖 Referencias

- [Documentación oficial de Flipper](https://developer.flipper.net/)
- [Ejemplos en el firmware](https://github.com/flipperdevices/flipperzero-firmware/tree/dev/applications)
- [API Reference](https://developer.flipper.net/flipperzero/doxygen/)

## 💡 Consejos

- Siempre libera los recursos que asignes
- Usa `furi_assert()` para validar punteros
- El sistema operativo Furi es muy robusto, úsalo
- Prueba frecuentemente en el dispositivo real
- Lee el código de otras aplicaciones para aprender

¡Disfruta desarrollando para Flipper Zero! 🐬
