#include "AnimationManager.h"

AnimationManager::AnimationManager(Adafruit_SSD1306& display) : _display(display) {}

bool AnimationManager::begin() {
    if (!LittleFS.begin()) {
        Serial.println("AnimationManager: LittleFS Mount Failed");
        return false;
    }
    return true;
}

AnimationInfo AnimationManager::getAnimationInfo(String folderPath) {
    AnimationInfo info;
    File f = LittleFS.open(folderPath + "/info.txt", "r");
    if (!f) return info;

    while (f.available()) {
        String line = f.readStringUntil('\n');
        line.trim();
        if (line.startsWith("frame_count=")) {
            info.frameCount = line.substring(12).toInt();
        } else if (line.startsWith("delay_ms=")) {
            info.delayMs = line.substring(9).toInt();
        } else if (line.startsWith("gif_name=")) {
            info.name = line.substring(9);
        }
    }
    f.close();
    return info;
}

void AnimationManager::playOnce(String animName) {
    String folderPath = "/" + animName;
    AnimationInfo info = getAnimationInfo(folderPath);
    
    if (info.frameCount == 0) return;

    for (int i = 0; i < info.frameCount; i++) {
        char fileName[64];
        sprintf(fileName, "%s/frame_%03d.bin", folderPath.c_str(), i);
        
        File f = LittleFS.open(fileName, "r");
        if (f) {
            f.read(_display.getBuffer(), FRAME_BUFFER_SIZE);
            f.close();
            _display.display();
            delay(info.delayMs);
        }
    }
}

void AnimationManager::playInfinite(String animName) {
    // Kita bisa buat loop di sini jika ingin memutar terus menerus
    // Tapi biasanya loop dikontrol di main.cpp agar bisa interupsi (misal ada sensor)
    playOnce(animName);
}
