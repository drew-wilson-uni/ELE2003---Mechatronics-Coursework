//COMPONENT LIBRARIES
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// LCD SETUP
LiquidCrystal_I2C lcd(0x27,16,2);


// DEFINE PINS
const int buttonPin = 2;
const int trigPin = 7;
const int echoPin = 6;
const int potPin = A0;

Servo gateServo;
const int servoPin = 9;


// SERVO POSITIONS
int gateClosed = 0; // CLOSED POSITION
int gateOpen = 90;  // OPEN POSITION


// DISTANCE CALCULATION
long getDistance()
{
  digitalWrite(trigPin, LOW); // CLEAR
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH); // SEND SIGNAL
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH); // "PING" DURATION
  long distance = duration * 0.034 / 2; // DISTANCE (HALF OF PING)

  return distance;
}


// DEFINE LCD MESSAGE POSITION
void lcdMessage(String line1, String line2)
{
  lcd.clear();  // CLEAR SCREEN
  lcd.setCursor(0,0);  // DISPLAY IN COLUMN 0, ROW 0 
  lcd.print(line1);  // PRINT TEXT 
  lcd.setCursor(0,1);  // DISPLAY IN COLUMN 0, ROW 1
  lcd.print(line2);  // PRINT TEXT 
}


// SETUP INPUTS/ OUTPUTS, SERVO AND INITIALISE LCD
void setup()
{
  Serial.begin(9600);  // BAUD RATE FOR SERIAL MONITOR

  pinMode(buttonPin, INPUT_PULLUP);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  gateServo.attach(servoPin);
  gateServo.write(gateClosed);

  lcd.init();
  lcd.backlight();  // SWITCH LCD BACKLIGHT ON

  lcdMessage("Barrier Ready", "Waiting Car");
}


void loop()
{
  long distance = getDistance(); // DISTANCE FROM SENSOR

  int potValue = analogRead(potPin); // POTENTIOMETER VALUE
  int threshold = map(potValue, 0, 1023, 5, 30); // SCALE POTENTIOMETER VALUE TO 5 - 30cm

  
  // DISPLAY DISTANCE AND THRESHOLD IN SERIAL MONITOR 
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.print(" cm | Threshold: ");
  Serial.print(threshold);
  Serial.println(" cm");


  // DETECT CAR WITHIN THRESHOLD
  if(distance < threshold)
  {
    lcdMessage("Car Detected","Press Button");

    // WAIT FOR BUTTON PRESS WHILE CAR IS IN THE THRESHOLD
    while(digitalRead(buttonPin) == LOW)
    {
      delay(50);
    }

    lcdMessage("Opening Gate","");

    // TURN SERVO AND OPEN GATE
    gateServo.write(gateOpen);
    delay(1500);

    lcdMessage("Car Passing","");

    // WAIT UNTIL CAR IS NO LONGER DETECTED 
    while(getDistance() < threshold)
    {
      delay(100);
    }

    // DELAY TO ENSURE CAR HAS PASSED BEFORE CLOSING
    delay(3000);

    lcdMessage("Closing Gate","");

    // TURN SERVO AND CLOSE GATE
    gateServo.write(gateClosed);
    delay(2000);

    lcdMessage("Barrier Ready","Waiting Car");
  }

  delay(100);
}