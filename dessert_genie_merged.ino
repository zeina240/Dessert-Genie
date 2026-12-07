//========================================
// Dessert Genie - Merged Route (Rail + Feeders + Mixer Z/Rotary + Pumps)
// Arduino Mega 2560 + A4988 Drivers + L298N (with ENA/ENB)
//========================================

//--------------- Rail / Z Axis -----------
#define BELT_DIR   32
#define BELT_STEP  52
#define BELT_EN    26

//--------------- Feeder 1 ---------------
#define F1_DIR   46
#define F1_STEP  30
#define F1_EN    28

//--------------- Feeder 2 ---------------
#define F2_DIR   42
#define F2_STEP  40
#define F2_EN    38

//--------------- Feeder 3 ---------------
#define F3_DIR   63
#define F3_STEP  62
#define F3_EN    64

//--------------- Feeder 4 ---------------
#define F4_DIR   65
#define F4_STEP  66
#define F4_EN    67

//--------------- Mixer Z Axis (Stepper) ---------------
#define M_EN     10     // Z driver Enable (A4988)
#define Z_STEP   36
#define Z_DIR    48

//--------------- Mixer DC motor (Rotary - L298N Channel A) ---------------
#define MIXER_IN1 17
#define MIXER_IN2 16
#define MIXER_ENA 20   // NEW - enable لقناة A (الخلاطة)

//--------------- Pump 1 (L298N Channel B) ---------------
#define PUMP1_IN3 12
#define PUMP1_IN4 11
#define PUMP1_ENB 18   // NEW - enable لقناة B (المضخة 1)

//--------------- Pump 2 (L298N Channel A) ---------------
#define PUMP2_IN1 6
#define PUMP2_IN2 7
#define PUMP2_ENA 21   // NEW - enable لقناة A (المضخة 2)

//--------------- Pump 3 (L298N Channel B) ---------------
#define PUMP3_IN3 15
#define PUMP3_IN4 14
#define PUMP3_ENB 19   // NEW - enable لقناة B (المضخة 3)

//--------------- Movement Settings ------
const int   RAIL_STEP_DELAY   = 1200;   // سرعة السكة (us)
const float STEPS_PER_CM      = 100.0;
const int   FEEDER_STEP_DELAY = 1000;   // سرعة الفيدرات (us)
const unsigned long STOP_DURATION_MS = 3000; // مدة الوقوف/التشغيل عند كل محطة

//--------------- Pump timing ---------------
const unsigned long PUMP_RUN_MS  = 5000; // مدة ضخ كل مضخة
const unsigned long PUMP_GAP_MS  = 1000; // فاصل قصير بين مضخة ومضخة

//--------------- Mixer Z + Rotary Settings ---------------
const int Z_DOWN_STEPS    = 430;   // عدد ستبس النزول
const int Z_UP_STEPS      = 480;   // عدد ستبس الطلوع
const int Z_STEP_DELAY    = 3000;  // سرعة محور Z (us)
const unsigned long MIX_TIME = 8000; // مدة دوران الخلاطة (رجّة الميكس)


//========================================
// حركة السكة للأمام
//========================================
void moveDistance(float distanceCm)
{
  digitalWrite(BELT_EN, LOW);   // تفعيل درايفر السكة
  digitalWrite(BELT_DIR, HIGH); // اتجاه للأمام

  long steps = (long)(distanceCm * STEPS_PER_CM);
  for (long i = 0; i < steps; i++)
  {
    digitalWrite(BELT_STEP, HIGH);
    delayMicroseconds(RAIL_STEP_DELAY);
    digitalWrite(BELT_STEP, LOW);
    delayMicroseconds(RAIL_STEP_DELAY);
  }
}

