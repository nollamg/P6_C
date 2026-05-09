#include <Arduino.h>
#include <SPI.h>
#include <SD.h>

constexpr uint32_t SERIAL_BAUD = 115200;

constexpr uint8_t CS_PIN   = 10;
constexpr uint8_t SCK_PIN  = 12;
constexpr uint8_t MOSI_PIN = 11;
constexpr uint8_t MISO_PIN = 13;

bool sdReady = false;

void initSerial() {
    Serial.begin(SERIAL_BAUD);
    delay(1500);

    Serial.println();
    Serial.println("======================================");
    Serial.println(" GESTOR SD - PRACTICA 6 SPI");
    Serial.println(" ESP32-S3 + TARJETA SD");
    Serial.println("======================================");
}

void initSPI() {
    SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, CS_PIN);

    Serial.println("[OK] Bus SPI inicializado");
}

void initSD() {
    Serial.println();
    Serial.println("Inicializando tarjeta SD...");

    if (!SD.begin(CS_PIN, SPI)) {
        Serial.println("[ERROR] No se pudo inicializar la SD.");
        sdReady = false;
        return;
    }

    sdReady = true;
    Serial.println("[OK] Tarjeta SD inicializada correctamente.");
}

String readSerialLine() {
    while (!Serial.available()) {
        delay(10);
    }

    String input = Serial.readStringUntil('\n');
    input.trim();
    return input;
}

String normalizePath(String path) {
    path.trim();

    if (path.length() == 0) {
        return "";
    }

    if (!path.startsWith("/")) {
        path = "/" + path;
    }

    return path;
}

String normalizeFileName(String name) {
    name = normalizePath(name);

    if (name.length() == 0) {
        return "";
    }

    if (!name.endsWith(".txt")) {
        name += ".txt";
    }

    return name;
}

void showMenu() {
    Serial.println();
    Serial.println("===== GESTOR SD - PRACTICA 6 SPI =====");
    Serial.println("1. Crear archivo TXT nuevo");
    Serial.println("2. Anadir texto a archivo existente");
    Serial.println("3. Leer archivo TXT");
    Serial.println("4. Listar archivos de la SD");
    Serial.println("5. Borrar archivo");
    Serial.println("6. Sobrescribir archivo existente");
    Serial.println("7. Mostrar informacion de la SD");
    Serial.println("8. Ver arbol de directorios");
    Serial.println("9. Crear directorio");
    Serial.println("10. Borrar directorio");
    Serial.println("11. Volver a mostrar menu");
    Serial.println("======================================");
    Serial.print("Selecciona una opcion: ");
}

void writeMultilineText(File &file) {
    Serial.println("Escribe el contenido. Escribe FIN para terminar:");

    while (true) {
        Serial.print("> ");
        String line = readSerialLine();

        if (line == "FIN") {
            break;
        }

        file.println(line);
    }
}

void createFile() {
    Serial.println();
    Serial.println("----- CREAR ARCHIVO TXT -----");
    Serial.print("Nombre/ruta del archivo: ");

    String fileName = normalizeFileName(readSerialLine());

    if (fileName.length() == 0) {
        Serial.println("[ERROR] Nombre vacio.");
        return;
    }

    if (SD.exists(fileName)) {
        Serial.println("[ERROR] El archivo ya existe.");
        return;
    }

    File file = SD.open(fileName, FILE_WRITE);

    if (!file) {
        Serial.println("[ERROR] No se pudo crear el archivo.");
        Serial.println("Comprueba que el directorio exista.");
        return;
    }

    writeMultilineText(file);
    file.close();

    Serial.print("[OK] Archivo creado: ");
    Serial.println(fileName);
}

