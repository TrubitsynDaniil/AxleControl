#include <Arduino.h>
#include <EncButton.h>
#include "AxleControl.h"

// Мотор 
#define STEP_PIN 10
#define DIR_PIN 11
#define ENABLE_PIN 12
#define LIMIT_PIN 8
#define LEAD 1
#define MICRO_STEP 1
#define stepsPerRevolution 200
#define accelerationMmS2 10 // 80
#define LEFT 0
#define RIGHT 1
#define maximumDis 100
#define maxReturnHomeTimeSec 15


AxleControl axleX(STEP_PIN, DIR_PIN, ENABLE_PIN,
                  MICRO_STEP, LIMIT_PIN, LEAD, 
                  stepsPerRevolution, accelerationMmS2, maximumDis, 
                  maxReturnHomeTimeSec); 

void setup() {
    Serial.begin(115200);
    Serial.println("OK");
    axleX.hardwareInit(); 
    Serial.println(axleX.move(100, 3600 * 3, 1));
}

void loop() {
    if (axleX.isRunning()) {
        // мотор ещё движется, можно ничего не делать
    } else {
        // движение завершено
        static bool done = false;
        if (!done) {
            Serial.print("Done. Position: ");
            Serial.println(axleX.position);
            done = true;
        }
    }
}
