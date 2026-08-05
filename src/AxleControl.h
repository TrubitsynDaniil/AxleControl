#include <Arduino.h>
#include <EncButton.h>
#include <FastAccelStepper.h>

class AxleControl{
    public:
        AxleControl(uint8_t stepPin, uint8_t dirPin, uint8_t enablePin, uint8_t microStep,
            uint8_t limitPin, uint8_t lead, uint8_t stepsPerRevolution, 
            uint16_t acceleration, uint16_t maxTravel, uint16_t maxReturnHomeTimeSec) :
            maxTravel(maxTravel),
            maxReturnHomeTimeSec(maxReturnHomeTimeSec),
            stepsPerRevolution(stepsPerRevolution),
            lead(lead),
            microStep(microStep),
            ENABLE_PIN(enablePin),
            DIR_PIN(dirPin),
            STEP_PIN(stepPin),
            limitSwitch(limitPin),
            acceleration(acceleration) 
        {

        }
        void hardwareInit();  // Функция иницилизации драйвера
        bool move(double distance, uint16_t speedMMperMin, bool direction); // Переместить каретку относительно текущего положения
        void moveToPosition(double targetPos, uint16_t speedMMperMin); // Переместить картеку в определнную точку
        void avtoHome(bool invert); // Превести каретку в координату 0
        bool isRunning();
        void stop(); // Резко остановить движение

        double position = 0.0; // Позиция каретки в абсолютной координате

        

  private:
        uint8_t const STEP_PIN, DIR_PIN, ENABLE_PIN, microStep, lead; 
        uint16_t acceleration;
        uint16_t const maxTravel, stepsPerRevolution, maxReturnHomeTimeSec;

        void setDirection(bool dir); // Задаем направление движения
        void moveCarriage(double distance, uint16_t speedMMperMin, bool direction); // Функция для передвижения
    
        static bool engineInitialized;               // общий флаг, чтобы engine.init() вызывался 1 раз
        static FastAccelStepperEngine engine;        // общий для всех моторов
        FastAccelStepper *stepper = nullptr;         // индивидуальный мотор

        Button limitSwitch;  
};
