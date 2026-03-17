// DEFINE PINS
int red = 12;       
int yellow = 11;    
int green = 10;     
int buttonPin = 2; 
int rgbRed = 3;     
int rgbBlue = 4;    
int rgbGreen = 5;   
int buzzer = 6;     

//DEFINE INPUTS/ OUTPUTS
void setup() {
  pinMode(red, OUTPUT);       
  pinMode(yellow, OUTPUT);    
  pinMode(green, OUTPUT);     
  pinMode(buttonPin, INPUT);  
  pinMode(rgbRed, OUTPUT);     
  pinMode(rgbGreen, OUTPUT);  
  pinMode(rgbBlue, OUTPUT);  
  pinMode(buzzer, OUTPUT);    
}                            

// SYSTEM DEFAULT STATE
void loop() {
  digitalWrite(green, HIGH);   
  digitalWrite(yellow, LOW);  
  digitalWrite(red, LOW);      
  digitalWrite(buzzer, LOW);   
                               
  digitalWrite(rgbRed, HIGH);  
  digitalWrite(rgbGreen, LOW); 
  digitalWrite(rgbBlue, LOW); 

  //TRAFFIC LIGHT SEQUENCE IF BUTTON IS PRESSED
  if (digitalRead(buttonPin) == HIGH) { 
    delay(2000);                       
    digitalWrite(green, LOW);           
    digitalWrite(yellow, HIGH);         
    delay(2000);                        
    digitalWrite(yellow, LOW);         
    
    digitalWrite(red, HIGH);
    delay(500);
    digitalWrite(rgbRed, LOW);   
    digitalWrite(rgbGreen, HIGH); 
    digitalWrite(buzzer, HIGH);
    delay(5000);
    
    digitalWrite(buzzer, LOW);
    digitalWrite(rgbGreen, LOW);
    digitalWrite(rgbRed, HIGH);
    delay(500);
    digitalWrite(yellow, HIGH);
    delay(3000);
    digitalWrite(red, LOW);
    digitalWrite(yellow, LOW);

    // DEBOUNCE
    while (digitalRead(buttonPin) == HIGH) {
      delay(10); 
    }
  }
}