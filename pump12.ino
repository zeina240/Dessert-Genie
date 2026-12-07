//========================================
// TEST PUMP 1 & PUMP 2 (ALL OTHERS FULLY OFF)
// Each pump runs alone, one after the other
// Arduino Mega + L298N
//========================================

//--------------- Pump 1 (Channel B) ---------------
#define PUMP1_IN3 12
#define PUMP1_IN4 11
#define PUMP1_ENB 18   // NEW - enable لقناة B (المضخة 1)

//--------------- Pump 2 (Channel A) ---------------
#define PUMP2_IN1 6
#define PUMP2_IN2 7
#define PUMP2_ENA 21   // NEW - enable لقناة A (المضخة 2)

//--------------- Pump 3 OFF ---------------
#define PUMP3_IN3 15
#define PUMP3_IN4 14

//--------------- Mixer OFF ---------------
#define M_EN       10
#define M_STEP_PIN 36
#define M_DIR_PIN  48
#define MIXER_IN1  17
#define MIXER_IN2  16

//--------------- Feeders OFF ---------------
#define F1_EN_8   8
#define F1_EN_28  28
#define F2_EN_38  38
#define F3_EN_64  64
#define F4_EN_67  67

//--------------- Rail OFF ---------------

#define BELT_EN_26 26
#define BELT_EN_30 30


void setup()
{
  Serial.begin(9600);

  // 1. قفل السكة والفيدرات
  pinMode(BELT_EN_26, OUTPUT); digitalWrite(BELT_EN_26, HIGH);
  pinMode(BELT_EN_30, OUTPUT); digitalWrite(BELT_EN_30, HIGH);

  pinMode(F1_EN_8,  OUTPUT); digitalWrite(F1_EN_8,  HIGH);
  pinMode(F1_EN_28, OUTPUT); digitalWrite(F1_EN_28, HIGH);
  pinMode(F2_EN_38, OUTPUT); digitalWrite(F2_EN_38, HIGH);
  pinMode(F3_EN_64, OUTPUT); digitalWrite(F3_EN_64, HIGH);
  pinMode(F4_EN_67, OUTPUT); digitalWrite(F4_EN_67, HIGH);

  // 2. قفل الخلاطة
  pinMode(M_EN,       OUTPUT); digitalWrite(M_EN,       HIGH);
  pinMode(M_STEP_PIN, OUTPUT); digitalWrite(M_STEP_PIN, LOW);
  pinMode(M_DIR_PIN,  OUTPUT); digitalWrite(M_DIR_PIN,  LOW);
  pinMode(MIXER_IN1,  OUTPUT); digitalWrite(MIXER_IN1,  LOW);
  pinMode(MIXER_IN2,  OUTPUT); digitalWrite(MIXER_IN2,  LOW);

  // 3. قفل المضخة الثالثة
  pinMode(PUMP3_IN3, OUTPUT); digitalWrite(PUMP3_IN3, LOW);
  pinMode(PUMP3_IN4, OUTPUT); digitalWrite(PUMP3_IN4, LOW);

  // 4. إعداد المضختين الأولى والثانية
  pinMode(PUMP1_IN3, OUTPUT);
  pinMode(PUMP1_IN4, OUTPUT);
  pinMode(PUMP2_IN1, OUTPUT);
  pinMode(PUMP2_IN2, OUTPUT);

  // 5. إعداد وتفعيل ENA/ENB - NEW
  //    ملاحظة: البنات 18 و21 مش PWM على المیغا، فهيي تشغيل/إطفاء كامل بس (مش تحكم بالسرعة)
  pinMode(PUMP1_ENB, OUTPUT); digitalWrite(PUMP1_ENB, HIGH); // تفعيل قناة B دائماً
  pinMode(PUMP2_ENA, OUTPUT); digitalWrite(PUMP2_ENA, HIGH); // تفعيل قناة A دائماً

  stopAll();

  Serial.println("==========================================");
  Serial.println("TEST: PUMP 1 & PUMP 2 (ALL OTHERS OFF)");
  Serial.println("==========================================");

  delay(1000);
}


void loop()
{
  //=========================
  // Pump 1 لحالها
  //=========================
  Serial.println(">>> Pump 1 ON (Pump 2 OFF) <<<");
  digitalWrite(PUMP1_IN3, HIGH);
  digitalWrite(PUMP1_IN4, LOW);
  delay(5000);

  stopAll();
  Serial.println("Pump 1 OFF.");
  delay(2000);


  //=========================
  // Pump 2 لحالها
  //=========================
  Serial.println(">>> Pump 2 ON (Pump 1 OFF) <<<");
  digitalWrite(PUMP2_IN1, HIGH);
  digitalWrite(PUMP2_IN2, LOW);
  delay(5000);

  stopAll();
  Serial.println("Pump 2 OFF.");
  delay(3000);
}


void stopAll()
{
  digitalWrite(PUMP1_IN3, LOW);
  digitalWrite(PUMP1_IN4, LOW);

  digitalWrite(PUMP2_IN1, LOW);
  digitalWrite(PUMP2_IN2, LOW);
}