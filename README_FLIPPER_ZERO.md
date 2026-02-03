# 🐬 Recursos Completos para Desarrollo en Flipper Zero

¡Bienvenido! Este repositorio contiene todo lo que necesitas para empezar a crear tus propias aplicaciones para Flipper Zero en español.

## 📚 ¿Qué encontrarás aquí?

### 📖 Documentación Completa

1. **[GUIA_FLIPPER_ZERO_APP.md](GUIA_FLIPPER_ZERO_APP.md)**
   - Guía paso a paso desde cero
   - Estructura de aplicaciones
   - Compilación e instalación
   - APIs principales explicadas
   - Buenas prácticas
   - Recursos útiles

### 💻 Ejemplos de Código

Todos los ejemplos están en: **[flipper_zero_app_example/](flipper_zero_app_example/)**

#### 🟢 Nivel Básico: Hello Flipper
- Aplicación básica completa
- Dibujo en Canvas
- Manejo de entradas
- Notificaciones
- Sistema de logging
- **[Ver código](flipper_zero_app_example/hello_flipper/)**

#### 🟡 Nivel Intermedio: Contador con Storage
- Sistema de almacenamiento
- Guardar y cargar datos
- Persistencia entre sesiones
- Manejo de errores
- **[Ver código](flipper_zero_app_example/contador_storage/)**

#### 🔴 Nivel Avanzado: App Multi-Escena
- ViewDispatcher
- Múltiples vistas (Submenu, TextInput, Widget)
- Navegación compleja
- Sistema de eventos
- Arquitectura escalable
- **[Ver código](flipper_zero_app_example/multi_scene_app/)**

### 📘 Referencias Adicionales

- **[APIS_COMUNES.md](flipper_zero_app_example/APIS_COMUNES.md)** - Referencia rápida de APIs más usadas
- **[TRUCOS_Y_CONSEJOS.md](flipper_zero_app_example/TRUCOS_Y_CONSEJOS.md)** - Tips, trucos y soluciones a problemas comunes
- **[IDEAS_PROYECTOS.md](flipper_zero_app_example/IDEAS_PROYECTOS.md)** - 30+ ideas de proyectos organizadas por dificultad

### 🛠️ Herramientas

- **[compile_app.sh](flipper_zero_app_example/compile_app.sh)** - Script para compilar aplicaciones fácilmente

## 🚀 Inicio Rápido

### 1. Preparar el Entorno

```bash
# Clonar el firmware oficial de Flipper Zero
git clone --recursive https://github.com/flipperdevices/flipperzero-firmware.git
cd flipperzero-firmware

# Primera compilación (instala dependencias)
./fbt
```

### 2. Probar un Ejemplo

```bash
# Copiar una aplicación de ejemplo
cp -r /ruta/a/este/repo/flipper_zero_app_example/hello_flipper applications_user/

# Compilar
./fbt fap_hello_flipper

# El archivo .fap estará en:
# build/f7-firmware-D/.extapps/hello_flipper.fap
```

### 3. Instalar en Flipper Zero

**Opción A: qFlipper (Recomendado)**
1. Abre qFlipper
2. Conecta tu Flipper Zero
3. Ve a File Manager
4. Navega a `/ext/apps/Misc/`
5. Copia el archivo `.fap`

**Opción B: Comando directo**
```bash
./fbt launch_app APPSRC=applications_user/hello_flipper
```

**Opción C: Tarjeta SD**
1. Extrae la SD del Flipper
2. Copia el `.fap` a `SD:/apps/Misc/`
3. Reinserta la SD

## 📖 Ruta de Aprendizaje Recomendada

### Paso 1: Lee la Guía Principal (30 min)
📄 [GUIA_FLIPPER_ZERO_APP.md](GUIA_FLIPPER_ZERO_APP.md)

### Paso 2: Compila y Prueba Hello Flipper (1 hora)
💻 [hello_flipper/](flipper_zero_app_example/hello_flipper/)
- Compila el ejemplo
- Ejecuta en tu Flipper
- Modifica el código
- Observa los cambios

### Paso 3: Estudia el Almacenamiento (2 horas)
💾 [contador_storage/](flipper_zero_app_example/contador_storage/)
- Aprende a guardar datos
- Implementa persistencia
- Maneja errores

### Paso 4: Domina la Navegación (3 horas)
🎯 [multi_scene_app/](flipper_zero_app_example/multi_scene_app/)
- Múltiples pantallas
- Sistema de eventos
- Arquitectura profesional

### Paso 5: Consulta Referencias Según Necesites
📚 [APIS_COMUNES.md](flipper_zero_app_example/APIS_COMUNES.md) - Cuando necesites usar APIs específicas
💡 [TRUCOS_Y_CONSEJOS.md](flipper_zero_app_example/TRUCOS_Y_CONSEJOS.md) - Cuando tengas problemas
🎨 [IDEAS_PROYECTOS.md](flipper_zero_app_example/IDEAS_PROYECTOS.md) - Cuando busques inspiración

### Paso 6: Crea Tu Primer Proyecto Original
¡Elige una idea y hazla realidad!

## 🎯 Características del Material

✅ **100% en Español** - Todo el contenido en español claro  
✅ **Código Comentado** - Cada línea explicada  
✅ **Ejemplos Funcionales** - Código que puedes compilar y usar  
✅ **Progresión Didáctica** - De básico a avanzado  
✅ **Documentación Completa** - READMEs en cada ejemplo  
✅ **Buenas Prácticas** - Código profesional  
✅ **Recursos Adicionales** - Links y referencias útiles  

