  
  const int POT_PIN{A0};
  const int BUZZER_PIN{8};
  const int GREEN_LED{9};
  const int RED_LED{10};
  int targetPos{0};


//Function readGuess: Reads and Returns "turn value" of knob
int readGuess()
{
  int rawValue = analogRead(POT_PIN);

  return map(rawValue, 0, 1023, 0, 1000); 
}

//Function calcError: Calculates and Returns "distance value" from target value
int calcError(int x, int y)
{
  int error{x-y};

  return abs(error);

}

void setup() {
  // put your setup code here, to run once:
Serial.begin(9600);

pinMode(BUZZER_PIN, OUTPUT);
pinMode(GREEN_LED, OUTPUT);
pinMode(RED_LED, OUTPUT);

randomSeed(analogRead(A1));
targetPos = random(0, 1001);

}

void loop() {
  // put your main code here, to run repeatedly:
int guess = readGuess();
int error = calcError(guess, targetPos);

if (error<=15)
{
  Serial.println("On Target");

  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);

  noTone(BUZZER_PIN);
}

else if (error<=100)
{
  Serial.println("Very Hot");

  digitalWrite(RED_LED, HIGH);
  digitalWrite(GREEN_LED, LOW);

  tone(BUZZER_PIN, 900, 120);
}

else if (error<=300)
{
  Serial.println("Warm");

  digitalWrite(RED_LED, HIGH);
  digitalWrite(GREEN_LED, LOW);

  tone(BUZZER_PIN, 600, 350);
}

else
{
   Serial.println("Cold");

   digitalWrite(RED_LED, HIGH);
  digitalWrite(GREEN_LED, LOW);

  tone(BUZZER_PIN, 300, 800);
}

delay(200);
}

