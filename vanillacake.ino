#include "HX711.h"

//========================================
// HX711
//========================================

#define DT 5
#define SCK 4

HX711 scale;

float calibration_factor = 400.0;


//========================================
// FEEDER ENABLE PINS
//========================================

#define F1_EN    28       // Flour
#define F2_EN    38    // Semolina
#define F3_EN    A10     // Sugar
#define F4_EN    A13     // Cocoa


//========================================
// FEEDER DIR / STEP
// IMPORTANT:
// هاي البنات لازم تكون حسب توصيل الفيدرات الفعلي عندكم
//========================================

#define F1_DIR   46
#define F1_STEP  30

#define F3_DIR   A9
#define F3_STEP  A8


//========================================
// RAIL
//========================================

#define BELT_DIR   32
#define BELT_STEP  52
#define BELT_EN    26


//========================================
// MIXER
//========================================

#define M_EN     10
#define M_DIR    48


//========================================
// PUMPS
//========================================

// Pump Driver 1
#define P1_IN1   17
#define P1_IN2   16
#define P1_IN3   15
#define P1_IN4   14

// Pump Driver 2
#define P2_IN1   6
#define P2_IN2   13
#define P2_IN3   12
#define P2_IN4   11


//========================================
// RECIPE - ONE SERVING
//========================================

const float FLOUR_TARGET = 75.0;     // g
const float SUGAR_TARGET = 50.0;     // g

const float MILK_TARGET = 60.0;      // g تقريباً 60ml
const float OIL_TARGET = 18.0;       // g تقريباً 20ml
const float VANILLA_TARGET = 1.0;    // g تقريباً 1ml


//========================================
// FEEDER SPEED
//========================================

const int STEP_DELAY = 1500;


//========================================
// PUMP SPEED / TIME
//========================================

// هذه قيم أولية فقط.
// لازم نعاير كل مضخة حسب كمية السائل التي تضخها في الثانية.

const unsigned long MILK_MAX_TIME = 15000;
const unsigned long OIL_MAX_TIME = 10000;
const unsigned long VANILLA_MAX_TIME = 5000;


//========================================
// SETUP
//========================================

void setup()
{
  Serial.begin(9600);

  //======================================
  // FEEDER PINS
  //======================================

  pinMode(F1_DIR, OUTPUT);
  pinMode(F1_STEP, OUTPUT);
  pinMode(F1_EN, OUTPUT);

  pinMode(F3_DIR, OUTPUT);
  pinMode(F3_STEP, OUTPUT);
  pinMode(F3_EN, OUTPUT);


  //======================================
  // باقي الفيدرات OFF
  //======================================

  pinMode(F2_EN, OUTPUT);
  pinMode(F4_EN, OUTPUT);

  digitalWrite(F2_EN, HIGH);
  digitalWrite(F4_EN, HIGH);


  //======================================
  // F1 / F3 OFF بالبداية
  //======================================

  digitalWrite(F1_EN, HIGH);
  digitalWrite(F3_EN, HIGH);

  digitalWrite(F1_STEP, LOW);
  digitalWrite(F3_STEP, LOW);

  digitalWrite(F1_DIR, HIGH);
  digitalWrite(F3_DIR, HIGH);


  //======================================
  // RAIL OFF
  //======================================

  pinMode(BELT_DIR, OUTPUT);
  pinMode(BELT_STEP, OUTPUT);
  pinMode(BELT_EN, OUTPUT);

  digitalWrite(BELT_EN, HIGH);
  digitalWrite(BELT_STEP, LOW);


  //======================================
  // MIXER OFF
  //======================================

  pinMode(M_EN, OUTPUT);
  pinMode(M_DIR, OUTPUT);

  digitalWrite(M_EN, HIGH);


  //======================================
  // PUMP DRIVER 1
  //======================================

  pinMode(P1_IN1, OUTPUT);
  pinMode(P1_IN2, OUTPUT);
  pinMode(P1_IN3, OUTPUT);
  pinMode(P1_IN4, OUTPUT);


  //======================================
  // PUMP DRIVER 2
  //======================================

  pinMode(P2_IN1, OUTPUT);
  pinMode(P2_IN2, OUTPUT);
  pinMode(P2_IN3, OUTPUT);
  pinMode(P2_IN4, OUTPUT);


  stopAllPumps();


  //======================================
  // HX711
  //======================================

  scale.begin(DT, SCK);

  Serial.println();
  Serial.println("================================");
  Serial.println(" DESSERT GENIE");
  Serial.println(" VANILLA CAKE - 1 SERVING");
  Serial.println("================================");


  if (!scale.is_ready())
  {
    Serial.println("HX711 NOT READY!");

    while (true)
    {
      delay(1000);
    }
  }


  Serial.println("HX711 READY");


  //======================================
  // TARE
  //======================================

  Serial.println("Put EMPTY bowl on Load Cell.");
  Serial.println("Tare in 5 seconds...");

  delay(5000);

  scale.set_scale();
  scale.tare();

  scale.set_scale(calibration_factor);

  Serial.println("TARE DONE");
  Serial.println("Bowl weight = 0g");


  delay(2000);
}


