//========================================
// FEEDER 3 TEST
// Arduino Mega 2560 + A4988
//========================================

//--------------- Feeder 3 ---------------
#define F3_DIR   63    // A9
#define F3_STEP  62    // A8
#define F3_EN    64    // A10


//--------------- Other Drivers OFF ---------------
#define Z_EN_2   7
#define F1_EN    8
#define F2_EN    38
#define F4_EN    67    // A13
#define M_EN     10


void setup()
{
  // 1. تهيئة الفيدر الثالث
  pinMode(F3_DIR, OUTPUT);
  pinMode(F3_STEP, OUTPUT);
  pinMode(F3_EN, OUTPUT);

  // 2. تهيئة بقية المحركات وإيقافها
  pinMode(Z_EN_2, OUTPUT);
  pinMode(F1_EN, OUTPUT);
  pinMode(F2_EN, OUTPUT);
  pinMode(F4_EN, OUTPUT);
  pinMode(M_EN, OUTPUT);

  digitalWrite(Z_EN_2, HIGH);
  digitalWrite(F1_EN, HIGH);
  digitalWrite(F2_EN, HIGH);
  digitalWrite(F4_EN, HIGH);
  digitalWrite(M_EN, HIGH);

  // 3. تفعيل الفيدر الثالث فقط
  digitalWrite(F3_EN, LOW);

  // اتجاه F3
  digitalWrite(F3_DIR, HIGH);

  // STEP يبدأ LOW
  digitalWrite(F3_STEP, LOW);
}


void loop()
{
  // تشغيل الفيدر الثالث فقط
  digitalWrite(F3_STEP, HIGH);
  delayMicroseconds(2000);

  digitalWrite(F3_STEP, LOW);
  delayMicroseconds(2000);
}