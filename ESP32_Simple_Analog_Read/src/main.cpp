#include <Arduino.h>

#define TEST_READ_PIN 14
#define ANALOG_READ_PIN_1 39
#define ANALOG_READ_PIN_2 35

void setup()
{
  Serial.begin(115200);
  // Serial.println("Starting up...");
  // put your setup code here, to run once:
}

void loop()
{

  // For the Python plotting script

  int RMS_1 = analogRead(34);
  int RMS_2 = analogRead(33);
  // int RMS_1 = analogRead(ANALOG_READ_PIN_1);
  // int RMS_2 = analogRead(ANALOG_READ_PIN_2);
  // Serial.print(millis());
  // Serial.print("max:4096,");
  // Serial.print("v1:");
  Serial.print(RMS_1);
  Serial.print(","); // for the python charts
  // Serial.print(",v2:");
  Serial.println(RMS_2);

  // // For the Arduino Serial PLotter
  // int RMS_1 = analogRead(ANALOG_READ_PIN_1);
  // int RMS_2 = analogRead(ANALOG_READ_PIN_2);
  // // Serial.print(millis());
  // // Serial.print("max:4096,");
  // Serial.print("max:3500,");
  // Serial.print("min:2600,");
  // Serial.print("v1:");
  // Serial.print(RMS_1);
  // Serial.print(",v2:");
  // Serial.println(RMS_2);

  // int test_val = analogRead(TEST_READ_PIN);
  // Serial.print(millis());
  // Serial.print("\tRMS value Read\tv1=");
  // Serial.println(test_val, BIN);

  delay(1);
}
