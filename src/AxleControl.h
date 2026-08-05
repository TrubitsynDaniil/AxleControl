#pragma once
#include <Arduino.h>
#include <EncButton.h>
#include <FastAccelStepper.h>

class AxleControl{
    public:
        AxleControl(uint8_t stepPin, uint8_t dirPin, uint8_t enablePin, uint8_t microStep,
            uint8_t limitPin, uint8_t lead, uint8_t stepsPerRevolution, 
            uint16_t acceleration, uint16_t maxTravel, uint16_t maxReturnHomeTimeSec) :
            maxTravel(maxTravel),                       // Максимально возможное передвижение по оси от 0
            maxReturnHomeTimeSec(maxReturnHomeTimeSec), // Максимальное время возрата домой
            stepsPerRevolution(stepsPerRevolution),     // Сколько полных шагов делает мотор для одного оборота
            lead(lead),                                 // На сколько мм перемещается гайка за 1 оборот мотора
            microStep(microStep),                       // Сколько микрошагов в одном шаге 1, 2, 4, 8, 16, 32, 64, 128 ...
            ENABLE_PIN(enablePin),                         
            DIR_PIN(dirPin),
            STEP_PIN(stepPin),
            limitSwitch(limitPin),                      // Пин к которому подключен концевик
            acceleration(acceleration)                  // Ускорение с которым будет разгонятся мотор
        {

        }
        void begin();  // Функция иницилизации драйвера
        void enable();        // Включить удержание мотора
        void disable();       // Выключить удержание мотора
        bool move(double distance, uint16_t speedMMperMin, bool direction); // Переместить каретку относительно текущего положения
        void moveToPosition(double targetPos, uint16_t speedMMperMin); // Переместить картеку в определнную точку
        void autoHome(bool invert); // Превести каретку в координату 0
        void setCurrentPosition(double mm); // Функция для установки текущей позиции
        bool isRunning(); // Функция для проверки в движение ли мотор
        double getPosition(); // Функция для получения позиции мотора
        void stop(); // Резко остановить движение

  private:
        uint8_t const STEP_PIN, DIR_PIN, ENABLE_PIN, microStep, lead; 
        uint16_t acceleration;
        uint16_t const maxTravel, stepsPerRevolution, maxReturnHomeTimeSec;
        double position = 0.0; // Позиция каретки в абсолютной координате

        void setDirection(bool dir); // Задаем направление движения
        void moveCarriage(double distance, uint16_t speedMMperMin, bool direction); // Функция для передвижения
    
        static bool engineInitialized;               // общий флаг, чтобы engine.init() вызывался 1 раз
        static FastAccelStepperEngine engine;        // общий для всех моторов
        FastAccelStepper *stepper = nullptr;         // индивидуальный мотор

        Button limitSwitch;  
};