//========================================
// MAIN RECIPE
//========================================

void loop()
{
  float baseline;


  //======================================
  // 1. FLOUR - 75g
  //======================================

  Serial.println();
  Serial.println("========== FLOUR ==========");
  Serial.println("Target: 75g");

  baseline = getWeight();

  feedByWeight(
    F1_EN,
    F1_STEP,
    FLOUR_TARGET,
    baseline
  );


  delay(3000);


  //======================================
  // 2. SUGAR - 50g
  //======================================

  Serial.println();
  Serial.println("========== SUGAR ==========");
  Serial.println("Target: 50g");

  baseline = getWeight();

  feedByWeight(
    F3_EN,
    F3_STEP,
    SUGAR_TARGET,
    baseline
  );


  delay(3000);


  //======================================
  // 3. MILK
  //======================================

  Serial.println();
  Serial.println("========== MILK ==========");
  Serial.println("Target: approximately 60g");

  baseline = getWeight();

  runMilkPump(baseline);


  delay(3000);


  //======================================
  // 4. OIL
  //======================================

  Serial.println();
  Serial.println("========== OIL ==========");
  Serial.println("Target: approximately 18g");

  baseline = getWeight();

  runOilPump(baseline);


  delay(3000);


  //======================================
  // 5. VANILLA
  //======================================

  Serial.println();
  Serial.println("========== VANILLA ==========");
  Serial.println("Target: approximately 1g");

  baseline = getWeight();

  runVanillaPump(baseline);


  //======================================
  // DONE
  //======================================

  stopAll();

  Serial.println();
  Serial.println("================================");
  Serial.println(" VANILLA CAKE INGREDIENTS DONE!");
  Serial.println("================================");


  while (true)
  {
    delay(1000);
  }
}


//========================================
// FEEDER BY WEIGHT
//========================================

void feedByWeight(
  int enablePin,
  int stepPin,
  float target,
  float baseline
)
{
  digitalWrite(enablePin, LOW);

  while (true)
  {
    float currentWeight = getWeight();
    float addedWeight = currentWeight - baseline;

    if (addedWeight < 0)
      addedWeight = 0;


    Serial.print("Added: ");
    Serial.print(addedWeight, 1);
    Serial.print(" / ");
    Serial.print(target, 1);
    Serial.println(" g");


    if (addedWeight >= target)
    {
      digitalWrite(enablePin, HIGH);

      Serial.println("TARGET REACHED!");
      break;
    }


    // خطوة واحدة
    digitalWrite(stepPin, HIGH);
    delayMicroseconds(STEP_DELAY);

    digitalWrite(stepPin, LOW);
    delayMicroseconds(STEP_DELAY);
  }
}


//========================================
// MILK PUMP
//========================================

