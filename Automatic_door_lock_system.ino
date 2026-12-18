#include <Keypad.h>
#include <LiquidCrystal.h>
#include <Servo.h>

// LCD CONNECTION
LiquidCrystal lcd(A0, A1, A2, A3, A4, A5);

// SERVO CONNECTION
Servo doorServo;
const int servoPin = 9;

const int LOCK_POSITION = 0;
const int UNLOCK_POSITION = 90;

// PASSWORD
const char correctPassword[] = "1234";
char enteredPassword[5];
byte passwordIndex = 0;

// KEYPAD SETTINGS
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

// KEYPAD PINS
byte rowPins[ROWS] = {8, 7, 6, 5};
byte colPins[COLS] = {4, 3, 2, 10};

Keypad keypad = Keypad(
  makeKeymap(keys),
  rowPins,
  colPins,
  ROWS,
  COLS
);

// DISPLAY PASSWORD SCREEN
void showPasswordScreen() {

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Enter Password:");

  lcd.setCursor(0, 1);

  for (byte i = 0; i < passwordIndex; i++) {
    lcd.print("*");
  }
}

// CLEAR PASSWORD
void clearPassword() {

  passwordIndex = 0;
  enteredPassword[0] = '\0';

  showPasswordScreen();
}

// SETUP
void setup() {

  lcd.begin(16, 2);
  lcd.clear();

  doorServo.attach(servoPin);
  doorServo.write(LOCK_POSITION);

  keypad.setDebounceTime(50);

  lcd.setCursor(0, 0);
  lcd.print("AUTOMATIC DOOR");

  lcd.setCursor(0, 1);
  lcd.print("LOCK SYSTEM");

  delay(2000);

  clearPassword();
}

// MAIN PROGRAM
void loop() {

  char key = keypad.getKey();

  if (key == NO_KEY) {
    return;
  }

  // CLEAR PASSWORD
  if (key == '*') {

    clearPassword();
    return;
  }

  // CHECK PASSWORD
  if (key == '#') {

    lcd.clear();

    if (passwordIndex == 4 &&
        strcmp(enteredPassword, correctPassword) == 0) {

      lcd.setCursor(0, 0);
      lcd.print("Correct Password");

      lcd.setCursor(0, 1);
      lcd.print("Door Unlocked!");

      // OPEN DOOR
      doorServo.write(UNLOCK_POSITION);

      delay(5000);

      // CLOSE DOOR
      lcd.clear();
      lcd.print("Door Locking...");

      doorServo.write(LOCK_POSITION);

      delay(1500);

    } else {

      lcd.setCursor(0, 0);
      lcd.print("Wrong Password");

      lcd.setCursor(0, 1);
      lcd.print("Access Denied!");

      doorServo.write(LOCK_POSITION);

      delay(2000);
    }

    clearPassword();
    return;
  }

  // ACCEPT ONLY 4 DIGITS
  if (key >= '0' && key <= '9') {

    if (passwordIndex < 4) {

      enteredPassword[passwordIndex] = key;

      passwordIndex++;

      enteredPassword[passwordIndex] = '\0';

      showPasswordScreen();
    }
  }
}