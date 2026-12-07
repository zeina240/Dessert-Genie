//==================================================
// Dessert Genie - Integrated Belt Rail & Feeders
// Arduino Mega 2560 + A4988 Drivers
//==================================================

//--------------- Belt / Rail Axis -----------------
#define BELT_DIR    32
#define BELT_STEP   52
#define BELT_EN     26

//--------------- Feeders & Mixer ------------------
#define F1_DIR      46
#define F1_STEP     30
#define F1_EN       28

#define F2_DIR      42
#define F2_STEP     40
#define F2_EN       38

#define F3_DIR      63   // Pin A9
#define F3_STEP     62   // Pin A8
#define F3_EN       64   // Pin A10

#define F4_DIR      65   // Pin A11
#define F4_STEP     66   // Pin A12
#define F4_EN       67   // Pin A13

#define M_EN        10   // Mixer Enable

//--------------- Rail Movement Settings -----------
const int STEP_DELAY = 1200; 
const float STEPS_PER_CM = 100.0; 

//==================================================
// Helper Functions for Belt
//==================================================
void moveDistance(float distanceCm)
{
  digitalWrite(BELT_EN, LOW);   // تفعيل درايفر السكة
  digitalWrite(BELT_DIR, HIGH); // اتجاه للأمام
  
  long steps = (long)(distanceCm * STEPS_PER_CM);

  for (long i = 0; i < steps; i++)
  {
    digitalWrite(BELT_STEP, HIGH);
    delayMicroseconds(STEP_DELAY);
    digitalWrite(BELT_STEP, LOW);
    delayMicroseconds(STEP_DELAY);
  }
}

void moveBackward(float distanceCm)
{
  digitalWrite(BELT_EN, LOW);   // تفعيل درايفر السكة
  digitalWrite(BELT_DIR, LOW);  // اتجاه للخلف
  
  long steps = (long)(distanceCm * STEPS_PER_CM);

  for (long i = 0; i < steps; i++)
  {
    digitalWrite(BELT_STEP, HIGH);
    delayMicroseconds(STEP_DELAY);
    digitalWrite(BELT_STEP, LOW);
    delayMicroseconds(STEP_DELAY);
  }
}

void pauseStop(int seconds)
{
  digitalWrite(BELT_EN, HIGH); // إيقاف درايفر السكة لتثبيت الوقوف
  delay(seconds * 1000);
}

//==================================================
// Helper Functions for Feeders
//==================================================
void runMotor(int stepPin, long steps)
{
  for (long i = 0; i < steps; i++)
  {
    digitalWrite(stepPin, HIGH);
    delayMicroseconds(1000);
    digitalWrite(stepPin, LOW);
    delayMicroseconds(1000);
  }
}

void feeder2(long steps)
{
  digitalWrite(F2_EN, LOW);  // تفعيل الفيدر 2
  runMotor(F2_STEP, steps);
  digitalWrite(F2_EN, HIGH); // إيقاف الفيدر 2
}

void feeder4(long steps)
{
  digitalWrite(F4_EN, LOW);  // تفعيل الفيدر 4
  runMotor(F4_STEP, steps);
  digitalWrite(F4_EN, HIGH); // إيقاف الفيدر 4
}

