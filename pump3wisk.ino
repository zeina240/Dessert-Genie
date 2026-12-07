//========================================
// TEST PUMP 3 + MIXER (ALL OTHERS FULLY OFF)
// Arduino Mega + L298N
//========================================

//--------------- Mixer (Channel A) ---------------
#define MIXER_IN1 17
#define MIXER_IN2 16
#define MIXER_ENA 20

//--------------- Pump 3 (Channel B) ---------------
#define PUMP3_IN3 15
#define PUMP3_IN4 14
#define PUMP3_ENB 19

//--------------- Pumps 1 & 2 OFF ---------------
#define PUMP1_IN3 12
#define PUMP1_IN4 11
#define PUMP2_IN1 6
#define PUMP2_IN2 7

//--------------- Stepper Mixer OFF ---------------
#define M_EN       10
#define M_STEP_PIN 36
#define M_DIR_PIN  48

//--------------- Feeders OFF ---------------
#define F1_EN_8   8
#define F1_EN_28  28
#define F2_EN_38  38
#define F3_EN_64  64
#define F4_EN_67  67

//--------------- Rail OFF ---------------
#define BELT_EN_7  7
#define BELT_EN_26 26
#define BELT_EN_30 30


void setup()
{
  Serial.begin(9600);

  // 1. قفل السكة والفيدرات
  pinMode(BELT_EN_7,  OUTPUT); digitalWrite(BELT_EN_7,  HIGH);
  pinMode(BELT_EN_26, OUTPUT); digitalWrite(BELT_EN_26, HIGH);
  pinMode(BELT_EN_30, OUTPUT); digitalWrite(BELT_EN_30, HIGH);

  pinMode(F1_EN_8,  OUTPUT); digitalWrite(F1_EN_8,  HIGH);
  pinMode(F1_EN_28, OUTPUT); digitalWrite(F1_EN_28, HIGH);
  pinMode(F2_EN_38, OUTPUT); digitalWrite(F2_EN_38, HIGH);
  pinMode(F3_EN_64, OUTPUT); digitalWrite(F3_EN_64, HIGH);
  pinMode(F4_EN_67, OUTPUT); digitalWrite(F4_EN_67, HIGH);

  // 2. قفل ستيبر الخلاطة
  pinMode(M_EN,       OUTPUT); digitalWrite(M_EN,       HIGH);
  pinMode(M_STEP_PIN, OUTPUT); digitalWrite(M_STEP_PIN, LOW);
  pinMode(M_DIR_PIN,  OUTPUT); digitalWrite(M_DIR_PIN,  LOW);

  // 3. قفل المضختين 1 و 2
  pinMode(PUMP1_IN3, OUTPUT); digitalWrite(PUMP1_IN3, LOW);
  pinMode(PUMP1_IN4, OUTPUT); digitalWrite(PUMP1_IN4, LOW);
  pinMode(PUMP2_IN1, OUTPUT); digitalWrite(PUMP2_IN1, LOW);
  pinMode(PUMP2_IN2, OUTPUT); digitalWrite(PUMP2_IN2, LOW);

  // 4. إعداد الخلاطة والمضخة الثالثة
  pinMode(MIXER_IN1, OUTPUT);
  pinMode(MIXER_IN2, OUTPUT);
  pinMode(PUMP3_IN3, OUTPUT);
  pinMode(PUMP3_IN4, OUTPUT);

  // 5. تفعيل قنوات L298N (ENA/ENB)
  pinMode(MIXER_ENA, OUTPUT); digitalWrite(MIXER_ENA, HIGH);
  pinMode(PUMP3_ENB, OUTPUT); digitalWrite(PUMP3_ENB, HIGH);

  stopAll();

  Serial.println("==========================================");
  Serial.println("TEST: PUMP 3 + MIXER (ALL OTHERS OFF)");
  Serial.println("==========================================");

  delay(1000);
}


void loop()
{
  // 1. تشغيل الخلاطة
  Serial.println("Mixer ON...");
  digitalWrite(MIXER_IN1, HIGH);
  digitalWrite(MIXER_IN2, LOW);
  delay(8000);

  stopAll();
  Serial.println("Mixer OFF.");
  delay(2000);

  // 2. تشغيل المضخة الثالثة
  Serial.println("Pump 3 ON...");
  digitalWrite(PUMP3_IN3, HIGH);
  digitalWrite(PUMP3_IN4, LOW);
  delay(5000);

  stopAll();
  Serial.println("Pump 3 OFF.");
  delay(3000);
}


void stopAll()
{
  digitalWrite(MIXER_IN1, LOW);
  digitalWrite(MIXER_IN2, LOW);

  digitalWrite(PUMP3_IN3, LOW);
  digitalWrite(PUMP3_IN4, LOW);
}