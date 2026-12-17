#include <Wire.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>

#define IR1 PA0
#define IR2 PA1
#define IR3 PA2

#define BUZZER PA8
#define RED_LED PA9

hd44780_I2Cexp lcd;

const float distanceMeters = 0.20;
const float speedLimit = 20.0;

unsigned long startTime;
float speedKMH;

int state = 0;

void setup() {
  pinMode(IR1, INPUT);
  pinMode(IR2, INPUT);
  pinMode(IR3, INPUT);

  pinMode(BUZZER, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  digitalWrite(BUZZER, HIGH);
  digitalWrite(RED_LED, LOW);

  lcd.begin(20, 4);
  lcd.backlight();
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("SCHOOL ZONE");

  lcd.setCursor(0, 1);
  lcd.print("READY");

  lcd.setCursor(0, 2);
  lcd.print("LIMIT: 20 km/h");
}

void loop() {

  // STATE 0: Wait for IR1
  if (state == 0) {

    if (digitalRead(IR1) == LOW) {

      startTime = micros();
      state = 1;

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("SCHOOL ZONE");

      lcd.setCursor(0, 1);
      lcd.print("MEASURING...");
    }
  }

  // STATE 1: IR1 detected, wait for IR2
  else if (state == 1) {

    if (digitalRead(IR2) == LOW) {

      unsigned long elapsedTime = micros() - startTime;

      float timeSeconds = elapsedTime / 1000000.0;

      speedKMH = (distanceMeters / timeSeconds) * 3.6;

      state = 2;

      lcd.clear();

      lcd.setCursor(0, 0);
      lcd.print("SCHOOL ZONE");

      lcd.setCursor(0, 1);
      lcd.print("SPEED:");

      lcd.setCursor(7, 1);
      lcd.print(speedKMH, 1);

      lcd.print(" km/h");

      lcd.setCursor(0, 2);
      lcd.print("WAITING IR3...");
    }
  }

  // STATE 2: Wait for IR3
  else if (state == 2) {

    if (digitalRead(IR3) == LOW) {

      lcd.clear();

      lcd.setCursor(0, 0);
      lcd.print("SCHOOL ZONE");

      lcd.setCursor(0, 1);
      lcd.print("SPEED:");

      lcd.setCursor(7, 1);
      lcd.print(speedKMH, 1);

      lcd.print(" km/h");

      if (speedKMH > speedLimit) {

        lcd.setCursor(0, 2);
        lcd.print("STATUS: OVERSPEED");

        digitalWrite(RED_LED, HIGH);
        digitalWrite(BUZZER, LOW);

        delay(3000);

        digitalWrite(RED_LED, LOW);
        digitalWrite(BUZZER, HIGH);
      }

      else {

        lcd.setCursor(0, 2);
        lcd.print("STATUS: SAFE");

        digitalWrite(RED_LED, LOW);
        digitalWrite(BUZZER, HIGH);

        delay(2000);
      }

      lcd.setCursor(0, 3);
      lcd.print("LIMIT: 20 km/h");

      state = 3;
    }
  }

  // STATE 3: Wait until all sensors are clear
  else if (state == 3) {

    if (digitalRead(IR1) == HIGH &&
        digitalRead(IR2) == HIGH &&
        digitalRead(IR3) == HIGH) {

      state = 0;

      lcd.clear();

      lcd.setCursor(0, 0);
      lcd.print("SCHOOL ZONE");

      lcd.setCursor(0, 1);
      lcd.print("READY");

      lcd.setCursor(0, 2);
      lcd.print("LIMIT: 20 km/h");
    }
  }
}
