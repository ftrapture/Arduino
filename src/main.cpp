#include <Arduino.h>

#define RIGHT_TRIG 4
#define RIGHT_ECHO 5

#define LEFT_TRIG 16
#define LEFT_ECHO 17

#define LEFT_IN1  27
#define LEFT_IN2  26

#define RIGHT_IN1 25
#define RIGHT_IN2 33

// #define IR_SENSOR 18 

#define SAFE_DISTANCE    8   

#define DANGER_DISTANCE  4    

#define CRITICAL_DISTANCE 2   

#define MOTOR_SPEED      120  

#define TURN_SPEED       100   

long leftDist = 0;
long rightDist = 0;

// int blackDetectionCount = 0;
// bool wasOnBlack = false;
// bool goingBackward = false;       
// bool freeRoaming = false;         

void stopMotors() {
    analogWrite(LEFT_IN1, 0);
    analogWrite(LEFT_IN2, 0);
    analogWrite(RIGHT_IN1, 0);
    analogWrite(RIGHT_IN2, 0);
}

void goForward() {
    analogWrite(LEFT_IN1, MOTOR_SPEED);
    analogWrite(LEFT_IN2, 0);
    analogWrite(RIGHT_IN1, MOTOR_SPEED);
    analogWrite(RIGHT_IN2, 0);
}

void goBackward() {
    analogWrite(LEFT_IN1, 0);
    analogWrite(LEFT_IN2, MOTOR_SPEED);
    analogWrite(RIGHT_IN1, 0);
    analogWrite(RIGHT_IN2, MOTOR_SPEED);
}

void rotateLeft() {

    analogWrite(LEFT_IN1, 0);
    analogWrite(LEFT_IN2, TURN_SPEED);

    analogWrite(RIGHT_IN1, TURN_SPEED);
    analogWrite(RIGHT_IN2, 0);
}

void rotateRight() {

    analogWrite(LEFT_IN1, TURN_SPEED);
    analogWrite(LEFT_IN2, 0);

    analogWrite(RIGHT_IN1, 0);
    analogWrite(RIGHT_IN2, TURN_SPEED);
}

long readDistance(int trigPin, int echoPin) {

    int timeout = 0;
    while (digitalRead(echoPin) == HIGH && timeout < 100) {
        delayMicroseconds(10);
        timeout++;
    }

    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    long duration = pulseIn(echoPin, HIGH, 30000);  

    if (duration == 0) {
        return 200;  

    }

    long distance = duration * 0.034 / 2;

    if (distance < 2) distance = 2;
    if (distance > 200) distance = 200;

    return distance;
}

long getReliableDistance(int trigPin, int echoPin) {
    long readings[3];
    long sum = 0;
    int validCount = 0;

    for (int i = 0; i < 3; i++) {
        readings[i] = readDistance(trigPin, echoPin);
        delay(20);  

        if (readings[i] >= 2 && readings[i] <= 200) {
            sum += readings[i];
            validCount++;
        }
    }

    if (validCount == 0) {
        return 200;  

    }

    return sum / validCount;
}

void readBothSensors() {
    stopMotors();
    delay(50);  

    leftDist = getReliableDistance(LEFT_TRIG, LEFT_ECHO);
    delay(30);  

    rightDist = getReliableDistance(RIGHT_TRIG, RIGHT_ECHO);

    Serial.print("LEFT: ");
    Serial.print(leftDist);
    Serial.print(" cm | RIGHT: ");
    Serial.print(rightDist);
    Serial.println(" cm");
}

// bool isOnBlack() {
//     int reading = digitalRead(IR_SENSOR);
//     Serial.print("IR: ");
//     Serial.println(reading);
//     return (reading == LOW);
// }

// void safeLeftTurn() {
//     Serial.println(">>> SAFE LEFT TURN");
//     int turnAttempts = 0;
//     while (turnAttempts < 20) {
//         leftDist = getReliableDistance(LEFT_TRIG, LEFT_ECHO);
//         delay(20);
//         rightDist = getReliableDistance(RIGHT_TRIG, RIGHT_ECHO);
//         if (leftDist >= SAFE_DISTANCE && turnAttempts > 5) break;
//         if (leftDist < CRITICAL_DISTANCE || rightDist < CRITICAL_DISTANCE) {
//             goBackward(); delay(200); stopMotors(); delay(50);
//         }
//         rotateLeft(); delay(150); stopMotors(); delay(50);
//         turnAttempts++;
//     }
//     stopMotors();
// }

// void safeRightTurn() {
//     Serial.println(">>> SAFE RIGHT TURN");
//     int turnAttempts = 0;
//     while (turnAttempts < 20) {
//         leftDist = getReliableDistance(LEFT_TRIG, LEFT_ECHO);
//         delay(20);
//         rightDist = getReliableDistance(RIGHT_TRIG, RIGHT_ECHO);
//         if (rightDist >= SAFE_DISTANCE && turnAttempts > 5) break;
//         if (leftDist < CRITICAL_DISTANCE || rightDist < CRITICAL_DISTANCE) {
//             goBackward(); delay(200); stopMotors(); delay(50);
//         }
//         rotateRight(); delay(150); stopMotors(); delay(50);
//         turnAttempts++;
//     }
//     stopMotors();
// }

