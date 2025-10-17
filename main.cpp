#include "mbed.h"
#include "math.h"

DigitalOut Buzzer{LED1};
AnalogIn APPS0{PA_4};
AnalogIn APPS1{PA_3};
AnalogIn BreakSensor{PA_1};
DigitalIn DriverSwitch{PA_0};

const float breakSensorLow = 0.25;
const float breakSensorHigh = 2.7;
float breakSensorVoltage;
float breakSensorPercentage;
float implausibility = false;

bool breakPedalPressed = false;
bool driverButtonPressed = false;
bool readyToDrive = false;

bool checkReadyToDrive();
bool checkBreakPressed();

int main()
{

    float APPS0Voltage;
    float APPS1Voltage;
    float APPS0Percentage;
    float APPS1Percentage;
    float averagePercentage;
    const float APPS0ImplausibilityLow = 0.25;
    const float APPS1ImplausibilityLow = 0.3;
    const float APPS0ImplausibilityHigh = 2.25;
    const float APPS1ImplausibilityHigh = 2.7;

    while(true) {

        if (!readyToDrive) readyToDrive = checkReadyToDrive();
        if (!readyToDrive) {
            printf("0\n");
            ThisThread::sleep_for(20ms);
            continue;
        }

        APPS0Voltage = APPS0.read()*3.3;
        APPS1Voltage = APPS1.read()*3.3;
        APPS0Percentage = (APPS0Voltage - APPS0ImplausibilityLow) / (APPS0ImplausibilityHigh - APPS0ImplausibilityLow) * 100;
        APPS1Percentage = (APPS1Voltage - APPS1ImplausibilityLow) / (APPS1ImplausibilityHigh - APPS1ImplausibilityLow) * 100;
        averagePercentage = (APPS0Percentage + APPS1Percentage) / 2;

        if (std::abs(APPS0Percentage - APPS1Percentage) > 10) {
            printf("0\n");
            implausibility = true;
            ThisThread::sleep_for(20ms);
            continue;
        }
        if (APPS0Voltage < APPS0ImplausibilityLow || APPS0Voltage > APPS0ImplausibilityHigh) {
            printf("0\n");
            implausibility = true;
            ThisThread::sleep_for(20ms);
            continue;
        }
        if (APPS1Voltage < APPS1ImplausibilityLow || APPS1Voltage > APPS1ImplausibilityHigh) {
            printf("0\n");
            implausibility = true;
            ThisThread::sleep_for(20ms);
            continue;
        }

        printf("%f%%\n", averagePercentage);
        implausibility = false;

        ThisThread::sleep_for(20ms);
    }

    return 0;
}

bool checkReadyToDrive() {
    if (!breakPedalPressed) {
        breakPedalPressed = checkBreakPressed();
        return false;
    }

    driverButtonPressed = DriverSwitch.read();
    if (!driverButtonPressed) return false;

    Buzzer.write(1);
    ThisThread::sleep_for(chrono::seconds(2));
    Buzzer.write(0);

    return true;
}

bool checkBreakPressed() {
    driverButtonPressed = DriverSwitch.read();
    if (driverButtonPressed) return false;

    breakSensorVoltage = BreakSensor.read()*3.3;
    breakSensorPercentage = (breakSensorVoltage - breakSensorLow) / (breakSensorHigh - breakSensorLow) * 100;
    return breakSensorPercentage > 80;
}