#ifndef ANIMATION_MANAGER_H
#define ANIMATION_MANAGER_H

#include <Arduino.h>
#include <Adafruit_SSD1306.h>
#include <LittleFS.h>
#include "Config.h"

struct AnimationInfo {
    int frameCount = 0;
    int delayMs = 100;
    String name = "";
};

class AnimationManager {
public:
    AnimationManager(Adafruit_SSD1306& display);
    bool begin();
    void playOnce(String animName);
    void playInfinite(String animName);

private:
    Adafruit_SSD1306& _display;
    AnimationInfo getAnimationInfo(String folderPath);
};

#endif
