#include <Arduino.h>
#include <EncButton.h>
#include <FastAccelStepper.h>

class AxleControl{
    public:
        AxleControl(uint8_t stepPin, uint8_t dirPin, uint8_t enablePin, 
            uint8_t m0, uint8_t m1, uint8_t m2, 
            uint8_t limitPin, uint8_t lead, uint8_t stepsPerRevolution, 
            uint16_t acceleration, uint16_t maxTravel) :
            maxTravel(maxTravel),
            stepsPerRevolution(stepsPerRevolution),
            lead(lead),
            M0(m0), M1(m1), M2(m2),
            ENABLE_PIN(enablePin),
            DIR_PIN(dirPin),
            STEP_PIN(stepPin),
            limitSwitch(limitPin)  {
        
            acceleration = acceleration;

        }
        void hardwareInit(); 
        bool move(double distance, uint16_t speedMMperMin, bool direction, uint8_t microstep); // Переместить каретку относительно текущего положения
        void moveToPosition(double targetPos, uint16_t speedMMperMin,  uint8_t microstep); // Переместить картеку в определнную точку
        void avtoHome(bool invert); // Превести каретку в координату 0
        void stop(); // Резко остановить движение

        double position; // Позиция каретки в абсолютной координате

        void moveCarriage(double distance, uint16_t speedMMperMin, bool direction, uint8_t microstep); // Временно public потом сделать private

  private:
        uint8_t const STEP_PIN, DIR_PIN, ENABLE_PIN, M0, M1, M2, lead, stepsPerRevolution; 
        uint16_t acceleration;
        uint16_t const maxTravel;
        void setDirection(bool dir);
        void setMicrostep(uint8_t microstep);
        

        static bool engineInitialized;               // общий флаг, чтобы engine.init() вызывался 1 раз
        static FastAccelStepperEngine engine;        // общий для всех моторов
        FastAccelStepper *stepper = nullptr;         // индивидуальный мотор

        Button limitSwitch;  
};
