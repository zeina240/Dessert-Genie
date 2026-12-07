//========================================
// DESSERT GENIE - FEEDER 3 ONLY TEST
// Arduino Mega 2560 + A4988
//========================================

//--------------- Feeder 3 ---------------
#define F3_DIR   63
#define F3_STEP  62
#define F3_EN    64

//--------------- Other Feeders OFF ---------------
#define F1_EN    28
#define F2_EN    38
#define F4_EN    67

//--------------- Rail OFF ---------------
#define BELT_EN  26

//--------------- Mixer OFF ---------------
#define M_EN     10


//========================================
// SETUP
//========================================

void setup()
{
  Serial.begin(9600);

  // F3
  pinMode(F3_DIR, OUTPUT);
  pinMode(F3_STEP, OUTPUT);
  pinMode(F3_EN, OUTPUT);

  // باقي الفيدرات
  pinMode(F1_EN, OUTPUT);
  pinMode(F2_EN, OUTPUT);
  pinMode(F4_EN, OUTPUT);

  // السكة والخلاطة
  pinMode(BELT_EN, OUTPUT);
  pinMode(M_EN, OUTPUT);


  //========================================
  // OFF EVERYTHING ELSE
  //========================================

  digitalWrite(F1_EN, HIGH);
  digitalWrite(F2_EN, HIGH);
  digitalWrite(F4_EN, HIGH);

  // Rail OFF
  digitalWrite(BELT_EN, HIGH);

  // Mixer OFF
  digitalWrite(M_EN, HIGH);


  //========================================
  // F3 ONLY ON
  //========================================

  digitalWrite(F3_STEP, LOW);
  digitalWrite(F3_DIR, HIGH);

  // A4988 EN:
  // LOW = ON
  digitalWrite(F3_EN, LOW);


  Serial.println("==============================");
  Serial.println("F3 ONLY");
  Serial.println("F1 OFF");
  Serial.println("F2 OFF");
  Serial.println("F3 ON");
  Serial.println("F4 OFF");
  Serial.println("RAIL OFF");
  Serial.println("MIXER OFF");
  Serial.println("==============================");

  delay(2000);
}


//========================================
// LOOP
//========================================

void loop()
{
  // F3 فقط
  for (int i = 0; i < 200; i++)
  {
    digitalWrite(F3_STEP, HIGH);
    delayMicroseconds(10000);

    digitalWrite(F3_STEP, LOW);
    delayMicroseconds(10000);
  }

  delay(3000);
}