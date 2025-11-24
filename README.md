# Password-Protect-door-lock
#include <Keypad.h>

// Keypad setup
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {3, 4, 5, 6};    // ROW1=3, ROW2=4, ROW3=5, ROW4=6
byte colPins[COLS] = {7, 8, 9, 10};   // COL1=7, COL2=8, COL3=9, COL4=10

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

String password = "3782";     
String inputCode = "";        
const int outputPin = 2;      // Goes HIGH for correct password
const int wrongPin = 11;      // Goes HIGH for wrong password
bool pinState = false;        

void setup() {
  Serial.begin(9600);
  pinMode(outputPin, OUTPUT);
  pinMode(wrongPin, OUTPUT);
  digitalWrite(outputPin, LOW);  
  digitalWrite(wrongPin, LOW);
  Serial.println("Keypad System Started...");
  Serial.println("Enter '3782' to turn ON Pin 2");
  Serial.println("Enter '0' to turn OFF both pins");
}

void loop() {
  char key = keypad.getKey();
  
  if (key) {
    Serial.print("Pressed: ");
    Serial.println(key);
    
    if (key == '0') {
      // Turn OFF both pins when '0' is pressed
      digitalWrite(outputPin, LOW);
      digitalWrite(wrongPin, LOW);
      pinState = false;
      Serial.println("✓ Both pins turned OFF");
      inputCode = ""; 
    }
    else if (key == '#') {
      // Clear input
      inputCode = "";
      digitalWrite(wrongPin, LOW);  // Turn OFF wrongPin when clearing
      Serial.println("Input cleared");
    }
    else if (key == '*') {
      // Submit code manually
      checkPassword();
    }
    else if (isdigit(key) && key != '0') {
      // Add digits (except 0) to input code
      inputCode += key;
      
      // Auto-check when 4 digits are entered
      if (inputCode.length() == 4) {
        checkPassword();
      }
    }
  }
}

void checkPassword() {
  Serial.print("Checking code: ");
  Serial.println(inputCode);
  
  if (inputCode == password) {
    Serial.println("✓ CORRECT! Pin 2 is now HIGH");
    digitalWrite(outputPin, HIGH);  
    digitalWrite(wrongPin, LOW);    // Turn OFF wrong pin
    pinState = true;
  } else {
    Serial.println("✗ WRONG CODE! Pin 11 is now HIGH");
    digitalWrite(outputPin, LOW);   // Turn OFF correct pin
    digitalWrite(wrongPin, HIGH);   // Turn ON wrong pin
    pinState = false;
  }
  
  // Reset for next input
  inputCode = "";
  Serial.println("Enter '3782' for ON | '0' for OFF");
}