//========================================
// حركة السكة للخلف
//========================================
void moveBackward(float distanceCm)
{
  digitalWrite(BELT_EN, LOW);   // تفعيل درايفر السكة
  digitalWrite(BELT_DIR, LOW);  // اتجاه للخلف

  long steps = (long)(distanceCm * STEPS_PER_CM);
  for (long i = 0; i < steps; i++)
  {
    digitalWrite(BELT_STEP, HIGH);
    delayMicroseconds(RAIL_STEP_DELAY);
    digitalWrite(BELT_STEP, LOW);
    delayMicroseconds(RAIL_STEP_DELAY);
  }
}

//========================================
// إيقاف السكة صراحة (بدون تأخير) - تستخدم قبل تشغيل فيدر/خلاطة/مضخة
//========================================
void railStop()
{
  digitalWrite(BELT_EN, HIGH); // إيقاف درايفر السكة صراحة لتثبيت الوقوف
}

//========================================
// تشغيل فيدر معيّن لمدة زمنية محددة (بالمللي ثانية)
//========================================
void runFeederForMillis(int stepPin, int enPin, unsigned long durationMs)
{
  digitalWrite(enPin, LOW); // تفعيل درايفر الفيدر

  unsigned long startTime = millis();
  while (millis() - startTime < durationMs)
  {
    digitalWrite(stepPin, HIGH);
    delayMicroseconds(FEEDER_STEP_DELAY);
    digitalWrite(stepPin, LOW);
    delayMicroseconds(FEEDER_STEP_DELAY);
  }

  digitalWrite(enPin, HIGH); // إيقاف درايفر الفيدر
}

//========================================
// وقوف عادي بدون تشغيل أي شي
//========================================
void pauseStop(unsigned long ms)
{
  railStop();
  delay(ms);
}

//========================================
// تشغيل مضخة واحدة لمدة زمنية محددة، ثم كبح فوري + سحبة عكسية بسيطة (Anti-Drip)
//========================================
void runPump(int in3, int in4, unsigned long durationMs)
{
  // 1. تشغيل للأمام
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  delay(durationMs);

  // 2. كبح فوري (Brake) بدل الإيقاف الحر (Coast)
  digitalWrite(in3, HIGH);
  digitalWrite(in4, HIGH);
  delay(100);   // مدة كبح قصيرة

  // 3. سحبة عكسية بسيطة جداً لسحب المي المتبقي بالخرطوم للخلف (Anti-Drip)
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  delay(150);   // عدّلها حسب طول خرطومك (150-300ms عادة كافي)

  // 4. إيقاف نهائي (كبح)
  digitalWrite(in3, HIGH);
  digitalWrite(in4, HIGH);
  delay(50);

  // 5. تحرير الموتور تماماً (اختياري - إذا ما بدك تسخين زيادة)
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}

//========================================
// MOVE Z (محور نزول/طلوع الخلاطة)
//========================================
void moveZ(int steps)
{
  for (int i = 0; i < steps; i++)
  {
    digitalWrite(Z_STEP, HIGH);
    delayMicroseconds(Z_STEP_DELAY);
    digitalWrite(Z_STEP, LOW);
    delayMicroseconds(Z_STEP_DELAY);
  }
}

//========================================
// دورة الخلاطة الكاملة: نزول -> دوران -> طلوع
// تُستدعى مرتين: مرة بعد الفيدرات، ومرة بعد المضخات
//========================================
void mixerCycle()
{
  railStop(); // تأكيد وقوف السكة قبل أي حركة بالخلاطة

  //--------------------------
  // 1. نزول محور Z
  //--------------------------
  Serial.println(">>> MIXER: Z DOWN...");
  digitalWrite(Z_DIR, HIGH);    // اتجاه نزول
  delay(100);                   // تثبيت الاتجاه
  moveZ(Z_DOWN_STEPS);
  delay(1000);                  // تثبيت تحت

  //--------------------------
  // 2. تشغيل الخلاطة الدوارة
  //--------------------------
  Serial.println(">>> MIXER: ROTARY ON...");
  digitalWrite(MIXER_IN1, HIGH);
  digitalWrite(MIXER_IN2, LOW);
  delay(MIX_TIME);

  Serial.println(">>> MIXER: ROTARY OFF...");
  digitalWrite(MIXER_IN1, LOW);
  digitalWrite(MIXER_IN2, LOW);
  delay(1000);

  //--------------------------
  // 3. طلوع محور Z
  //--------------------------
  Serial.println(">>> MIXER: Z UP...");
  digitalWrite(Z_DIR, LOW);     // اتجاه طلوع
  delay(100);                   // تثبيت الاتجاه
  moveZ(Z_UP_STEPS);
  delay(500);

  Serial.println(">>> MIXER CYCLE DONE <<<");
}

