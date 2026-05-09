# 📂 ESP32-S3 SD Card File Manager (SPI)

Este proyecto convierte un microcontrolador **ESP32-S3** en un completo gestor de archivos e itinerarios a través de una consola serie. Utiliza el protocolo de comunicación **SPI** para interactuar con una tarjeta MicroSD, permitiendo realizar operaciones avanzadas de lectura, escritura y administración de directorios.

## 🚀 Características

- **Gestión CRUD completa:** Crear, leer, renombrar, añadir datos y borrar archivos `.txt`.
- **Administración de Directorios:** Crear y eliminar carpetas.
- **Visualización en Árbol:** Función avanzada para mostrar la jerarquía de archivos y carpetas (`tree view`).
- **Diagnóstico de Hardware:** Información detallada sobre el tipo de tarjeta, capacidad total y espacio disponible.
- **Interfaz Interactiva:** Menú de 11 opciones controlado totalmente por el Monitor Serial.
- **Normalización Automática:** El sistema corrige rutas y añade extensiones `.txt` automáticamente.

## 🛠️ Conexión de Hardware

El proyecto utiliza el bus SPI personalizado en los GPIOs nativos del ESP32-S3:

| Pin MicroSD | Pin ESP32-S3 | Función |
| :--- | :--- | :--- |
| **CS** | GPIO 10 | Chip Select |
| **SCK** | GPIO 12 | Clock |
| **MOSI** | GPIO 11 | Data Input |
| **MISO** | GPIO 13 | Data Output |
| **VCC** | 3.3V / 5V* | Alimentación |
| **GND** | GND | Tierra |

*\*Nota: Verifica si tu módulo SD tiene regulador de voltaje antes de conectarlo a 5V.*

## 📋 Funciones del Menú

1.  **Crear archivo:** Crea un archivo nuevo y permite entrada multilínea.
2.  **Añadir texto:** Agrega información al final de un archivo existente (modo Append).
3.  **Leer archivo:** Vuelca el contenido del archivo en la consola.
4.  **Listar raíz:** Muestra los archivos en el directorio principal.
5.  **Borrar archivo:** Elimina archivos de forma permanente.
6.  **Sobrescribir:** Borra el contenido previo y escribe datos nuevos.
7.  **Información SD:** Muestra el tamaño físico y espacio libre en MB.
8.  **Árbol de directorios:** Visualización jerárquica de todas las carpetas.
9.  **Crear directorio:** Crea carpetas nuevas.
10. **Borrar directorio:** Elimina carpetas (deben estar vacías).
11. **Mostrar menú:** Refresca la lista de comandos.

## 💻 Configuración de Software

### Requisitos
- **Librerías:** `SD.h` y `SPI.h` (incluidas en el core de ESP32).
- **Velocidad de Serial:** 115200 baudios.

### Instalación (PlatformIO)
Si utilizas **PlatformIO**, asegúrate de que tu `platformio.ini` incluya lo siguiente:

```ini
[env:esp32-s3-devkitc-1]
platform = espressif32
board = esp32-s3-devkitc-1
framework = arduino
monitor_speed = 115200