void appendToFile() {
    Serial.println();
    Serial.println("----- ANADIR TEXTO -----");
    Serial.print("Nombre/ruta del archivo: ");

    String fileName = normalizeFileName(readSerialLine());

    if (fileName.length() == 0) {
        Serial.println("[ERROR] Nombre vacio.");
        return;
    }

    if (!SD.exists(fileName)) {
        Serial.println("[ERROR] El archivo no existe.");
        return;
    }

    File file = SD.open(fileName, FILE_APPEND);

    if (!file) {
        Serial.println("[ERROR] No se pudo abrir el archivo.");
        return;
    }

    writeMultilineText(file);
    file.close();

    Serial.print("[OK] Texto anadido en: ");
    Serial.println(fileName);
}

void readFile() {
    Serial.println();
    Serial.println("----- LEER ARCHIVO TXT -----");
    Serial.print("Nombre/ruta del archivo: ");

    String fileName = normalizeFileName(readSerialLine());

    if (fileName.length() == 0) {
        Serial.println("[ERROR] Nombre vacio.");
        return;
    }

    if (!SD.exists(fileName)) {
        Serial.println("[ERROR] El archivo no existe.");
        return;
    }

    File file = SD.open(fileName, FILE_READ);

    if (!file) {
        Serial.println("[ERROR] No se pudo abrir.");
        return;
    }

    Serial.print("Contenido de ");
    Serial.println(fileName);
    Serial.println("--------------------------------");

    while (file.available()) {
        Serial.write(file.read());
    }

    file.close();

    Serial.println();
    Serial.println("--------------------------------");
}

void listFiles() {
    Serial.println();
    Serial.println("----- LISTADO RAIZ -----");

    File root = SD.open("/");

    if (!root) {
        Serial.println("[ERROR] No se pudo abrir raiz.");
        return;
    }

    File file = root.openNextFile();

    if (!file) {
        Serial.println("[INFO] SD vacia.");
        root.close();
        return;
    }

    while (file) {
        Serial.print(file.name());

        if (file.isDirectory()) {
            Serial.println("  <DIR>");
        } else {
            Serial.print("  ");
            Serial.print(file.size());
            Serial.println(" bytes");
        }

        file.close();
        file = root.openNextFile();
    }

    root.close();
}

void deleteFile() {
    Serial.println();
    Serial.println("----- BORRAR ARCHIVO -----");
    Serial.print("Nombre/ruta del archivo: ");

    String fileName = normalizeFileName(readSerialLine());

    if (fileName.length() == 0) {
        Serial.println("[ERROR] Nombre vacio.");
        return;
    }

    if (!SD.exists(fileName)) {
        Serial.println("[ERROR] El archivo no existe.");
        return;
    }

    if (SD.remove(fileName)) {
        Serial.print("[OK] Archivo borrado: ");
        Serial.println(fileName);
    } else {
        Serial.println("[ERROR] No se pudo borrar.");
    }
}

void overwriteFile() {
    Serial.println();
    Serial.println("----- SOBRESCRIBIR ARCHIVO -----");
    Serial.print("Nombre/ruta del archivo: ");

    String fileName = normalizeFileName(readSerialLine());

    if (fileName.length() == 0) {
        Serial.println("[ERROR] Nombre vacio.");
        return;
    }

    if (SD.exists(fileName)) {
        SD.remove(fileName);
    }

    File file = SD.open(fileName, FILE_WRITE);

    if (!file) {
        Serial.println("[ERROR] No se pudo crear/sobrescribir.");
        return;
    }

    writeMultilineText(file);
    file.close();

    Serial.print("[OK] Archivo sobrescrito: ");
    Serial.println(fileName);
}

void showSDInfo() {
    Serial.println();
    Serial.println("----- INFORMACION SD -----");

    uint8_t cardType = SD.cardType();

    Serial.print("Tipo de tarjeta: ");

    if (cardType == CARD_NONE) {
        Serial.println("No detectada");
        return;
    } else if (cardType == CARD_MMC) {
        Serial.println("MMC");
    } else if (cardType == CARD_SD) {
        Serial.println("SDSC");
    } else if (cardType == CARD_SDHC) {
        Serial.println("SDHC/SDXC");
    } else {
        Serial.println("Desconocida");
    }

    Serial.print("Tamano fisico: ");
    Serial.print(SD.cardSize() / (1024 * 1024));
    Serial.println(" MB");

    Serial.print("Espacio total FAT: ");
    Serial.print(SD.totalBytes() / (1024 * 1024));
    Serial.println(" MB");

    Serial.print("Espacio usado: ");
    Serial.print(SD.usedBytes() / (1024 * 1024));
    Serial.println(" MB");
}

