/*
  Project Title: Anti-Theft Locker System (Minimalist Free-Tier Variant)
  Description: Hardware-free simulation utilizing Serial Monitor input 
               and LED/Buzzer state indicators for locker lock/unlock status.
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Initialize I2C LCD (Address 0x27, 16x2)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pin configurations
const int greenLedPin  = 12; // Indicates Unlocked / Access Granted
const int redLedPin    = 13; // Indicates Locked Out / Access Denied
const int buzzerPin    = 10; // Indicates Alarm / Tamper Alert

// Password Configuration
const String MASTER_PIN = "1234";
int failedAttempts = 0;
const int MAX_FAILED_ATTEMPTS = 3;

void setup() {
  Serial.begin(9600);
  
  // Configure Pins
  pinMode(greenLedPin, OUTPUT);
  pinMode(redLedPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  
  // Default state: Locker Locked
  digitalWrite(greenLedPin, LOW);
  digitalWrite(redLedPin, LOW);
  digitalWrite(buzzerPin, LOW);

  // Initialize LCD Display
  lcd.init();
  lcd.backlight();
  showPrompt();
}

void loop() {
  if (failedAttempts >= MAX_FAILED_ATTEMPTS) {
    triggerAlarmState();
    return;
  }

  // Check if user entered a PIN via the Serial Monitor box
  if (Serial.available() > 0) {
    String enteredPIN = Serial.readStringUntil('\n');
    enteredPIN.trim(); // Clean trailing spaces or newline characters

    Serial.print("Entered PIN: ");
    Serial.println(enteredPIN);

    if (enteredPIN == MASTER_PIN) {
      handleAccessGranted();
    } else {
      handleAccessDenied();
    }
  }
}

void showPrompt() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Type PIN in Serial");
  lcd.setCursor(0, 1);
  lcd.print("Then Press Enter");
}

void handleAccessGranted() {
  Serial.println("Access Granted: Locker Unlocked.");
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Access Granted");
  lcd.setCursor(0, 1);
  lcd.print("Locker Open");

  digitalWrite(greenLedPin, HIGH); // Turn ON Green LED
  digitalWrite(redLedPin, LOW);

  // Reset failed attempts counter on success
  failedAttempts = 0;

  // Keep unlocked for 5 seconds, then auto-lock
  delay(5000);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Auto-Locking...");
  digitalWrite(greenLedPin, LOW); // Turn OFF Green LED (Re-locked)
  delay(1500);

  showPrompt();
}

void handleAccessDenied() {
  failedAttempts++;
  Serial.print("Access Denied. Failed Attempts: ");
  Serial.println(failedAttempts);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Access Denied");
  lcd.setCursor(0, 1);
  lcd.print("Attempts: ");
  lcd.print(failedAttempts);

  digitalWrite(redLedPin, HIGH);
  digitalWrite(buzzerPin, HIGH);
  delay(1000); // Buzzer beep for 1 second
  digitalWrite(buzzerPin, LOW);
  digitalWrite(redLedPin, LOW);

  delay(1500);
  showPrompt();
}

void triggerAlarmState() {
  Serial.println("SECURITY ALERT: Max attempts reached! System locked down.");
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ALARM TRIGGERED!");
  lcd.setCursor(0, 1);
  lcd.print("System Locked Out");

  // Continuous lockdown alarm loop
  while (true) {
    digitalWrite(redLedPin, HIGH);
    digitalWrite(buzzerPin, HIGH);
    delay(300);
    digitalWrite(redLedPin, LOW);
    digitalWrite(buzzerPin, LOW);
    delay(300);
  }
}