void runMilkPump(float baseline)
{
  Serial.println("Milk Pump ON");

  // Pump 1 - Channel A
  digitalWrite(P1_IN1, HIGH);
  digitalWrite(P1_IN2, LOW);


  unsigned long startTime = millis();

  while (true)
  {
    float currentWeight = getWeight();
    float addedWeight = currentWeight - baseline;

    if (addedWeight < 0)
      addedWeight = 0;


    Serial.print("Milk added: ");
    Serial.print(addedWeight, 1);
    Serial.println(" g");


    if (addedWeight >= MILK_TARGET)
      break;


    if (millis() - startTime > MILK_MAX_TIME)
    {
      Serial.println("Milk safety timeout!");
      break;
    }
  }


  digitalWrite(P1_IN1, LOW);
  digitalWrite(P1_IN2, LOW);

  Serial.println("Milk Pump OFF");
}


//========================================
// OIL PUMP
//========================================

void runOilPump(float baseline)
{
  Serial.println("Oil Pump ON");

  // Pump 1 - Channel B
  digitalWrite(P1_IN3, HIGH);
  digitalWrite(P1_IN4, LOW);


  unsigned long startTime = millis();

  while (true)
  {
    float currentWeight = getWeight();
    float addedWeight = currentWeight - baseline;

    if (addedWeight < 0)
      addedWeight = 0;


    Serial.print("Oil added: ");
    Serial.print(addedWeight, 1);
    Serial.println(" g");


    if (addedWeight >= OIL_TARGET)
      break;


    if (millis() - startTime > OIL_MAX_TIME)
    {
      Serial.println("Oil safety timeout!");
      break;
    }
  }


  digitalWrite(P1_IN3, LOW);
  digitalWrite(P1_IN4, LOW);

  Serial.println("Oil Pump OFF");
}


//========================================
// VANILLA PUMP
//========================================

void runVanillaPump(float baseline)
{
  Serial.println("Vanilla Pump ON");

  // Pump 2 - Channel A
  digitalWrite(P2_IN1, HIGH);
  digitalWrite(P2_IN2, LOW);


  unsigned long startTime = millis();

  while (true)
  {
    float currentWeight = getWeight();
    float addedWeight = currentWeight - baseline;

    if (addedWeight < 0)
      addedWeight = 0;


    Serial.print("Vanilla added: ");
    Serial.print(addedWeight, 1);
    Serial.println(" g");


    if (addedWeight >= VANILLA_TARGET)
      break;


    if (millis() - startTime > VANILLA_MAX_TIME)
    {
      Serial.println("Vanilla safety timeout!");
      break;
    }
  }


  digitalWrite(P2_IN1, LOW);
  digitalWrite(P2_IN2, LOW);

  Serial.println("Vanilla Pump OFF");
}


//========================================
// READ WEIGHT
//========================================

float getWeight()
{
  if (!scale.is_ready())
  {
    Serial.println("HX711 NOT READY!");
    return 0;
  }

  float weight = scale.get_units(5);

  if (weight < 0)
    weight = 0;

  return weight;
}


//========================================
// STOP PUMPS
//========================================

void stopAllPumps()
{
  digitalWrite(P1_IN1, LOW);
  digitalWrite(P1_IN2, LOW);
  digitalWrite(P1_IN3, LOW);
  digitalWrite(P1_IN4, LOW);

  digitalWrite(P2_IN1, LOW);
  digitalWrite(P2_IN2, LOW);
  digitalWrite(P2_IN3, LOW);
  digitalWrite(P2_IN4, LOW);
}


//========================================
// STOP EVERYTHING
//========================================

void stopAll()
{
  digitalWrite(F1_EN, HIGH);
  digitalWrite(F3_EN, HIGH);

  digitalWrite(F2_EN, HIGH);
  digitalWrite(F4_EN, HIGH);

  digitalWrite(BELT_EN, HIGH);
  digitalWrite(M_EN, HIGH);

  stopAllPumps();
}