#include <Arduino.h>
#include <limits.h>
#include "HX711.h"

const int LOADCELL_DOUT_PIN = 3;
const int LOADCELL_SCK_PIN = 2;

HX711 scale;

float calibration_factor = 723.5; // Adjust this value to calibrate the scale

void setup()
{
  Serial.begin(115200);
  Serial.println("'t' = tare, 'r' = drift");

  scale.begin(LOADCELL_DOUT_PIN, LOADCELL_SCK_PIN);

  if (!scale.wait_ready_timeout(2000))
  {
    Serial.println("ERROR: HX711 not found");
    while (1)
      ;
  }

  scale.set_scale(calibration_factor);
  scale.tare(20);
  Serial.println("Tared");
}

void loop()
{
  if (Serial.available())
  {
    char cmd = Serial.read();
    if (cmd == 't')
    {
      scale.tare(20);
      Serial.println(">> Tared.");
    }
    else if (cmd == 'r')
    {
      long minVal = LONG_MAX, maxVal = LONG_MIN;
      double sum = 0;
      for (int i = 0; i < 20; i++)
      {
        long v = scale.get_units(1);
        if (v < minVal)
          minVal = v;
        if (v > maxVal)
          maxVal = v;
        sum += v;
        delay(100);
      }
      Serial.print(">> Avg: ");
      Serial.print(sum / 20.0, 2);
      Serial.print(" | Min: ");
      Serial.print(minVal);
      Serial.print(" | Max: ");
      Serial.print(maxVal);
      Serial.print(" | Spread: ");
      Serial.println(maxVal - minVal);
    }
  }

  if (scale.is_ready())
  {
    Serial.print("Weight (g): ");
    Serial.println(scale.get_units(5), 2);
  }
  delay(500);
}