//====================================
// Pump + Mixer Test
// Arduino Mega + L298N
//====================================

// Mixer (Channel A - Left)
#define MIXER_IN1 17
#define MIXER_IN2 16

// Pump (Channel B - Right)
#define PUMP_IN3 15
#define PUMP_IN4 14

void setup()
{
  Serial.begin(9600);

  pinMode(MIXER_IN1, OUTPUT);
  pinMode(MIXER_IN2, OUTPUT);

  pinMode(PUMP_IN3, OUTPUT);
  pinMode(PUMP_IN4, OUTPUT);

  stopAll();

  delay(1000);
}

void loop()
{
  //============================
  // Mixer ON
  //============================
  Serial.println("Mixer ON");

  digitalWrite(MIXER_IN1, HIGH);
  digitalWrite(MIXER_IN2, LOW);

  delay(8000);

  stopMixer();

  delay(2000);

  //============================
  // Pump ON
  //============================
  Serial.println("Pump ON");

digitalWrite(PUMP_IN3, LOW);
digitalWrite(PUMP_IN4, HIGH);
  delay(5000);

  stopPump();

  delay(5000);
}

void stopMixer()
{
  digitalWrite(MIXER_IN1, LOW);
  digitalWrite(MIXER_IN2, LOW);
}

void stopPump()
{
  digitalWrite(PUMP_IN3, LOW);
  digitalWrite(PUMP_IN4, LOW);
}

void stopAll()
{
  stopMixer();
  stopPump();
}