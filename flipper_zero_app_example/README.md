# 🐬 Ejemplos de Aplicaciones para Flipper Zero

Este repositorio contiene ejemplos completos y documentación en español para aprender a desarrollar aplicaciones para Flipper Zero.

## 📚 Contenido

### 📖 Documentación Principal
- **[GUIA_FLIPPER_ZERO_APP.md](../GUIA_FLIPPER_ZERO_APP.md)** - Guía completa paso a paso

### 🎯 Aplicaciones de Ejemplo

#### 1. Hello Flipper (Básica)
**Directorio:** `hello_flipper/`

Aplicación básica que enseña:
- Estructura fundamental de una app
- Dibujo en Canvas
- Manejo de entradas
- Sistema de notificaciones
- Logging

**Nivel:** Principiante 🟢

---

#### 2. Contador con Storage (Intermedia)
**Directorio:** `contador_storage/`

Demuestra:
- Sistema de almacenamiento
- Guardar y cargar datos
- Manejo de archivos
- Persistencia entre sesiones
- Gestión de errores

**Nivel:** Intermedio 🟡

---

#### 3. App Multi-Escena (Avanzada)
**Directorio:** `multi_scene_app/`

Implementa:
- ViewDispatcher
- Múltiples vistas (Submenu, TextInput, Widget)
- Navegación entre escenas
- Sistema de eventos
- Arquitectura escalable

**Nivel:** Avanzado 🔴

---

## 🚀 Inicio Rápido

### 1. Clonar el Firmware de Flipper Zero

```bash
git clone --recursive https://github.com/flipperdevices/flipperzero-firmware.git
cd flipperzero-firmware
```

### 2. Copiar una Aplicación de Ejemplo

```bash
# Ejemplo: Hello Flipper
cp -r /ruta/a/este/repo/hello_flipper applications_user/
```

### 3. Compilar

```bash
./fbt fap_hello_flipper
```

### 4. Instalar en Flipper Zero

El archivo `.fap` generado estará en:
```
build/f7-firmware-D/.extapps/hello_flipper.fap
```

Cópialo a tu Flipper usando:
- qFlipper (recomendado)
- Tarjeta SD directamente
- `./fbt launch_app APPSRC=applications_user/hello_flipper`

## 📖 Ruta de Aprendizaje

### Nivel 1: Fundamentos 🟢

1. Lee la [Guía Completa](../GUIA_FLIPPER_ZERO_APP.md)
2. Compila y prueba **Hello Flipper**
3. Modifica el texto y colores
4. Agrega tu propia funcionalidad simple

### Nivel 2: Almacenamiento y Estado 🟡

1. Estudia **Contador con Storage**
2. Implementa tu propio sistema de guardado
3. Experimenta con diferentes formatos (texto, binario, JSON)
4. Crea una app que guarde configuración

### Nivel 3: Aplicaciones Complejas 🔴

1. Analiza **App Multi-Escena**
2. Crea tu propia aplicación con navegación
3. Implementa vistas personalizadas
4. Usa SceneManager para aplicaciones muy complejas

### Nivel 4: Hardware y Comunicación 🔵

1. Explora APIs de Sub-GHz, NFC, RFID
2. Usa GPIO para hardware externo
3. Implementa protocolos de comunicación
4. Crea aplicaciones IoT

## 🛠️ Herramientas Necesarias

### Software

- **Git** - Control de versiones
- **Python 3.8+** - Requerido por el sistema de compilación
- **qFlipper** - Para actualizar y gestionar el Flipper
- **Editor de código** - VS Code, CLion, etc.

### Hardware

- **Flipper Zero** - El dispositivo
- **Cable USB-C** - Para conexión
- **Tarjeta SD** (opcional) - Para almacenamiento externo

## 📂 Estructura de Archivos

```
flipper_zero_app_example/
│
├── README.md                    # Este archivo
│
├── hello_flipper/               # Ejemplo básico
│   ├── application.fam
│   ├── hello_flipper.c
│   └── README.md
│
├── contador_storage/            # Ejemplo con storage
│   ├── application.fam
│   ├── contador_storage.c
│   └── README.md
│
└── multi_scene_app/             # Ejemplo avanzado
    ├── application.fam
    ├── multi_scene_app.h
    ├── multi_scene_app.c
    └── README.md
```

## 🎯 Casos de Uso Comunes

### Herramientas de Seguridad
- Generadores de payloads
- Decodificadores
- Analizadores de señales

### Utilidades
- Calculadoras especializadas
- Convertidores
- Cronómetros y temporizadores

