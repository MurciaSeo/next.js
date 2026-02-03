#!/bin/bash

# Script para compilar aplicaciones de Flipper Zero
# Uso: ./compile_app.sh nombre_app [ruta_firmware]

set -e

# Colores para output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Función para imprimir con color
print_color() {
    color=$1
    shift
    echo -e "${color}$@${NC}"
}

# Verificar argumentos
if [ $# -lt 1 ]; then
    print_color $RED "Error: Debes especificar el nombre de la aplicación"
    echo ""
    echo "Uso: $0 nombre_app [ruta_firmware]"
    echo ""
    echo "Ejemplos:"
    echo "  $0 hello_flipper"
    echo "  $0 contador_storage ~/flipperzero-firmware"
    echo ""
    exit 1
fi

APP_NAME=$1
FIRMWARE_PATH=${2:-"../flipperzero-firmware"}

# Verificar que existe el directorio de la app
if [ ! -d "$APP_NAME" ]; then
    print_color $RED "Error: No existe el directorio '$APP_NAME'"
    exit 1
fi

# Verificar que existe el firmware
if [ ! -d "$FIRMWARE_PATH" ]; then
    print_color $RED "Error: No se encuentra el firmware en '$FIRMWARE_PATH'"
    echo ""
    print_color $YELLOW "Por favor:"
    echo "1. Clona el firmware: git clone --recursive https://github.com/flipperdevices/flipperzero-firmware.git"
    echo "2. O especifica la ruta: $0 $APP_NAME /ruta/a/firmware"
    exit 1
fi

print_color $BLUE "==================================="
print_color $BLUE "Compilador de Apps Flipper Zero"
print_color $BLUE "==================================="
echo ""

# Copiar aplicación al firmware
APP_DEST="$FIRMWARE_PATH/applications_user/$APP_NAME"

print_color $YELLOW "📦 Copiando aplicación..."
echo "   Origen: $APP_NAME"
echo "   Destino: $APP_DEST"

rm -rf "$APP_DEST"
cp -r "$APP_NAME" "$APP_DEST"

print_color $GREEN "✓ Aplicación copiada"
echo ""

# Compilar
print_color $YELLOW "🔨 Compilando..."
cd "$FIRMWARE_PATH"

if ./fbt fap_$APP_NAME; then
    print_color $GREEN "✓ Compilación exitosa!"
    echo ""
    
    # Buscar el archivo .fap generado
    FAP_FILE=$(find build -name "${APP_NAME}.fap" 2>/dev/null | head -n1)
    
    if [ -n "$FAP_FILE" ]; then
        print_color $BLUE "📱 Archivo generado:"
        print_color $GREEN "   $FAP_FILE"
        echo ""
        
        # Mostrar tamaño
        SIZE=$(ls -lh "$FAP_FILE" | awk '{print $5}')
        print_color $BLUE "📊 Tamaño: $SIZE"
        echo ""
        
        # Instrucciones
        print_color $BLUE "📝 Para instalar en Flipper Zero:"
        echo ""
        echo "   Opción 1: qFlipper"
        echo "   - Abre qFlipper"
        echo "   - Conecta tu Flipper Zero"
        echo "   - Ve a File Manager"
        echo "   - Navega a /ext/apps/Misc/"
        echo "   - Copia: $FAP_FILE"
        echo ""
        echo "   Opción 2: Comando"
        echo "   - Conecta Flipper Zero por USB"
        echo "   - Ejecuta: ./fbt launch_app APPSRC=applications_user/$APP_NAME"
        echo ""
        echo "   Opción 3: Tarjeta SD"
        echo "   - Extrae la SD del Flipper"
        echo "   - Copia $FAP_FILE a SD:/apps/Misc/"
        echo "   - Reinserta la SD"
        echo ""
    else
        print_color $YELLOW "⚠ No se encontró el archivo .fap"
    fi
    
else
    print_color $RED "✗ Error en la compilación"
    exit 1
fi

print_color $GREEN "==================================="
print_color $GREEN "¡Proceso completado!"
print_color $GREEN "==================================="