//==================================================
// SETUP
//==================================================
void setup()
{
  Serial.begin(9600);

  // إعداد دبابيس السكة
  pinMode(BELT_DIR, OUTPUT);
  pinMode(BELT_STEP, OUTPUT);
  pinMode(BELT_EN, OUTPUT);

  // إعداد دبابيس الفيدرات والخلاطة
  pinMode(F1_STEP, OUTPUT); pinMode(F1_DIR, OUTPUT); pinMode(F1_EN, OUTPUT);
  pinMode(F2_STEP, OUTPUT); pinMode(F2_DIR, OUTPUT); pinMode(F2_EN, OUTPUT);
  pinMode(F3_STEP, OUTPUT); pinMode(F3_DIR, OUTPUT); pinMode(F3_EN, OUTPUT);
  pinMode(F4_STEP, OUTPUT); pinMode(F4_DIR, OUTPUT); pinMode(F4_EN, OUTPUT);
  pinMode(M_EN, OUTPUT);

  // تحديد اتجاه دوران الفيدرات
  digitalWrite(F1_DIR, HIGH);
  digitalWrite(F2_DIR, HIGH);
  digitalWrite(F3_DIR, HIGH);
  digitalWrite(F4_DIR, HIGH);

  // إطفاء جميع الفيدرات والخلاطة في البداية (HIGH = OFF للدرايفر A4988)
  digitalWrite(F1_EN, HIGH);
  digitalWrite(F2_EN, HIGH);
  digitalWrite(F3_EN, HIGH);
  digitalWrite(F4_EN, HIGH);
  digitalWrite(M_EN, HIGH);
  digitalWrite(BELT_EN, HIGH);

  Serial.println("==================================");
  Serial.println("STARTING INTEGRATED RECIPE ROUTE");
  Serial.println("==================================");

  // ----------------------------------------------------
  // 1. التوقف عند نقطة الصفر + تشغيل الفيدر الثاني (Feeder 2)
  // ----------------------------------------------------
  Serial.println("STEP 0: At ZERO -> Running Feeder 2 (3000 steps)...");
  digitalWrite(BELT_EN, HIGH); // التأكد من إيقاف السكة أثناء تفريغ الفيدر
  feeder2(3000);                // تشغيل الفيدر 2 (يستغرق حوالي 6 ثوانٍ)
  pauseStop(1);                // توقف إضافي لمدة ثانية لضمان استقرار المكونات

  // ----------------------------------------------------
  // 2. المشي للأمام للوصول تحت الفيدر 3 و 4 + تشغيل الفيدر الرابع (Feeder 4)
  // ----------------------------------------------------
  Serial.println("STEP 1: Moving to Feeder 3 & 4...");
  moveDistance(7.0);
  
  Serial.println(">>> STOPPED UNDER FEEDER 3 & 4 -> Running Feeder 4 (3000 steps)... <<<");
  digitalWrite(BELT_EN, HIGH); // إيقاف السكة
  feeder4(3000);                // تشغيل الفيدر 4
  pauseStop(1);                // توقف إضافي لمدة ثانية

  // ----------------------------------------------------
  // 3. المشي للوصول عند الخلاطة (Mixer)
  // ----------------------------------------------------
  Serial.println("STEP 2: Moving forward to Mixer...");
  moveDistance(6.0);
  Serial.println(">>> STOPPED AT MIXER for 3s <<<");
  pauseStop(3);

  // ----------------------------------------------------
  // 4. المشي للوصول للمضخات (Pumps)
  // ----------------------------------------------------
  Serial.println("STEP 3: Moving forward to Pumps...");
  moveDistance(13.0);
  Serial.println(">>> STOPPED AT PUMPS for 3s <<<");
  pauseStop(3);

  // ----------------------------------------------------
  // 5. الرجوع للخلف إلى الخلاطة
  // ----------------------------------------------------
  Serial.println("STEP 4: Returning BACKWARD to Mixer...");
  moveBackward(13.0);
  Serial.println(">>> RETURNED & STOPPED AT MIXER for 3s <<<");
  pauseStop(3);

  // ----------------------------------------------------
  // 6. الرجوع للخلف للمرحلة النهائبة
  // ----------------------------------------------------
  Serial.println("STEP 5: Returning BACKWARD to the final stage...");
  moveBackward(10.0);
  Serial.println(">>> RETURNED & STOPPED AT final stage for 3s <<<");
  pauseStop(3);

  Serial.println("==================================");
  Serial.println("INTEGRATED ROUTE COMPLETED!");
  Serial.println("==================================");
}

void loop()
{
  // يتوقف تماماً بعد انتهاء الدورة
}