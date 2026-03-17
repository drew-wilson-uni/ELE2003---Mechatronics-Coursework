// COMPONENT LIBRARY
#include <Adafruit_LiquidCrystal.h>

int seconds = 0;

Adafruit_LiquidCrystal lcd(0);

//DEFINE PINS
int Photoresistor = A1;
int POTENTIOMETER = A0;
int Rled = 9;
int Wled = 10;

void setup() {
  
  pinMode(Rled, OUTPUT); // SETTING LEDs AS OUTPUTS
  pinMode(Wled, OUTPUT);
  
  Serial.begin(9600);  //BAUD RATE BETWEEN ARDUINO AND SERIAL MONITOR
{ 
  lcd.begin(16, 2);  // LCD DEFINITION - 16 COLUMNS, 2 ROWS
  
}
}
void loop() {
  int Currentlight = analogRead(Photoresistor);  // MEASURING VOLTAGE ACROSS BOTH ANALOG INPUT PINS (LDR AND POTENTIOMETER)
  int lightthreshold = analogRead(POTENTIOMETER);
  
  //DISPLAY THRESHOLD VALUE IN SERIAL MONITOR
  Serial.print("Light = ");
  Serial.print(Currentlight);
  Serial.print(" | Threshold = ");
  Serial.println(lightthreshold);

  if (Currentlight < lightthreshold) { 
    digitalWrite(Rled, HIGH); // WHEN DARK, LIGHTS ON
    digitalWrite(Wled, HIGH); // WHEN DARK, LIGHTS ON
  } else {
    digitalWrite(Rled, LOW);  // WHEN BRIGHT, LIGHTS OFF
    digitalWrite(Wled, LOW);  // WHEN BRIGHT, LIGHTS OFF
  }

  //LCD SETUP AND DISPLAY
  lcd.setCursor(0,0);    // DISPLAY ON COLUMN 0, ROW 0       
  lcd.print("  Threshold = "); // PRINT "THRESHOLD ="
  lcd.setCursor(2,1);    // DISPLAY ON COLUMN 2, ROW 1       
  lcd.print(lightthreshold); // PRINT POTENTIOMETER VALUE 
}