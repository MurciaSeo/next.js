# Instrucciones para Crear el Icono de la Aplicación

## Especificaciones del Icono

El icono de la aplicación debe cumplir con las siguientes especificaciones:

- **Nombre del archivo**: `app_icon_10x10.png`
- **Dimensiones**: 10x10 píxeles
- **Formato**: PNG
- **Colores**: Blanco y negro (1-bit)
- **Fondo**: Transparente o negro

## Herramientas Recomendadas

1. **GIMP** (gratuito)
   - Crear nueva imagen de 10x10 píxeles
   - Modo: Escala de grises o indexado (2 colores)
   - Exportar como PNG

2. **Piskel** (gratuito, online)
   - https://www.piskelapp.com/
   - Perfecto para pixel art pequeño

3. **Aseprite** (de pago, pero excelente)
   - Ideal para pixel art

4. **Paint.NET** (gratuito, Windows)
   - Crear canvas de 10x10
   - Dibujar en blanco y negro

## Ejemplo de Diseño Simple

```
. . . . . . . . . .
. . # # # # # # . .
. # . . . . . . # .
. # . # . . # . # .
. # . . . . . . # .
. # . # # # # . # .
. # . . . . . . # .
. # . . . . . . # .
. . # # # # # # . .
. . . . . . . . . .
```

Donde:
- `.` = Negro/Transparente
- `#` = Blanco

## Conversión con Python (opcional)

Si tienes Python instalado, puedes usar Pillow para crear un icono simple:

```python
from PIL import Image

# Crear imagen 10x10 en modo 1-bit
img = Image.new('1', (10, 10), 0)

# Definir píxeles blancos (ejemplo: cara sonriente)
pixels = [
    (2, 2), (3, 2), (6, 2), (7, 2),  # Ojos
    (4, 3), (5, 3),                   # Nariz
    (2, 6), (7, 6),                   # Boca esquinas
    (3, 7), (4, 7), (5, 7), (6, 7),   # Boca centro
]

for x, y in pixels:
    img.putpixel((x, y), 1)

img.save('app_icon_10x10.png')
```

## Notas Importantes

1. El icono debe ser **visualmente reconocible** incluso en tamaño pequeño
2. Usa **formas simples** y **contrastes fuertes**
3. Evita detalles muy finos que no se verán bien
4. Prueba cómo se ve en el Flipper antes de finalizarlo

## Iconos de Ejemplo en el Firmware

Puedes ver ejemplos de iconos en:
- `flipperzero-firmware/applications/main/*/icons/`
- `flipperzero-firmware/assets/icons/`
