#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// LCD using I2C address 0x27
LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo gate;

const int IR_ENTRY = 2;  
const int IR_EXIT  = 3;  
const int SERVO_PIN = 4;

int totalSlots = 4;
int available = totalSlots;

bool entryFlag = false;
bool exitFlag  = false;

void setup() {
  lcd.init();
  lcd.backlight();

  gate.attach(SERVO_PIN);
  gate.write(0);  // Gate closed

  pinMode(IR_ENTRY, INPUT);
  pinMode(IR_EXIT, INPUT);

  lcd.setCursor(0, 0);
  lcd.print(" SMART PARKING");
  lcd.setCursor(0, 1);
  lcd.print("Slots: ");
  lcd.print(available);
  delay(2000);
  lcd.clear();
}

void loop() {

  // ENTRY SENSOR
  if (digitalRead(IR_ENTRY) == LOW && entryFlag == false) {
    entryFlag = true;
    if (available > 0) {
      available--;
      openGate();
    } else {
      lcd.clear();
      lcd.print("Parking Full!");
      delay(1500);
    }
  }

  if (digitalRead(IR_ENTRY) == HIGH && entryFlag == true) {
    entryFlag = false;
  }

  // EXIT SENSOR
  if (digitalRead(IR_EXIT) == LOW && exitFlag == false) {
    exitFlag = true;
    if (available < totalSlots) {
      available++;
      openGate();
    }
  }

  if (digitalRead(IR_EXIT) == HIGH && exitFlag == true) {
    exitFlag = false;
  }

  displaySlots();
}


// ----- FUNCTIONS -----
void openGate() {
  gate.write(90);
  delay(1000);
  gate.write(0);
}

void displaySlots() {
  lcd.setCursor(0, 0);
  lcd.print("Available: ");
  lcd.print(available);
  lcd.print("  ");

  lcd.setCursor(0, 1);
  if (available == 0)
    lcd.print("Status: FULL   ");
  else
    lcd.print("Status: OPEN   ");
}
