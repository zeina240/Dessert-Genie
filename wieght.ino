#include "HX711.h"

// HX711 pins
#define DT 5
#define SCK 4

HX711 scale;

// ضع معامل المعايرة هنا بعد حسابه
float calibration_factor = 83.4;   // غيري هذا الرقم حسب تجربتك

void setup() {

  Serial.begin(9600);

  Serial.println("HX711 Weight Scale");

  scale.begin(DT, SCK);

  delay(1000);

  if (!scale.is_ready()) {
    Serial.println("HX711 NOT READY");
    while (1);
  }

  Serial.println("HX711 READY");

  // تصفير الميزان
  Serial.println("Remove all weight...");
  delay(3000);

  scale.set_scale();
  scale.tare();

  Serial.println("ZERO DONE");

  // وضع معامل المعايرة
  scale.set_scale(calibration_factor);

  Serial.println("Place weight...");
}


void loop() {

  if (scale.is_ready()) {

    float weight = scale.get_units(10);

    Serial.print("Weight: ");
    Serial.print(weight, 2);
    Serial.println(" g");

  } 
  else {

    Serial.println("HX711 NOT READY");

  }

  delay(500);
}