### Juegos
- Arcade clásicos
- Puzzles
- Juegos de memoria

### IoT y Hardware
- Controladores GPIO
- Sensores
- Automatización

### Educativas
- Tutoriales interactivos
- Demostraciones técnicas
- Herramientas de aprendizaje

## 📚 Recursos Adicionales

### Documentación Oficial
- 🌐 [Developer Portal](https://developer.flipper.net/)
- 📘 [API Documentation](https://developer.flipper.net/flipperzero/doxygen/)
- 💻 [GitHub Firmware](https://github.com/flipperdevices/flipperzero-firmware)

### Comunidad
- 💬 [Discord Oficial](https://flipperzero.one/discord)
- 🗨️ [Foro](https://forum.flipperzero.one/)
- 📱 [Reddit r/flipperzero](https://www.reddit.com/r/flipperzero/)
- 🐦 [Twitter @flipper_zero](https://twitter.com/flipper_zero)

### Colecciones
- 🎨 [Awesome Flipper Zero](https://github.com/djsime1/awesome-flipperzero)
- 📦 [Momentum Firmware](https://github.com/Next-Flip/Momentum-Firmware)
- 🔧 [Unleashed Firmware](https://github.com/DarkFlippers/unleashed-firmware)

## 🤝 Contribuir

¿Has creado una aplicación interesante? ¡Compártela con la comunidad!

1. Documenta tu código
2. Crea un README claro
3. Añade comentarios en español
4. Comparte en el Discord o foro

## ⚠️ Notas Importantes

### Legalidad
- Usa Flipper Zero de manera responsable y legal
- No realices acciones sin autorización
- Respeta la propiedad privada y las leyes locales

### Garantía
- Flashear firmware personalizado puede anular garantías
- Haz backups antes de experimentar
- La comunidad no se hace responsable de daños

### Mejores Prácticas
- Prueba en entornos controlados
- Mantén tu firmware actualizado
- Reporta bugs al repositorio oficial
- Comparte conocimiento con la comunidad

## 🎓 Cursos y Tutoriales

### YouTube (Canales Recomendados)
- **TalkingSasquach** - Tutoriales en inglés
- **KSEC** - Seguridad y hacking
- **Lab401** - Reviews y tutoriales

### Blogs y Artículos
- [Hackster.io Flipper Projects](https://www.hackster.io/flipper-zero)
- [DEV.to Flipper Zero Tag](https://dev.to/t/flipperzero)

## 💡 Ideas para Proyectos

### Principiante
- ✅ Calculadora simple
- ✅ Cronómetro con guardado
- ✅ Bloc de notas básico
- ✅ Generador de contraseñas
- ✅ Conversor de unidades

### Intermedio
- 🔶 Analizador de frecuencias
- 🔶 Cliente UART/Serial
- 🔶 Monitor de sensores
- 🔶 Control remoto IR universal
- 🔶 Gestor de archivos mejorado

### Avanzado
- 🔴 Cliente SSH/Telnet
- 🔴 Sniffer de protocolos
- 🔴 Framework de automatización
- 🔴 Sistema de plugins
- 🔴 Emulador multi-protocolo

## 🏆 Aplicaciones Destacadas

Algunas apps populares de la comunidad:

1. **WiFi Marauder** - Análisis WiFi
2. **Signal Generator** - Generador de señales
3. **Pong** - Juego clásico
4. **Calculator** - Calculadora científica
5. **Music Player** - Reproductor de música

## 📞 Soporte

¿Necesitas ayuda?

1. Revisa la documentación oficial
2. Busca en el foro y Discord
3. Lee issues en GitHub
4. Pregunta en la comunidad (siempre con respeto)

## 📝 Licencia

Estos ejemplos son educativos y de código abierto. Usa, modifica y comparte libremente.

El firmware de Flipper Zero tiene su propia licencia - revísala en el repositorio oficial.

## 🌟 Agradecimientos

- **Flipper Devices** - Por crear Flipper Zero
- **Comunidad** - Por compartir conocimiento
- **Contribuidores** - Por mejorar el ecosistema

---

## 🚀 ¡Comienza Ahora!

1. 📖 Lee la [Guía Completa](../GUIA_FLIPPER_ZERO_APP.md)
2. 💻 Clona el firmware oficial
3. 🎯 Compila tu primer ejemplo
4. 🐬 Flashea a tu Flipper Zero
5. 🎉 ¡Disfruta desarrollando!

**¡Bienvenido al mundo del desarrollo para Flipper Zero!** 🐬✨

---

<p align="center">
  Hecho con ❤️ para la comunidad hispanohablante de Flipper Zero
</p>