## 📂 Estructura del Repositorio

```
.
├── README_FLIPPER_ZERO.md              # Este archivo
├── GUIA_FLIPPER_ZERO_APP.md           # Guía principal completa
│
└── flipper_zero_app_example/          # Ejemplos de código
    ├── README.md                       # Índice de ejemplos
    ├── APIS_COMUNES.md                 # Referencia de APIs
    ├── TRUCOS_Y_CONSEJOS.md            # Tips y soluciones
    ├── IDEAS_PROYECTOS.md              # 30+ ideas de proyectos
    ├── compile_app.sh                  # Script de compilación
    │
    ├── hello_flipper/                  # 🟢 Ejemplo básico
    │   ├── application.fam
    │   ├── hello_flipper.c
    │   └── README.md
    │
    ├── contador_storage/               # 🟡 Ejemplo intermedio
    │   ├── application.fam
    │   ├── contador_storage.c
    │   └── README.md
    │
    └── multi_scene_app/                # 🔴 Ejemplo avanzado
        ├── application.fam
        ├── multi_scene_app.h
        ├── multi_scene_app.c
        └── README.md
```

## 🛠️ Requisitos

### Software
- **Git** - Control de versiones
- **Python 3.8+** - Sistema de compilación
- **qFlipper** - Gestión del Flipper Zero
- **Editor de código** - VS Code, CLion, etc.

### Hardware
- **Flipper Zero** - El dispositivo
- **Cable USB-C** - Conexión
- **Tarjeta SD** (opcional) - Almacenamiento

## 💡 ¿Por Qué Este Repositorio?

La mayoría de recursos para Flipper Zero están en inglés. Este repositorio busca:

- 🌍 **Democratizar** el acceso al desarrollo en Flipper Zero
- 📚 **Educar** con contenido de calidad en español
- 🤝 **Apoyar** a la comunidad hispanohablante
- 🚀 **Inspirar** nuevos desarrolladores

## 🤝 Comunidad

### Enlaces Oficiales
- 🌐 [Sitio Oficial](https://flipperzero.one/)
- 💻 [GitHub Firmware](https://github.com/flipperdevices/flipperzero-firmware)
- 📘 [Documentación](https://developer.flipper.net/)
- 💬 [Discord Oficial](https://flipperzero.one/discord)
- 🗨️ [Foro](https://forum.flipperzero.one/)

### Comunidad Hispanohablante
- 📱 Reddit: r/flipperzero (hay usuarios hispanohablantes)
- 💬 Grupos de Telegram en español
- 🐦 Twitter: #FlipperZero

## 📝 Licencia

Este material es educativo y de código abierto. 

- **Ejemplos de código:** Usa, modifica y comparte libremente
- **Documentación:** Comparte con atribución
- **Firmware de Flipper Zero:** Revisa la licencia oficial

## 🌟 Contribuir

¿Quieres mejorar este recurso?

1. 🐛 **Reporta errores** - Crea un issue
2. 💡 **Sugiere mejoras** - Comparte tus ideas
3. 📝 **Mejora documentación** - Pull requests bienvenidos
4. 🎨 **Agrega ejemplos** - Comparte tus proyectos
5. 🌍 **Difunde** - Comparte con otros

## ⚠️ Nota Legal

- Usa Flipper Zero de manera responsable y legal
- No realices acciones sin autorización
- Respeta las leyes de tu país
- La comunidad no se hace responsable del mal uso

## 🎓 Siguientes Pasos

1. ✅ **Lee la guía principal**
2. ✅ **Compila tu primer ejemplo**
3. ✅ **Modifica el código**
4. ✅ **Crea algo nuevo**
5. ✅ **Comparte con la comunidad**

## 💬 Preguntas Frecuentes

### ¿Necesito saber C para programar en Flipper Zero?
Sí, las aplicaciones se escriben en C. Pero estos ejemplos te ayudarán a aprender.

### ¿Puedo dañar mi Flipper Zero?
Es muy difícil dañarlo con software. El firmware tiene protecciones.

### ¿Cuánto tiempo toma aprender?
Con los ejemplos aquí, puedes tener tu primera app funcionando en unas horas.

### ¿Dónde encuentro más apps?
- GitHub: busca "flipper zero app"
- [Awesome Flipper](https://github.com/djsime1/awesome-flipperzero)
- Firmwares alternativos (Momentum, Unleashed)

### ¿Puedo ganar dinero con apps de Flipper?
Sí, pero la mayoría de la comunidad comparte código abierto. Verifica las licencias.

## 🙏 Agradecimientos

- **Flipper Devices** - Por crear Flipper Zero
- **Comunidad Open Source** - Por compartir conocimiento
- **Todos los desarrolladores** - Que hacen posible este ecosistema

---

## 🚀 ¡Empieza Ahora!

No esperes más. El mundo del desarrollo en Flipper Zero te está esperando.

1. 📖 Abre [GUIA_FLIPPER_ZERO_APP.md](GUIA_FLIPPER_ZERO_APP.md)
2. 💻 Clona el firmware oficial
3. 🎯 Compila tu primer ejemplo
4. 🎉 ¡Disfruta creando!

---

<p align="center">
  <strong>🐬 Hecho con ❤️ para la comunidad hispanohablante de Flipper Zero</strong>
</p>

<p align="center">
  <em>¿Te fue útil este recurso? ⭐ Dale una estrella en GitHub</em>
</p>

<p align="center">
  <em>¿Preguntas? ¿Sugerencias? ¡Abre un issue!</em>
</p>
