#include <Arduino.h>
#include <WiFi.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include "Config.h"
#include "AnimationManager.h"

// Inisialisasi Objek Layar
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Inisialisasi Manager Animasi
AnimationManager mochi(display);

void setup() {
    Serial.begin(115200);
    
    // 1. Inisialisasi I2C dengan pin dari Config.h
    Wire.begin(SDA_PIN, SCL_PIN);

    // 2. Inisialisasi Layar
    if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
        Serial.println(F("SSD1306 allocation failed"));
        for(;;);
    }
    display.clearDisplay();
    display.display();

    // 3. Inisialisasi Animation Manager (LittleFS)
    if(!mochi.begin()) {
        Serial.println("Gagal memuat Animation Manager");
    }

    Serial.println("MochiBot Modular Ready!");
}

void loop() {
    // Sekarang memutar animasi cukup satu baris!
    mochi.playOnce("UwU");
    
    // Beri jeda antar putaran
    delay(2000);
}