#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Initialize I2C LCD (address: 0x27, columns: 16, rows: 2)
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int gasSensorPin = A0;  // MQ-6 sensor connected to analog pin A0
const int buzzerPin = 8;      // Buzzer connected to digital pin 8
int gasLevel = 0;             // Variable to store gas sensor reading
const int threshold = 150;    // Gas level threshold for alert

void setup() {
  lcd.begin();                // Initialize the LCD
  lcd.backlight();            // Turn on the backlight
  pinMode(buzzerPin, OUTPUT); // Set buzzer pin as output
  lcd.setCursor(0, 0);
  lcd.print("Gas Detector");  // Display initial message
  delay(2000);
  lcd.clear();
}

void loop() {
  gasLevel = analogRead(gasSensorPin); // Read gas level from MQ-6 sensor
  lcd.setCursor(0, 0);
  lcd.print("Gas Level: ");
  lcd.print(gasLevel);

  if (gasLevel > threshold) { // If gas level exceeds threshold
    digitalWrite(buzzerPin, HIGH);  // Turn on buzzer
    lcd.setCursor(0, 1);
    lcd.print("Gas Leak ALERT!");
  } else {
    digitalWrite(buzzerPin, LOW);   // Turn off buzzer
    lcd.setCursor(0, 1);
    lcd.print("Safe           ");
  }

  delay(1000); // Update every second
}
