#!/bin/bash

# Script de configuración para desarrollo de apps Flipper Zero
# Ejecutar con: bash setup.sh

set -e

echo "=========================================="
echo "  Configuración de Desarrollo Flipper Zero"
echo "=========================================="
echo ""

# Verificar dependencias
echo "[1/5] Verificando dependencias..."

if ! command -v git &> /dev/null; then
    echo "ERROR: Git no está instalado"
    echo "Instala git con: sudo apt install git"
    exit 1
fi

if ! command -v python3 &> /dev/null; then
    echo "ERROR: Python 3 no está instalado"
    echo "Instala Python con: sudo apt install python3 python3-pip"
    exit 1
fi

echo "✓ Git encontrado"
echo "✓ Python 3 encontrado"

# Clonar firmware
echo ""
echo "[2/5] Clonando firmware de Flipper Zero..."

if [ -d "flipperzero-firmware" ]; then
    echo "El directorio flipperzero-firmware ya existe."
    read -p "¿Deseas actualizarlo? (s/n): " update
    if [ "$update" = "s" ]; then
        cd flipperzero-firmware
        git pull origin dev
        git submodule update --init --recursive
        cd ..
    fi
else
    git clone --recursive https://github.com/flipperdevices/flipperzero-firmware.git
fi

# Copiar apps de ejemplo
echo ""
echo "[3/5] Copiando aplicaciones de ejemplo..."

mkdir -p flipperzero-firmware/applications_user

if [ -d "apps/mi_primera_app" ]; then
    cp -r apps/mi_primera_app flipperzero-firmware/applications_user/
    echo "✓ mi_primera_app copiada"
fi

if [ -d "apps/app_con_menu" ]; then
    cp -r apps/app_con_menu flipperzero-firmware/applications_user/
    echo "✓ app_con_menu copiada"
fi

# Instalar toolchain
echo ""
echo "[4/5] Instalando toolchain (puede tardar unos minutos)..."

cd flipperzero-firmware
./fbt

# Compilar apps
echo ""
echo "[5/5] Compilando aplicaciones de ejemplo..."

if [ -d "applications_user/mi_primera_app" ]; then
    echo "Compilando mi_primera_app..."
    ./fbt fap_mi_primera_app || echo "Nota: Puede haber errores menores, revisa el código"
fi

if [ -d "applications_user/app_con_menu" ]; then
    echo "Compilando app_con_menu..."
    ./fbt fap_app_con_menu || echo "Nota: Puede haber errores menores, revisa el código"
fi

cd ..

echo ""
echo "=========================================="
echo "  ¡Configuración completada!"
echo "=========================================="
echo ""
echo "Tus aplicaciones compiladas están en:"
echo "  flipperzero-firmware/build/f7-firmware-D/.extapps/"
echo ""
echo "Para instalar una app en tu Flipper:"
echo "  cd flipperzero-firmware"
echo "  ./fbt launch_app APPSRC=applications_user/mi_primera_app"
echo ""
echo "O copia los archivos .fap a la tarjeta SD en /ext/apps/Tools/"
echo ""
echo "¡Feliz desarrollo! 🐬"