void setup()
{
  Serial.begin(9600);

  // إعداد بنات السكة
  pinMode(BELT_DIR, OUTPUT);
  pinMode(BELT_STEP, OUTPUT);
  pinMode(BELT_EN, OUTPUT);

  // إعداد بنات الفيدرات
  pinMode(F1_DIR, OUTPUT);  pinMode(F1_STEP, OUTPUT);  pinMode(F1_EN, OUTPUT);
  pinMode(F2_DIR, OUTPUT);  pinMode(F2_STEP, OUTPUT);  pinMode(F2_EN, OUTPUT);
  pinMode(F3_DIR, OUTPUT);  pinMode(F3_STEP, OUTPUT);  pinMode(F3_EN, OUTPUT);
  pinMode(F4_DIR, OUTPUT);  pinMode(F4_STEP, OUTPUT);  pinMode(F4_EN, OUTPUT);

  // إعداد محور Z تبع الخلاطة
  pinMode(M_EN, OUTPUT);
  pinMode(Z_STEP, OUTPUT);
  pinMode(Z_DIR, OUTPUT);
  digitalWrite(Z_STEP, LOW);
  digitalWrite(M_EN, LOW);

  // إعداد بنات المضخات الثلاث والخلاطة الدوارة
  pinMode(PUMP1_IN3, OUTPUT); pinMode(PUMP1_IN4, OUTPUT);
  pinMode(PUMP2_IN1, OUTPUT); pinMode(PUMP2_IN2, OUTPUT);
  pinMode(PUMP3_IN3, OUTPUT); pinMode(PUMP3_IN4, OUTPUT);
  pinMode(MIXER_IN1, OUTPUT); pinMode(MIXER_IN2, OUTPUT);

  // تفعيل قنوات L298N (ENA/ENB) - NEW
  // ملاحظة: البنات 18/19/20/21 مش PWM على المیغا، فهيي تشغيل/إطفاء كامل بس (بدون تحكم سرعة)
  pinMode(PUMP1_ENB, OUTPUT); digitalWrite(PUMP1_ENB, HIGH); // تفعيل قناة B (Pump 1)
  pinMode(PUMP2_ENA, OUTPUT); digitalWrite(PUMP2_ENA, HIGH); // تفعيل قناة A (Pump 2)
  pinMode(PUMP3_ENB, OUTPUT); digitalWrite(PUMP3_ENB, HIGH); // تفعيل قناة B (Pump 3)
  pinMode(MIXER_ENA, OUTPUT); digitalWrite(MIXER_ENA, HIGH); // تفعيل قناة A (Mixer)

  // اتجاه الفيدرات (ثابت طول الوقت)
  digitalWrite(F1_DIR, HIGH);
  digitalWrite(F2_DIR, HIGH);
  digitalWrite(F3_DIR, HIGH);
  digitalWrite(F4_DIR, HIGH);

  // إطفاء كل شيء بالبداية
  digitalWrite(BELT_EN, HIGH);
  digitalWrite(F1_EN, HIGH);
  digitalWrite(F2_EN, HIGH);
  digitalWrite(F3_EN, HIGH);
  digitalWrite(F4_EN, HIGH);

  // إطفاء المضخات والخلاطة الدوارة بالبداية
  digitalWrite(PUMP1_IN3, LOW); digitalWrite(PUMP1_IN4, LOW);
  digitalWrite(PUMP2_IN1, LOW); digitalWrite(PUMP2_IN2, LOW);
  digitalWrite(PUMP3_IN3, LOW); digitalWrite(PUMP3_IN4, LOW);
  digitalWrite(MIXER_IN1, LOW); digitalWrite(MIXER_IN2, LOW);

  Serial.println("==================================");
  Serial.println("STARTING MERGED RECIPE ROUTE");
  Serial.println("==================================");

  // ----------------------------------------------------
  // 1. السكة عند نقطة الصفر (تحت الفيدر 1 والفيدر 2)
  // ----------------------------------------------------
  Serial.println("STEP 0: At ZERO (Under Feeder 1 & 2) -> Running Feeder 2...");
  railStop();
  runFeederForMillis(F2_STEP, F2_EN, STOP_DURATION_MS);
  Serial.println(">>> Feeder 2 done <<<");

  // ----------------------------------------------------
  // 2. تمشي السكة للأمام تحت الفيدر 3 والفيدر 4
  // ----------------------------------------------------
  Serial.println("STEP 1: Moving 7 cm forward (To Feeder 3 & 4)...");
  moveDistance(7.0);
  railStop();
  Serial.println(">>> STOPPED UNDER FEEDER 3 & 4 -> Running Feeder 4...");
  runFeederForMillis(F4_STEP, F4_EN, STOP_DURATION_MS);
  Serial.println(">>> Feeder 4 done <<<");

  // ----------------------------------------------------
  // 3. تمشي السكة للأمام للخلاطة -> تنزل، تلف، وتطلع
  // ----------------------------------------------------
  Serial.println("STEP 2: Moving 6 cm more forward (To Mixer)...");
  moveDistance(6.0);
  Serial.println(">>> AT MIXER -> Running Mixer Cycle (Down -> Rotate -> Up)...");
  mixerCycle();

  // ----------------------------------------------------
  // 4. تمشي السكة للأمام للمضخات، وتشغيل المضخات الثلاث بالتتابع
  // ----------------------------------------------------
  Serial.println("STEP 3: Moving 13 cm more forward (To Pumps)...");
  moveDistance(13.0);
  railStop();

  Serial.println(">>> Pump 1 ON...");
  runPump(PUMP1_IN3, PUMP1_IN4, PUMP_RUN_MS);
  Serial.println(">>> Pump 1 OFF.");
  delay(PUMP_GAP_MS);

  Serial.println(">>> Pump 2 ON...");
  runPump(PUMP2_IN1, PUMP2_IN2, PUMP_RUN_MS);
  Serial.println(">>> Pump 2 OFF.");
  delay(PUMP_GAP_MS);

  Serial.println(">>> Pump 3 ON...");
  runPump(PUMP3_IN3, PUMP3_IN4, PUMP_RUN_MS);
  Serial.println(">>> Pump 3 OFF.");

  // ----------------------------------------------------
  // 5. رجوع السكة للخلاطة -> نفس دورة النزول/اللف/الطلوع
  // ----------------------------------------------------
  Serial.println("STEP 4: Returning BACKWARD to Mixer...");
  moveBackward(13.0);
  Serial.println(">>> AT MIXER -> Running Mixer Cycle (Down -> Rotate -> Up)...");
  mixerCycle();

  Serial.println("STEP 5: Returning BACKWARD to the final stage...");
  moveBackward(10.0);
  Serial.println(">>> RETURNED & STOPPED AT the final stage for 3s <<<");
  pauseStop(STOP_DURATION_MS);

  Serial.println("==================================");
  Serial.println("MERGED ROUTE COMPLETED SUCCESSFULLY!");
  Serial.println("==================================");
}

void loop()
{
  // متوقف تماماً بعد الانتهاء (لا يعيد الروت مرة ثانية)
}
