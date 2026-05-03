# 🔐 Password Lock System using Keypad

A simple password-based lock system using 4x4 keypad and Arduino. When correct password is entered, it activates an output pin (like a lock or relay).

## 🎯 Features

- **4x4 Keypad** for password input
- **4-digit password** (default: 3782)
- **Auto-check** after 4 digits
- **Manual submit** with * key
- **Clear input** with # key
- **Reset system** with 0 key
- **Visual feedback** via LEDs/Relay

## 🛠️ Components Required

| Component | Quantity |
|-----------|----------|
| Arduino Uno/Nano | 1 |
| 4x4 Matrix Keypad | 1 |
| LED (for correct output) | 1 |
| LED (for wrong output) | 1 |
| 220Ω Resistor | 2 |
| Jumper Wires | As needed |

## 🔌 Wiring Connection

### Keypad Connections

| Keypad Pin | Arduino Pin |
|------------|-------------|
| Row 1 (R1) | 3 |
| Row 2 (R2) | 4 |
| Row 3 (R3) | 5 |
| Row 4 (R4) | 6 |
| Column 1 (C1) | 7 |
| Column 2 (C2) | 8 |
| Column 3 (C3) | 9 |
| Column 4 (C4) | 10 |

### Output Connections

| Output | Arduino Pin | Connected To |
|--------|-------------|--------------|
| Correct PIN | 2 | LED + Relay |
| Wrong PIN | 11 | LED (Alert) |

## 📋 Keypad Layout

```
[1] [2] [3] [A]
[4] [5] [6] [B]
[7] [8] [9] [C]
[*] [0] [#] [D]
```

## 🎮 Button Functions

| Button | Function |
|--------|----------|
| `0` | Turn OFF both outputs (Reset) |
| `#` | Clear current input |
| `*` | Manually check password |
| `1-9` | Enter password digits |
| `A/B/C/D` | Not used (reserved) |

## 💻 Complete Code

```cpp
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

byte rowPins[ROWS] = {3, 4, 5, 6};
byte colPins[COLS] = {7, 8, 9, 10};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

String password = "3782";
String inputCode = "";
const int outputPin = 2;
const int wrongPin = 11;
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
    
    if (key == '0') {
      digitalWrite(outputPin, LOW);
      digitalWrite(wrongPin, LOW);
      pinState = false;
      Serial.println("✓ System RESET - Both pins OFF");
      inputCode = "";
    }
    else if (key == '#') {
      inputCode = "";
      digitalWrite(wrongPin, LOW);
      Serial.println("⌫ Input cleared");
    }
    else if (key == '*') {
      checkPassword();
    }
    else if (isdigit(key) && key != '0') {
      inputCode += key;
      Serial.print("Current input: ");
      Serial.println(inputCode);
      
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
```

## 🚀 How to Use

### 1. Install Library
- Open Arduino IDE
- Go to **Sketch → Include Library → Manage Libraries**
- Search for **"Keypad"**
- Install by Mark Stanley, Alexander Brevig

### 2. Upload Code
- Connect Arduino to PC
- Select correct board and port
- Upload the code

### 3. Test the System

| Action | Expected Result |
|--------|-----------------|
| Press `3782` | ✅ Pin 2 = HIGH |
| Press wrong code (e.g., `1234`) | ❌ Pin 11 = HIGH |
| Press `0` | Both pins OFF |
| Press `#` | Clear input |
| Press `*` | Manually check entered code |

## 🔧 Customization

### Change Password
```cpp
// Change this line to your desired 4-digit password
String password = "1234";
```

### Add Relay for Door Lock
```cpp
// Replace LED with relay module
// Connect relay signal to Pin 2
// Relay will activate when correct password entered
```

### Add Buzzer for Wrong Attempt
```cpp
const int buzzerPin = 12;

// In checkPassword() function
else {
  digitalWrite(buzzerPin, HIGH);
  delay(500);
  digitalWrite(buzzerPin, LOW);
}
```

## 📊 Serial Monitor Output Example

```
🔐 Password Lock System Started...
Enter '3782' to turn ON Pin 2
Press '0' to turn OFF both pins
Press '#' to clear input

Pressed: 3
Current input: 3
Pressed: 7
Current input: 37
Pressed: 8
Current input: 378
Pressed: 2
Current input: 3782
🔍 Checking code: 3782
✅ CORRECT PASSWORD! Pin 2 is now HIGH
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━

Pressed: 0
✓ System RESET - Both pins OFF
```

## 🐛 Troubleshooting

| Problem | Solution |
|---------|----------|
| Keypad not responding | Check row/col pin connections |
| Wrong keys showing | Verify keymap matrix |
| Code not auto-checking | Check inputCode.length() condition |
| Serial Monitor garbage | Set baud rate to 9600 |

## 💡 Project Ideas Using This

1. **Door Lock System** - Add servo motor
2. **Safe Box** - Add LCD display
3. **Vehicle Ignition** - Start/stop engine
4. **Home Security** - Add SMS alert
5. **Machine Control** - Industrial use

## 📁 Required Libraries

```cpp
#include <Keypad.h>
```

Install via Library Manager or download from:
https://github.com/Chris--A/Keypad

## 📝 License

Free to use for learning and projects.

---

**📅 Version:** 1.0  
**🔧 Last Updated:** January 2026  

*Made for Arduino password security projects*
