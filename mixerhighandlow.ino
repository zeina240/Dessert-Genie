//========================================
// DESSERT GENIE - MIXER SAFE STEP TEST
// Arduino Mega 2560 + A4988
//========================================

#define Z_STEP  36
#define Z_DIR   48
#define Z_EN    10

// Feeders OFF
#define F1_EN   28
#define F2_EN   38
#define F3_EN   64
#define F4_EN   67

// Rail OFF
#define BELT_EN 26

// Pumps OFF
#define P1_IN1 17
#define P1_IN2 16
#define P1_IN3 15
#define P1_IN4 14

#define P2_IN1 6
#define P2_IN2 13
#define P2_IN3 12
#define P2_IN4 11


//========================================
// SETTINGS
//========================================

const int Z_DOWN_STEPS = 430;  // النزول: أقصر حتى لا يصل للصحن
const int Z_UP_STEPS   = 480;  // الطلوع: نفس القيمة السابقة

const int STEP_DELAY = 3000;


//========================================
// SETUP
//========================================

void setup()
{
  Serial.begin(9600);

  //======================================
  // Mixer
  //======================================

  pinMode(Z_STEP, OUTPUT);
  pinMode(Z_DIR, OUTPUT);
  pinMode(Z_EN, OUTPUT);

  digitalWrite(Z_STEP, LOW);


  //======================================
  // Feeders OFF
  //======================================

  pinMode(F1_EN, OUTPUT);
  pinMode(F2_EN, OUTPUT);
  pinMode(F3_EN, OUTPUT);
  pinMode(F4_EN, OUTPUT);

  digitalWrite(F1_EN, HIGH);
  digitalWrite(F2_EN, HIGH);
  digitalWrite(F3_EN, HIGH);
  digitalWrite(F4_EN, HIGH);


  //======================================
  // Rail OFF
  //======================================

  pinMode(BELT_EN, OUTPUT);
  digitalWrite(BELT_EN, HIGH);


  //======================================
  // Pumps
  //======================================

  pinMode(P1_IN1, OUTPUT);
  pinMode(P1_IN2, OUTPUT);
  pinMode(P1_IN3, OUTPUT);
  pinMode(P1_IN4, OUTPUT);

  pinMode(P2_IN1, OUTPUT);
  pinMode(P2_IN2, OUTPUT);
  pinMode(P2_IN3, OUTPUT);
  pinMode(P2_IN4, OUTPUT);

  // Pumps OFF
  digitalWrite(P1_IN1, LOW);
  digitalWrite(P1_IN2, LOW);
  digitalWrite(P1_IN3, LOW);
  digitalWrite(P1_IN4, LOW);

  digitalWrite(P2_IN1, LOW);
  digitalWrite(P2_IN2, LOW);
  digitalWrite(P2_IN3, LOW);
  digitalWrite(P2_IN4, LOW);


  //======================================
  // Mixer ON
  //======================================

  digitalWrite(Z_EN, LOW);

  delay(1000);

  Serial.println("MIXER TEST READY");
}


//========================================
// LOOP
//========================================

void loop()
{
  //======================================
  // DOWN
  //======================================

  Serial.println("DOWN");

  digitalWrite(Z_DIR, HIGH);

  // تثبيت الاتجاه
  delay(100);

  // نزول أقصر
  moveZ(Z_DOWN_STEPS);

  // تثبيت تحت
  delay(3000);


  //======================================
  // UP
  //======================================

  Serial.println("UP");

  digitalWrite(Z_DIR, LOW);

  // تثبيت الاتجاه
  delay(100);

  // الطلوع كما كان
  moveZ(Z_UP_STEPS);

  // تثبيت فوق
  delay(5000);
}


//========================================
// MOVE Z SLOWLY
//========================================

void moveZ(int steps)
{
  for (int i = 0; i < steps; i++)
  {
    digitalWrite(Z_STEP, HIGH);
    delayMicroseconds(STEP_DELAY);

    digitalWrite(Z_STEP, LOW);
    delayMicroseconds(STEP_DELAY);
  }
}