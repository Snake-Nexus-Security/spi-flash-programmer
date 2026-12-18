#include <Arduino.h>
#include <SPI.h>

#define GREEN   "\033[1;32m"
#define CYAN    "\033[1;36m"
#define RED     "\033[1;31m"
#define YELLOW  "\033[1;33m"
#define WHITE   "\033[1;37m"
#define RESET   "\033[0m"

constexpr int PIN_CS   = 5;
constexpr int PIN_CLK  = 18;
constexpr int PIN_MISO = 19;
constexpr int PIN_MOSI = 23;

void banner() {
    Serial.print("\033[2J\033[H");
    Serial.print(GREEN);

    Serial.println(R"ART(

   ____  _   _    _    _  _______
  / ___|| \ | |  / \  | |/ / ____|
  \___ \|  \| | / _ \ | ' /|  _|
   ___) | |\  |/ ___ \| . \| |___
  |____/|_| \_/_/   \_\_|\_\_____|

   _   _ _______  ___   _ ____
  | \ | | ____\ \/ / | | / ___|
  |  \| |  _|  \  /| | | \___ \
  | |\  | |___ /  \| |_| |___) |
  |_| \_|_____/_/\_\\___/|____/

)ART");

    Serial.print(CYAN);
    Serial.println("======================================");
    Serial.println("     SNAKE NEXUS SECURITY (PTY) LTD");
    Serial.println("        SPI FLASH PROGRAMMER");
    Serial.println("======================================");

    Serial.print(WHITE);
    Serial.println(" Version  : 0.3.0-dev");
    Serial.println(" Platform : ESP32");
    Serial.println(" Target   : External SPI Flash");

    Serial.print(GREEN);
    Serial.println(" Mode     : READ ONLY");
    Serial.println(" Status   : ONLINE");

    Serial.print(CYAN);
    Serial.println("======================================");
    Serial.print(RESET);
}

void hardwareInfo() {
    Serial.print(CYAN);
    Serial.println("\n[ HARDWARE INFORMATION ]");
    Serial.print(WHITE);

    Serial.printf(" Chip       : %s\n", ESP.getChipModel());
    Serial.printf(" CPU        : %u MHz\n", ESP.getCpuFreqMHz());
    Serial.printf(" Flash      : %u MB\n",
                  ESP.getFlashChipSize() / 1048576);
    Serial.printf(" Free RAM   : %u bytes\n", ESP.getFreeHeap());
    Serial.printf(" Uptime     : %lu seconds\n", millis() / 1000);

    Serial.println("\n[ SPI PIN CONFIGURATION ]");
    Serial.printf(" CS         : GPIO%d\n", PIN_CS);
    Serial.printf(" CLK        : GPIO%d\n", PIN_CLK);
    Serial.printf(" MISO       : GPIO%d\n", PIN_MISO);
    Serial.printf(" MOSI       : GPIO%d\n", PIN_MOSI);

    Serial.print(RESET);
}

void helpMenu() {
    Serial.print(CYAN);
    Serial.println("\n[ AVAILABLE COMMANDS ]");

    Serial.print(GREEN);
    Serial.println(" HELP     - Show command menu");
    Serial.println(" IDENTIFY - Read JEDEC ID");
    Serial.println(" SCAN     - Detect SPI flash");
    Serial.println(" PING     - Test communication");
    Serial.println(" INFO     - Hardware information");
    Serial.println(" STATUS   - Programmer status");
    Serial.println(" CLEAR    - Clear terminal");
    Serial.println(" REBOOT   - Restart programmer");

    Serial.print(YELLOW);
    Serial.println("\n[ PLANNED FEATURES ]");
    Serial.println(" READ     - Read first 256 bytes");
    Serial.println(" DUMP     - Firmware backup");
    Serial.println(" VERIFY   - Integrity verification");

    Serial.print(RED);
    Serial.println("\n[ LOCKED OPERATIONS ]");
    Serial.println(" WRITE    - Disabled");
    Serial.println(" ERASE    - Disabled");

    Serial.print(RESET);
}

void prompt() {
    Serial.print(GREEN);
    Serial.print("\nsnakenexus@programmer");
    Serial.print(WHITE);
    Serial.print(":~# ");
    Serial.print(RESET);
}


