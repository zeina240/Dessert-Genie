//====================================
// Vanilla Cake Recipe - 3 Pumps
// Arduino Mega + L298N
//====================================


//========== Driver 1 ==========

// Oil Pump (Channel B)
#define OIL_IN3 12
#define OIL_IN4 11


// Milk Pump (Channel A)
#define MILK_IN1 6
#define MILK_IN2 13



//========== Driver 2 ==========

// Vanilla Pump (Channel B)
#define VANILLA_IN3 15
#define VANILLA_IN4 14



void setup()
{
  pinMode(OIL_IN3, OUTPUT);
  pinMode(OIL_IN4, OUTPUT);

  pinMode(MILK_IN1, OUTPUT);
  pinMode(MILK_IN2, OUTPUT);

  pinMode(VANILLA_IN3, OUTPUT);
  pinMode(VANILLA_IN4, OUTPUT);


  stopAll();

  delay(1000);
}



void loop()
{

  //=========================
  // Oil Pump
  //=========================

  digitalWrite(OIL_IN3, HIGH);
  digitalWrite(OIL_IN4, LOW);

  delay(5000);

  stopOil();

  delay(1000);



  //=========================
  // Milk Pump
  //=========================

  digitalWrite(MILK_IN1, HIGH);
  digitalWrite(MILK_IN2, LOW);

  delay(5000);

  stopMilk();

  delay(1000);



  //=========================
  // Vanilla Pump
  //=========================

  digitalWrite(VANILLA_IN3, HIGH);
  digitalWrite(VANILLA_IN4, LOW);

  delay(2000);

  stopVanilla();


  delay(5000);
}



//=========================
// Stop Functions
//=========================

void stopOil()
{
  digitalWrite(OIL_IN3, LOW);
  digitalWrite(OIL_IN4, LOW);
}


void stopMilk()
{
  digitalWrite(MILK_IN1, LOW);
  digitalWrite(MILK_IN2, LOW);
}


void stopVanilla()
{
  digitalWrite(VANILLA_IN3, LOW);
  digitalWrite(VANILLA_IN4, LOW);
}


void stopAll()
{
  stopOil();
  stopMilk();
  stopVanilla();
}