// =====================================================
// NUEVO: ÁRBOL DE DIRECTORIOS
// =====================================================

void printDirectoryTree(File dir, int level) {
    while (true) {
        File entry = dir.openNextFile();

        if (!entry) {
            break;
        }

        for (int i = 0; i < level; i++) {
            Serial.print("  ");
        }

        if (entry.isDirectory()) {
            Serial.print("|-- ");
            Serial.print(entry.name());
            Serial.println("/");

            printDirectoryTree(entry, level + 1);
        } else {
            Serial.print("|-- ");
            Serial.print(entry.name());
            Serial.print(" (");
            Serial.print(entry.size());
            Serial.println(" bytes)");
        }

        entry.close();
    }
}

void showDirectoryTree() {
    Serial.println();
    Serial.println("----- ARBOL DE DIRECTORIOS -----");

    File root = SD.open("/");

    if (!root) {
        Serial.println("[ERROR] No se pudo abrir la raiz.");
        return;
    }

    Serial.println("/");

    printDirectoryTree(root, 1);

    root.close();

    Serial.println("[OK] Arbol mostrado.");
}

// =====================================================
// NUEVO: CREAR DIRECTORIO
// =====================================================

void createDirectory() {
    Serial.println();
    Serial.println("----- CREAR DIRECTORIO -----");
    Serial.print("Nombre/ruta del directorio: ");

    String dirName = normalizePath(readSerialLine());

    if (dirName.length() == 0) {
        Serial.println("[ERROR] Nombre vacio.");
        return;
    }

    if (SD.exists(dirName)) {
        Serial.println("[ERROR] Ya existe un archivo o directorio con ese nombre.");
        return;
    }

    if (SD.mkdir(dirName)) {
        Serial.print("[OK] Directorio creado: ");
        Serial.println(dirName);
    } else {
        Serial.println("[ERROR] No se pudo crear el directorio.");
    }
}

// =====================================================
// NUEVO: BORRAR DIRECTORIO
// =====================================================

void deleteDirectory() {
    Serial.println();
    Serial.println("----- BORRAR DIRECTORIO -----");
    Serial.print("Nombre/ruta del directorio: ");

    String dirName = normalizePath(readSerialLine());

    if (dirName.length() == 0) {
        Serial.println("[ERROR] Nombre vacio.");
        return;
    }

    if (!SD.exists(dirName)) {
        Serial.println("[ERROR] El directorio no existe.");
        return;
    }

    if (SD.rmdir(dirName)) {
        Serial.print("[OK] Directorio borrado: ");
        Serial.println(dirName);
    } else {
        Serial.println("[ERROR] No se pudo borrar.");
        Serial.println("Nota: normalmente el directorio debe estar vacio.");
    }
}

void setup() {
    initSerial();
    initSPI();
    initSD();
    showMenu();
}

void loop() {
    if (!sdReady) {
        Serial.println("[ERROR] SD no disponible.");
        delay(3000);
        return;
    }

    if (!Serial.available()) {
        return;
    }

    String option = readSerialLine();
    Serial.println(option);

    if (option == "1") {
        createFile();
    } else if (option == "2") {
        appendToFile();
    } else if (option == "3") {
        readFile();
    } else if (option == "4") {
        listFiles();
    } else if (option == "5") {
        deleteFile();
    } else if (option == "6") {
        overwriteFile();
    } else if (option == "7") {
        showSDInfo();
    } else if (option == "8") {
        showDirectoryTree();
    } else if (option == "9") {
        createDirectory();
    } else if (option == "10") {
        deleteDirectory();
    } else if (option == "11") {
        Serial.println("[INFO] Mostrando menu.");
    } else {
        Serial.println("[ERROR] Opcion no valida.");
    }

    showMenu();
}