void setup() {
    Serial.begin(115200);

    pinMode(RIGHT_TRIG, OUTPUT);
    pinMode(RIGHT_ECHO, INPUT);
    pinMode(LEFT_TRIG, OUTPUT);
    pinMode(LEFT_ECHO, INPUT);

    pinMode(LEFT_IN1, OUTPUT);
    pinMode(LEFT_IN2, OUTPUT);
    pinMode(RIGHT_IN1, OUTPUT);
    pinMode(RIGHT_IN2, OUTPUT);

    stopMotors();

    Serial.println("=================================");
    Serial.println("   SIMPLE NAVIGATION SYSTEM");
    Serial.println("   Left + Right Sensor Check");
    Serial.println("=================================");

    delay(2000);
}

void loop() {

    // bool onBlack = isOnBlack();
    // if (onBlack && !wasOnBlack) {
    //     if (goingBackward) {
    //         stopMotors(); delay(500);
    //         safeRightTurn();
    //         freeRoaming = true; goingBackward = false;
    //         wasOnBlack = true; return;
    //     }
    //     blackDetectionCount++;
    //     if (blackDetectionCount == 1) { stopMotors(); delay(10000); }
    //     else if (blackDetectionCount == 2) { stopMotors(); delay(5000); safeLeftTurn(); }
    //     else if (blackDetectionCount == 3) { /* skip */ }
    //     else if (blackDetectionCount == 4) { stopMotors(); delay(5000); goingBackward = true; }
    // }
    // wasOnBlack = onBlack;
    // if (goingBackward) {
    //     goBackward(); delay(100); stopMotors(); delay(50); return;
    // }

    readBothSensors();

    if (leftDist < CRITICAL_DISTANCE || rightDist < CRITICAL_DISTANCE) {
        Serial.println("!!! CRITICAL - TOO CLOSE !!!");
        stopMotors();
        delay(100);

        goBackward();
        delay(300);
        stopMotors();
        delay(100);

        readBothSensors();
    }

    if (leftDist >= SAFE_DISTANCE && rightDist >= SAFE_DISTANCE) {
        Serial.println(">>> BOTH CLEAR - FORWARD");
        goForward();
        delay(200);  

        stopMotors();
    }

    else if (leftDist < DANGER_DISTANCE && rightDist < DANGER_DISTANCE) {
        Serial.println(">>> BOTH BLOCKED - BACKING UP FIRST");

        goBackward();
        delay(350);
        stopMotors();
        delay(100);
        
        readBothSensors();
        
        Serial.println(">>> NOW ROTATING TO FIND PATH");
        if (rightDist >= leftDist) {
            Serial.println("    Rotating RIGHT...");
            rotateRight();
        } else {
            Serial.println("    Rotating LEFT...");
            rotateLeft();
        }
        delay(250);

        stopMotors();
        delay(100);
    }

    else if (leftDist > rightDist) {
        Serial.print(">>> LEFT CLEARER (");
        Serial.print(leftDist);
        Serial.print(" > ");
        Serial.print(rightDist);
        Serial.println(") - TURN LEFT");

        if (rightDist < DANGER_DISTANCE) {
            rotateLeft();
            delay(250);
        } else {

            analogWrite(LEFT_IN1, MOTOR_SPEED * 0.4);
            analogWrite(LEFT_IN2, 0);
            analogWrite(RIGHT_IN1, MOTOR_SPEED);
            analogWrite(RIGHT_IN2, 0);
            delay(200);
        }
        stopMotors();
    }

    else if (rightDist > leftDist) {
        Serial.print(">>> RIGHT CLEARER (");
        Serial.print(rightDist);
        Serial.print(" > ");
        Serial.print(leftDist);
        Serial.println(") - TURN RIGHT");

        if (leftDist < DANGER_DISTANCE) {
            rotateRight();
            delay(250);
        } else {

            analogWrite(LEFT_IN1, MOTOR_SPEED);
            analogWrite(LEFT_IN2, 0);
            analogWrite(RIGHT_IN1, MOTOR_SPEED * 0.4);
            analogWrite(RIGHT_IN2, 0);
            delay(200);
        }
        stopMotors();
    }

    else {
        Serial.println(">>> EQUAL DISTANCE");
        if (leftDist >= SAFE_DISTANCE) {
            Serial.println("    Safe - going forward");
            goForward();
            delay(150);
            stopMotors();
        } else {
            Serial.println("    Not safe - rotating right");
            rotateRight();
            delay(200);
            stopMotors();
        }
    }

    delay(50);
}

