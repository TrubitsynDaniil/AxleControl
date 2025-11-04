#include <Arduino.h>
#include <EncButton.h>
#include <FastAccelStepper.h>

class AxleControl{
    public:
        AxleControl(uint8_t stepPin, uint8_t dirPin, uint8_t enablePin, 
            uint8_t rstSlp, uint8_t m0, uint8_t m1, 
            uint8_t m2, uint8_t limitPin, uint8_t lead, 
            uint8_t stepsPerRevolution, uint16_t acceleration, uint16_t maxTravel) : limitSwitch(limitPin)  {

            this->STEP_PIN = stepPin;
            this->DIR_PIN = dirPin;
            this->ENABLE_PIN = enablePin;
            this->RST_SLP = rstSlp;
            this->M0 = m0;
            this->M1 = m1;
            this->M2 = m2;
            this->lead = lead;
            this->stepsPerRevolution = stepsPerRevolution;
            this->acceleration = acceleration;
            this->maxTravel = maxTravel;

            init(); 
        }

        void move(double distance, uint16_t speedMMperMin, bool direction, uint8_t microstep); // Переместить каретку относительно текущего положения
        void moveToPosition(uint16_t targetPos, uint16_t speedMMperMin,  uint8_t microstep); // Переместить картеку в определнную точку
        void avtoHome(); // Превести каретку в координату 0
        void stop(); // Резко остановить движение

        double position; // Позиция каретки в абсолютной координате

  private:
        uint8_t STEP_PIN, DIR_PIN, ENABLE_PIN, RST_SLP, M0, M1, M2, lead, stepsPerRevolution; 
        uint16_t acceleration, maxTravel;
        void init(); 
        void setDirection(bool dir);
        void setMicrostep(uint8_t microstep);

        static bool engineInitialized;               // общий флаг, чтобы engine.init() вызывался 1 раз
        static FastAccelStepperEngine engine;        // общий для всех моторов
        FastAccelStepper *stepper = nullptr;         // индивидуальный мотор

        Button limitSwitch;  
};
