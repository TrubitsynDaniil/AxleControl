#include <Arduino.h>
#include <EncButton.h>
#include "AxleControl.h"

// SD карта
// #define SD_MOSI 
// #define SD_MISO 
// #define SD_SCK 
// #define SD_CS 

// Мотор оси X
#define STEP_PIN_X 4
#define DIR_PIN_X 16
#define ENABLE_PIN_X 17
#define RST_SLP_X 5 
#define M0_X 18
#define M1_X 19
#define M2_X 21
#define LIMIT_X_PIN 34
#define LEAD_X 8
#define stepsPerRevolution_x 200
#define accelerationMmS2_x  80
#define LEFT 0
#define RIGHT 1
#define maximumDownX 300
#define xWorkStart 0

// Мотор оси Y 
#define STEP_PIN_Y 22
#define DIR_PIN_Y 23
#define ENABLE_PIN_Y 2 
#define RST_SLP_Y 5
#define M0_Y 13
#define M1_Y 15
#define M2_Y 0
#define LIMIT_Y_PIN 39  // вход, только INPUT

#define LEAD_Y 8
#define stepsPerRevolution_y 200
#define accelerationMmS2_y  80
#define BACK 0
#define FORWARD 1
#define maximumDownY 400
#define yWorkStart 0

// Мотор оси Z  
#define STEP_PIN_Z 12
#define DIR_PIN_Z 14
#define ENABLE_PIN_Z 27 
#define RST_SLP_Z 26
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

AxleControl axleX(STEP_PIN_X, DIR_PIN_X, ENABLE_PIN_X,
    RST_SLP_X, M0_X, M1_X,
    M2_X, LIMIT_X_PIN, LEAD_X, 
    stepsPerRevolution_x, accelerationMmS2_x, maximumDownX); // 1 - Вправо. 0 - Влево

AxleControl axleY(STEP_PIN_Y, DIR_PIN_Y, ENABLE_PIN_Y,
    RST_SLP_Y, M0_Y, M1_Y,
    M2_Y, LIMIT_Y_PIN, LEAD_Y, 
    stepsPerRevolution_y, accelerationMmS2_y, maximumDownY); // 1 - Вперед . 0 - Назад

AxleControl axleZ(STEP_PIN_Z, DIR_PIN_Z, ENABLE_PIN_Z,
   RST_SLP_Z, M0_Z, M1_Z,
   M2_Z, LIMIT_Z_PIN, LEAD_Z, 
   stepsPerRevolution_z, accelerationMmS2_z, maximumDownZ); // 1 - Вниз. 0 - Вверх

void setup() {
    Serial.begin(115200);
    Serial.println("Wait command");
    // axleZ.move(70, 900, 1, 5);
    // axleX.move(150, 900, 1, 5);
    // delay(10000);
    // axleZ.move(70, 900, 0, 5);
    // axleX.move(150, 900, 0, 5);
    //axleY.move(10, 3600, 0, 5);
}



void loop() {
    // if(Serial.available()){
    //     int mm = Serial.parseInt();
    //     int diri = Serial.parseInt();
    //     if(mm == 9){
    //         axleZ.avtoHome();
    //     }
    //     else{
    //         axleZ.move(mm, 900, diri, 5);
    //     }
    // }
    // if(Serial.available()){
    //     int mm = Serial.parseInt();
    //     int diri = Serial.parseInt();
    //     Serial.println("Ok");
    //     if(mm == 9){
    //         axleY.avtoHome();
    //     }
    //     else{
    //         axleY.move(mm, 3600, diri, 5);
    //     }
    // }

    axleZ.move(85, 900, 1, 5);
    axleX.move(250, 3600, 1, 5);
    axleY.move(250, 3600, 1, 5);
    delay(8000);
    axleZ.move(85, 900, 0, 5);
    axleX.move(250, 3600, 0, 5);
    axleY.move(250, 3600, 0, 5);
    delay(8000);
}