void identifyFlash() {
    Serial.println(CYAN "\n[ SPI FLASH IDENTIFICATION ]" RESET);

    pinMode(PIN_CS, OUTPUT);
    digitalWrite(PIN_CS, HIGH);

    SPI.begin(PIN_CLK, PIN_MISO, PIN_MOSI, PIN_CS);
    SPI.beginTransaction(SPISettings(100000, MSBFIRST, SPI_MODE0));

    digitalWrite(PIN_CS, LOW);
    SPI.transfer(0x9F);

    uint8_t manufacturer = SPI.transfer(0x00);
    uint8_t type = SPI.transfer(0x00);
    uint8_t capacity = SPI.transfer(0x00);

    digitalWrite(PIN_CS, HIGH);

    SPI.endTransaction();
    SPI.end();

    pinMode(PIN_CS, INPUT);
    pinMode(PIN_CLK, INPUT);
    pinMode(PIN_MOSI, INPUT);
    pinMode(PIN_MISO, INPUT);

    Serial.printf(" JEDEC ID : %02X %02X %02X\n",
                  manufacturer, type, capacity);

    if (manufacturer == 0xFF || manufacturer == 0x00) {
        Serial.println(RED "[ FAIL ] No valid flash response" RESET);
        return;
    }

    Serial.println(GREEN "[ OK ] Possible SPI flash detected" RESET);
}


void readFlashTest() {
    uint8_t data[256];

    pinMode(PIN_CS, OUTPUT);
    digitalWrite(PIN_CS, HIGH);

    SPI.begin(PIN_CLK, PIN_MISO, PIN_MOSI, PIN_CS);
    SPI.beginTransaction(SPISettings(100000, MSBFIRST, SPI_MODE0));

    digitalWrite(PIN_CS, LOW);
    SPI.transfer(0x03);
    SPI.transfer(0x00);
    SPI.transfer(0x00);
    SPI.transfer(0x00);

    for (int i = 0; i < 256; i++) {
        data[i] = SPI.transfer(0x00);
    }

    digitalWrite(PIN_CS, HIGH);
    SPI.endTransaction();
    SPI.end();

    pinMode(PIN_CS, INPUT);
    pinMode(PIN_CLK, INPUT);
    pinMode(PIN_MOSI, INPUT);
    pinMode(PIN_MISO, INPUT);

    Serial.println("\n[ FLASH READ TEST ]");

    for (int i = 0; i < 256; i++) {
        if (i % 16 == 0)
            Serial.printf("\n%06X: ", i);

        Serial.printf("%02X ", data[i]);
    }

    Serial.println();
    Serial.println("[ DONE ] Read 256 bytes");
}

void setup() {
    Serial.begin(115200);
    Serial.setTimeout(500);
    delay(1000);

    banner();
    hardwareInfo();
    helpMenu();
    prompt();
}

void loop() {
    if (!Serial.available()) {
        delay(10);
        return;
    }

    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    cmd.toUpperCase();

    if (cmd == "PING") {
        Serial.println(GREEN "[ OK ] PONG" RESET);

    } else if (cmd == "IDENTIFY" || cmd == "SCAN") {
        identifyFlash();

    } else if (cmd == "READ") {
        readFlashTest();

    } else if (cmd == "INFO") {
        hardwareInfo();

    } else if (cmd == "HELP") {
        helpMenu();

    } else if (cmd == "STATUS") {
        Serial.println(GREEN "[ OK ] Programmer online" RESET);
        Serial.println(YELLOW "[ -- ] Target not connected" RESET);
        Serial.println(GREEN "[ OK ] Read-only mode" RESET);

    } else if (cmd == "CLEAR") {
        banner();

    } else if (cmd == "REBOOT") {
        Serial.println(YELLOW "[ .. ] Restarting..." RESET);
        delay(500);
        ESP.restart();

    } else if (cmd == "WRITE" || cmd == "ERASE") {
        Serial.println(RED "[ DENIED ] Operation locked" RESET);

    } else if (cmd.length() > 0) {
        Serial.println(RED "[ ERROR ] Unknown command" RESET);
        Serial.println("Type HELP for available commands.");
    }

    prompt();
}
