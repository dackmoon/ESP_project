#include <Arduino.h>
#include <math.h>

#define LED_D4      12
#define BUTTON      9
#define DEBOUNCE_MS 20
#define PERIOD_MS   2000
#define MAX_PWM     200

int  lastStableState = HIGH;
int  lastRawState    = HIGH;
unsigned long changeTime = 0;
bool breathing = false;  // 当前是否处于呼吸灯模式

void setup() {
    pinMode(LED_D4, OUTPUT);
    pinMode(BUTTON, INPUT_PULLUP);
}

void loop() {
    // 防抖检测
    int raw = digitalRead(BUTTON);
    if (raw != lastRawState) {
        changeTime = millis();
        lastRawState = raw;
    }
    if (millis() - changeTime >= DEBOUNCE_MS && raw != lastStableState) {
        lastStableState = raw;
        // 只在按下瞬间（HIGH→LOW）切换状态，松开不处理
        if (lastStableState == LOW) {
            breathing = !breathing;
        }
    }

    // 根据状态控制 LED
    if (breathing) {
        float t = (millis() % PERIOD_MS) / (float)PERIOD_MS * 2.0f * M_PI;
        int brightness = (int)((sinf(t) + 1.0f) / 2.0f * MAX_PWM);
        analogWrite(LED_D4, brightness);
    } else {
        analogWrite(LED_D4, 0);
    }

    delay(10);
}
