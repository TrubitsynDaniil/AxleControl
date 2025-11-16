#include "AxleControl.h"

bool AxleControl::engineInitialized = false;
FastAccelStepperEngine AxleControl::engine;

// Функция иницилизации драйвера
void AxleControl::hardwareInit(){
    pinMode(ENABLE_PIN, OUTPUT);
    pinMode(DIR_PIN, OUTPUT);
    pinMode(STEP_PIN, OUTPUT);  
    pinMode(M0, OUTPUT);
    pinMode(M1, OUTPUT);
    pinMode(M2, OUTPUT);

    digitalWrite(ENABLE_PIN, 1);
    delayMicroseconds(300);
    digitalWrite(ENABLE_PIN, 0);
    digitalWrite(STEP_PIN, 0);

    if (!engineInitialized) {
        engine.init();
        engineInitialized = true;
    }

    stepper = engine.stepperConnectToPin(STEP_PIN);
    if (stepper) {
      stepper->setEnablePin(ENABLE_PIN);
      stepper->setAutoEnable(false);   // не отключаем питание
      stepper->enableOutputs();        // удерживаем мотор
    }
}

void AxleControl::setDirection(bool dir){
    digitalWrite(DIR_PIN, dir);
}

// Функция выбора микрошага
void AxleControl::setMicrostep(uint8_t microstep){
    if (microstep > 5) microstep = 5;
    bool table[6][3] = {
        {0, 0, 0}, // Полный шаг 2^0
        {1, 0, 0}, // 1/2 2^1
        {0, 1, 0}, // 1/4 2^2
        {1, 1, 0}, // 1/8 2^3
        {0, 0, 1}, // 1/16 2^4
        {1, 0, 1} // 1/32 2^5
    };

    digitalWrite(M0, table[microstep][0]);
    digitalWrite(M1, table[microstep][1]);
    digitalWrite(M2, table[microstep][2]);
}

void AxleControl::moveCarriage(double distance, uint16_t speedMMperMin, bool direction, uint8_t microstep){
    // ~~~~~~~~~~~~~~~~ Задаем параметры для движения ~~~~~~~~~~~~~~~~
    setDirection(direction);
    setMicrostep(microstep);
    stepper->enableOutputs();   // EN активен → мотор под током

    // ~~~~~~~~~~~~~~~~ Вычисляем количество шагов ~~~~~~~~~~~~~~~~
    double oneStepMm = lead / (double)(stepsPerRevolution * pow(2, microstep)); // мм на один шаг
    long totalSteps = (long)(distance / oneStepMm); // Всего шагов
    uint16_t mmS = speedMMperMin / 60;
    uint16_t speedSteps = mmS * ((stepsPerRevolution * pow(2, microstep) ) / lead);
    uint16_t accelerationSteps = acceleration * ((stepsPerRevolution * pow(2, microstep)) / lead);

    // ~~~~~~~~~~~~~~~~ Совершаем движение ~~~~~~~~~~~~~~~~
    stepper->setSpeedInHz(speedSteps);         // скорость (шагов в секунду)
    stepper->setAcceleration(accelerationSteps);      // ускорение (шагов/с²)
    stepper->move(totalSteps);
}

// Функция для относительного перемещения
bool AxleControl::move(double distance, uint16_t speedMMperMin, bool direction, uint8_t microstep){
    // ~~~~~~~~~~~~~~~~ Проверка на возможность движения ~~~~~~~~~~~~~~~~
    // Если расстояние или скорость некорректны (≤ 0) — не выполняем
    if(distance <= 0 || speedMMperMin <= 0) { return false; } 
    // Если движение от концевика выходит за пределы максимального хода — не выполняем
    if(direction && (position + distance) > maxTravel) { return false; } 
    // Если при движению к концевику позиция становится отрицательной  — не выполняем
    if(!direction && (position - distance) < 0) { return false; }  

    // ~~~~~~~~~~~~~~~~ Изменяем значение позиции ~~~~~~~~~~~~~~~~
    if(direction){ position += distance; } // Прибавляем к позиции дистанцию если каретка едет от концевика
    else{ position -= distance; } // Отнимаем от позиции дистанцию если каретка едет к концевику

    moveCarriage(distance, speedMMperMin, direction, microstep);
    return true;
}

// Функция для перемещения каретки в определенную точку
void AxleControl::moveToPosition(double targetPos, uint16_t speedMMperMin,  uint8_t microstep){
    bool dir;

    double distance = position - targetPos;

    if(distance == 0) { return; } // Если нет перемещения — не выполняем

    if(distance < 0){ // Если перемещение отрицательное значит двигаемся от коцевика на рсатояние по модулю
        dir = 1; // Двигаемся от коцевика
        distance = -distance;
    }
    else{
       dir = 0; // Двигаемся к коцевику
    }

    move(distance, speedMMperMin, dir, microstep); // Выполняем движение
}

// false концеыик со стороны мотора true концевик на протовоположной стороне от мотора
void AxleControl::avtoHome(bool invert){
    uint16_t speed;
    if(lead == 2){
        speed = 900;
    }
    else{
        speed = 3600;
    }
    moveCarriage(5.0, speed, !invert, 5); // Растояние, скорость, направление, степень микрошага
    delay(1000);
    Serial.println("Start");
    moveCarriage(maxTravel + 5, speed, invert, 5);

    unsigned long start = millis();
    while (millis() - start < 15000) { // максимум 15 секунд
        limitSwitch.tick();
        if (limitSwitch.press()) {
            stop();
            position = 0;
            Serial.println("Conect");
            return;
        }
    }
    stop(); // аварийная остановка при отсутствии концевика

}

void AxleControl::stop(){
    stepper->stopMove();
    stepper->disableOutputs();  // EN неактивен → катушки обесточены
    delay(1000);
    stepper->enableOutputs();   // EN активен → мотор под током
}
