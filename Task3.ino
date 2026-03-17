// COMPONENT LIBRARIES
#include <LiquidCrystal.h>
#include <Servo.h>

// DEFINE PINS 
const int SERVO1 = 6;
const int POTENTIOMETER = A0;
const int PUSHBUTTON = 7;
const int LED1 = 8;

// DEFINE LCD + Servo
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);
Servo motor;

// COMPONENT SETUP
void setup() {
  lcd.begin(16, 2);
  motor.attach(SERVO1);
  pinMode(PUSHBUTTON, INPUT_PULLUP);
  pinMode(LED1, OUTPUT);
  lcd.clear();
}

// SEQUENCE WHEN BUTTON IS PRESSED
void loop() {
  if (digitalRead(PUSHBUTTON) == LOW) {
    lcd.clear();
    lcd.print("Stamping in prog");  // PRINT ON LCD
    
    // SERVO TURN TO 180
    for (int i = 0; i < 5; i++) {
      digitalWrite(LED1, HIGH);  // LED ON
      delay(100);  // PAUSE
      digitalWrite(LED1, LOW);  // LED OFF
      delay(100);  // PAUSE
    }
    motor.write(180);  // ROTATE SERVO TO 180°
    lcd.setCursor(0, 1);  // DISPLAY IN COLUMN 0, ROW 1
    lcd.print("Angle: 180");  // PRINT TEXT ON LCD
    delay(2000);  // PAUSE
    
    // SERVO RETURN BACK TO 0
    for (int i = 0; i < 5; i++) {
      digitalWrite(LED1, HIGH);  // LED ON
      delay(100);  // PAUSE
      digitalWrite(LED1, LOW);  // LED OFF
      delay(100);  // PAUSE
    }
    motor.write(0);  // ROTATE SERVO BACK TO 0°
    lcd.setCursor(0, 1);  // DISPLAY IN COLUMN 0, ROW 1
    lcd.print("Angle: 0   ");  // PRINT TEXT ON LCD
    delay(2000);  // PAUSE
    lcd.clear();
    return;
  }

  // SERVO ANGLE TO CHANGE WHEN POTENTIOMETER IS ADJUSTED FOR MANUAL FINE TUNING
  int angle = map(analogRead(POTENTIOMETER), 0, 1023, 0, 180);  // SCALE POTENTIOMETER VALUE DOWN TO 0-180°
  motor.write(angle);
  if (angle == 0) {
    lcd.clear();
    digitalWrite(LED1, LOW);
    return;
  }
  // LED FLASH WHEN SERVO ROTATES
  digitalWrite(LED1, HIGH);  // LED ON 
  delay(30);  // PAUSE
  digitalWrite(LED1, LOW);  // LED OFF
  
  // DISPLAY ANGLE WHEN MANUALLY MOVED WITH POTENTIOMETER
  lcd.setCursor(0, 0);  // DISPLAY IN COLUMN 0, ROW 0 
  lcd.print("Manual Control ");  // PRINT ON LCD
  lcd.setCursor(0, 1);  // DISPLAY IN COLUMN 0, ROW 1
  lcd.print("Angle: ");  // PRINT ON LCD
  lcd.print(angle);
  lcd.print("   ");  // PRINT POTENTIOMETER VALUE ON LCD
  delay(20);  // PAUSE
}