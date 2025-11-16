#include <Arduino.h>
#include <EncButton.h>
#include "AxleControl.h"

// SD карта
// #define SD_MOSI 
// #define SD_MISO 
// #define SD_SCK 
// #define SD_CS 

#define RST_SLP 5 // Общий

// Мотор оси X
#define STEP_PIN_X 4
#define DIR_PIN_X 16
#define ENABLE_PIN_X 17
#define M0_X 18
#define M1_X 19
#define M2_X 21
#define LIMIT_X_PIN 39
#define LEAD_X 8
#define stepsPerRevolution_x 200
#define accelerationMmS2_x 150 // 80
#define LEFT 0
#define RIGHT 1
#define maximumDisX 255
#define xWorkStart 0

// Мотор оси Y 
#define STEP_PIN_Y 22
#define DIR_PIN_Y 23
#define ENABLE_PIN_Y 2
#define M0_Y 13
#define M1_Y 15
#define M2_Y 0
#define LIMIT_Y_PIN 34  // вход, только INPUT

#define LEAD_Y 8
#define stepsPerRevolution_y 200
#define accelerationMmS2_y  150 // 80
#define BACK 0
#define FORWARD 1
#define maximumDisY 265
#define yWorkStart 0

// Мотор оси Z  
#define STEP_PIN_Z 12
#define DIR_PIN_Z 14
#define ENABLE_PIN_Z 27 
#define M0_Z 25
#define M1_Z 33
#define M2_Z 32
#define LIMIT_Z_PIN 35
#define LEAD_Z 2
#define stepsPerRevolution_z 200  
#define accelerationMmS2_z  80
#define UP 0
#define DOWN 1
#define maximumDownZ 92
#define zWorkStart 14

AxleControl axleX(STEP_PIN_X, DIR_PIN_X, ENABLE_PIN_X, M0_X, M1_X,
    M2_X, LIMIT_X_PIN, LEAD_X, 
    stepsPerRevolution_x, accelerationMmS2_x, maximumDisX); // 1 - Вправо. 0 - Влево

AxleControl axleY(STEP_PIN_Y, DIR_PIN_Y, ENABLE_PIN_Y, M0_Y, M1_Y,
    M2_Y, LIMIT_Y_PIN, LEAD_Y, 
    stepsPerRevolution_y, accelerationMmS2_y, maximumDisY); // 1 - Вперед . 0 - Назад

AxleControl axleZ(STEP_PIN_Z, DIR_PIN_Z, ENABLE_PIN_Z, M0_Z, M1_Z,
   M2_Z, LIMIT_Z_PIN, LEAD_Z, 
   stepsPerRevolution_z, accelerationMmS2_z, maximumDownZ); // 1 - Вниз. 0 - Вверх

void boardReset(){
    pinMode(RST_SLP, OUTPUT);
    digitalWrite(RST_SLP, 0);
    delayMicroseconds(300);
    digitalWrite(RST_SLP, 1);
    delayMicroseconds(300);
}

void setup() {
    Serial.begin(115200);
    boardReset();
    axleX.hardwareInit();
    axleY.hardwareInit();
    axleZ.hardwareInit();

}

void loop() {
    if(Serial.available()){
        String cmd = Serial.readString();
        
    }
    // if(Serial.available()){
    //     int o = Serial.parseInt(); // 1 x; 2 y; 3 z
    //     int mm = Serial.parseInt();
    //     int diri = Serial.parseInt();

    //     if(o == 1){
    //         axleX.moveCarriage(mm, 1800, diri, 5);
    //     }
    //     else if(o == 2){
    //         axleY.moveCarriage(mm, 1800, diri, 5);
    //         // M28
    //     }
    //     else if(o == 100){ 
    //         axleX.avtoHome(false);
    //     }
    //     else if(o == 200){ 
    //         axleY.avtoHome(true);
    //     }
    //     else{
    //         axleZ.moveCarriage(mm, 1800, diri, 5);
    //     }
        
    // }

    // axleZ.move(92, 1800, 1, 5);
    // axleX.move(255, 1800, 1, 5);
    // Serial.println(axleY.move(265, 1800, 1, 5));
    // delay(12000);
    // axleZ.move(92, 1800, 0, 5);
    // axleX.move(255, 1800, 0, 5);
    // Serial.println(axleY.move(265, 1800, 0, 5));
    // delay(12000);
}

