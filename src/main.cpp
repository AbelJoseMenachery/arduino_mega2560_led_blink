#include <Arduino.h>
#include <Servo.h>

// ======================================================
// SERVOS
// ======================================================

Servo baseServo;
Servo armServo;

// ======================================================
// PINS
// ======================================================

const int BASE_PIN = 9;
const int ARM_PIN  = 10;

// ======================================================
// PWM VALUES
// ======================================================

const int STOP_PWM  = 90;

const int LEFT_PWM  = 60;
const int RIGHT_PWM = 120;

// ======================================================
// CALIBRATION
// ======================================================

// 3500 ms = 360 degrees
const float MS_PER_DEGREE =
    3500.0 / 360.0;

// ======================================================
// MOVEMENT TIMES
// ======================================================

// BASE
const int BASE_RIGHT_40 =
    40 * MS_PER_DEGREE;

const int BASE_LEFT_80 =
    80 * MS_PER_DEGREE;

// ARM
const int ARM_100 =
    100 * MS_PER_DEGREE;

// ======================================================
// STOP ALL
// ======================================================

void stopAll()
{
    baseServo.write(STOP_PWM);
    armServo.write(STOP_PWM);
}

// ======================================================
// SETUP
// ======================================================

void setup()
{
    Serial.begin(9600);

    baseServo.attach(BASE_PIN);
    armServo.attach(ARM_PIN);

    stopAll();

    Serial.println();
    Serial.println("=================================");
    Serial.println(" SMOOTH SERVO WAVE READY");
    Serial.println("=================================");
    Serial.println("Commands:");
    Serial.println("start");
    Serial.println("stop");
    Serial.println("=================================");
    Serial.println();
}

// ======================================================
// LOOP
// ======================================================

void loop()
{
    if (Serial.available())
    {
        String command =
            Serial.readStringUntil('\n');

        command.trim();

        command.toLowerCase();

        // ==================================
        // START
        // ==================================

        if (command == "start")
        {
            Serial.println("STARTING MOTION");

            // ==================================
            // REPEAT 2 TIMES
            // ==================================

            for (int i = 1; i <= 2; i++)
            {
                Serial.print("CYCLE ");
                Serial.println(i);

                // ----------------------------------
                // BASE RIGHT 40
                // ARM RIGHT 100
                // ----------------------------------

                Serial.println("RIGHT MOTION");

                baseServo.write(RIGHT_PWM);
                armServo.write(RIGHT_PWM);

                delay(ARM_100);

                // ----------------------------------
                // BASE LEFT 80
                // ARM LEFT 100
                // ----------------------------------

                Serial.println("LEFT MOTION");

                baseServo.write(LEFT_PWM);
                armServo.write(LEFT_PWM);

                delay(ARM_100);

                // ----------------------------------
                // RETURN CENTER
                // ----------------------------------

                Serial.println("RETURN CENTER");

                baseServo.write(RIGHT_PWM);
                armServo.write(RIGHT_PWM);

                delay(ARM_100);
            }

            stopAll();

            Serial.println("SEQUENCE COMPLETE");
        }

        // ==================================
        // STOP
        // ==================================

        else if (command == "stop")
        {
            stopAll();

            Serial.println("ALL SERVOS STOPPED");
        }
    }
} 