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

String password = "3782";      // Correct password
String inputCode = "";         // User input storage
const int outputPin = 2;       // Goes HIGH for correct password
const int wrongPin = 11;       // Goes HIGH for wrong password
bool pinState = false;

void setup() {
  Serial.begin(9600);
  
  pinMode(outputPin, OUTPUT);
  pinMode(wrongPin, OUTPUT);
  
  digitalWrite(outputPin, LOW);
  digitalWrite(wrongPin, LOW);
  
  Serial.println("🔐 Password Lock System Started...");
  Serial.println("Enter '3782' to turn ON Pin 2");
  Serial.println("Press '0' to turn OFF both pins");
  Serial.println("Press '#' to clear input");
}

void loop() {
  char key = keypad.getKey();
  
  if (key) {
    Serial.print("Pressed: ");
    Serial.println(key);
    
    // Press '0' to turn OFF everything
    if (key == '0') {
      digitalWrite(outputPin, LOW);
      digitalWrite(wrongPin, LOW);
      pinState = false;
      Serial.println("✓ System RESET - Both pins OFF");
      inputCode = "";
    }
    
    // Press '#' to clear input
    else if (key == '#') {
      inputCode = "";
      digitalWrite(wrongPin, LOW);
      Serial.println("⌫ Input cleared");
    }
    
    // Press '*' to manually check password
    else if (key == '*') {
      checkPassword();
    }
    
    // For digit keys (1-9)
    else if (isdigit(key) && key != '0') {
      inputCode += key;
      Serial.print("Current input: ");
      Serial.println(inputCode);
      
      // Auto-check when 4 digits entered
      if (inputCode.length() == 4) {
        checkPassword();
      }
    }
  }
}

void checkPassword() {
  Serial.print("🔍 Checking code: ");
  Serial.println(inputCode);
  
  if (inputCode == password) {
    Serial.println("✅ CORRECT PASSWORD! Pin 2 is now HIGH");
    digitalWrite(outputPin, HIGH);
    digitalWrite(wrongPin, LOW);
    pinState = true;
  } 
  else {
    Serial.println("❌ WRONG PASSWORD! Pin 11 is now HIGH");
    digitalWrite(outputPin, LOW);
    digitalWrite(wrongPin, HIGH);
    pinState = false;
  }
  
  inputCode = "";
  Serial.println("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
}
