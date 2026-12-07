//==================================================
// DESSERT GENIE - MIXER COMPLETE TEST
// Arduino Mega 2560
//
// Sequence:
// 1. Mixer Z DOWN
// 2. Rotary Mixer ON
// 3. Rotary Mixer OFF
// 4. Mixer Z UP
// 5. Stay UP
//
// Feeders + Rail + Pumps = OFF
//==================================================


//==================================================
// MIXER Z AXIS - A4988
//==================================================

#define Z_STEP  36
#define Z_DIR   48
#define Z_EN    10


//==================================================
// ROTARY MIXER - L298N Channel A
//==================================================

#define MIXER_IN1  17
#define MIXER_IN2  16


//==================================================
// FEEDERS - OFF
//==================================================

#define F1_EN  28
#define F2_EN  38
#define F3_EN  64
#define F4_EN  67


//==================================================
// RAIL - OFF
//==================================================

#define BELT_EN 26


//==================================================
// PUMPS - OFF
//==================================================

// Pump 1
#define P1_IN1 17
#define P1_IN2 16
#define P1_IN3 15
#define P1_IN4 14

// Pump 2
#define P2_IN1 6
#define P2_IN2 13
#define P2_IN3 12
#define P2_IN4 11


//==================================================
// SETTINGS
//==================================================

// النزول أقصر حتى يظل في مسافة عن الصحن
const int Z_DOWN_STEPS = 430;

// الطلوع كامل مثل ما كان
const int Z_UP_STEPS = 480;

// سرعة Z
const int Z_STEP_DELAY = 3000;

// مدة دوران الخلاطة
const unsigned long MIX_TIME = 8000;


//==================================================
// SETUP
//==================================================

void setup()
{
  Serial.begin(9600);


  //================================================
  // Z MIXER
  //================================================

  pinMode(Z_STEP, OUTPUT);
  pinMode(Z_DIR, OUTPUT);
  pinMode(Z_EN, OUTPUT);

  digitalWrite(Z_STEP, LOW);


  //================================================
  // FEEDERS OFF
  //================================================

  pinMode(F1_EN, OUTPUT);
  pinMode(F2_EN, OUTPUT);
  pinMode(F3_EN, OUTPUT);
  pinMode(F4_EN, OUTPUT);

  digitalWrite(F1_EN, HIGH);
  digitalWrite(F2_EN, HIGH);
  digitalWrite(F3_EN, HIGH);
  digitalWrite(F4_EN, HIGH);


  //================================================
  // RAIL OFF
  //================================================

  pinMode(BELT_EN, OUTPUT);
  digitalWrite(BELT_EN, HIGH);


  //================================================
  // PUMPS OFF
  //================================================

  pinMode(P1_IN1, OUTPUT);
  pinMode(P1_IN2, OUTPUT);
  pinMode(P1_IN3, OUTPUT);
  pinMode(P1_IN4, OUTPUT);

  pinMode(P2_IN1, OUTPUT);
  pinMode(P2_IN2, OUTPUT);
  pinMode(P2_IN3, OUTPUT);
  pinMode(P2_IN4, OUTPUT);

  digitalWrite(P1_IN1, LOW);
  digitalWrite(P1_IN2, LOW);
  digitalWrite(P1_IN3, LOW);
  digitalWrite(P1_IN4, LOW);

  digitalWrite(P2_IN1, LOW);
  digitalWrite(P2_IN2, LOW);
  digitalWrite(P2_IN3, LOW);
  digitalWrite(P2_IN4, LOW);


  //================================================
  // ROTARY MIXER
  //================================================

  pinMode(MIXER_IN1, OUTPUT);
  pinMode(MIXER_IN2, OUTPUT);

  digitalWrite(MIXER_IN1, LOW);
  digitalWrite(MIXER_IN2, LOW);


  //================================================
  // Z DRIVER ON
  //================================================

  digitalWrite(Z_EN, LOW);


  Serial.println("==============================");
  Serial.println("MIXER COMPLETE TEST");
  Serial.println("Feeders OFF");
  Serial.println("Rail OFF");
  Serial.println("Pumps OFF");
  Serial.println("Z Mixer READY");
  Serial.println("==============================");

  delay(2000);
}


//==================================================
// LOOP
//==================================================

void loop()
{

  //================================================
  // 1. LOWER MIXER
  //================================================

  Serial.println("MIXER Z DOWN");

  digitalWrite(Z_DIR, HIGH);

  // تثبيت الاتجاه
  delay(100);

  moveZ(Z_DOWN_STEPS);

  // تثبيت تحت
  delay(1000);


  //================================================
  // 2. ROTATE MIXER
  //================================================

  Serial.println("ROTARY MIXER ON");

  digitalWrite(MIXER_IN1, HIGH);
  digitalWrite(MIXER_IN2, LOW);

  delay(MIX_TIME);


  //================================================
  // 3. STOP ROTARY MIXER
  //================================================

  Serial.println("ROTARY MIXER OFF");

  digitalWrite(MIXER_IN1, LOW);
  digitalWrite(MIXER_IN2, LOW);

  delay(1000);


  //================================================
  // 4. RAISE MIXER
  //================================================

  Serial.println("MIXER Z UP");

  digitalWrite(Z_DIR, LOW);

  // تثبيت الاتجاه
  delay(100);

  moveZ(Z_UP_STEPS);


  //================================================
  // 5. STAY UP
  //================================================

  Serial.println("MIXER UP - DONE");

  // يظل فوق
  while (true)
  {
    delay(1000);
  }
}


//==================================================
// MOVE Z
//==================================================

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