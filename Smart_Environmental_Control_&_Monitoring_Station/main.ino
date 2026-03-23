#include <LiquidCrystal.h>

// Pins: RS=12, E=11, D4=6, D5=5, D6=4, D7=3
LiquidCrystal lcd(12, 11, 6, 5, 4, 3);

// This changes when button is pressed
volatile bool emergencyMode = false; 

// Timer variables to stop LCD flickering
unsigned long previousMillis = 0;
const long interval = 1000; 

void setup() {
  // --- SETTING UP PINS USING REGISTERS ---
  
  DDRB |= (1 << DDB0); // Pin 8 (Relay) as OUTPUT
  DDRB |= (1 << DDB1); // Pin 9 (Motor) as OUTPUT
  DDRD &= ~(1 << DDD2); // Pin 2 (Button) as INPUT 
  PORTD |= (1 << PORTD2); // Turn on Pull-up for the button

  // Setting up the interrupt for the push button
  EICRA |= (1 << ISC01); 
  EICRA &= ~(1 << ISC00); // Trigger on falling edge
  EIMSK |= (1 << INT0);  // Enable INT0 on Pin 2

  lcd.begin(16, 2);
  lcd.print("System Active");
  
  sei(); // Enable interrupts
  
  delay(1000);
  lcd.clear();
}

void loop() {
  // Check if someone pressed the emergency stop
  if (emergencyMode) {
    PORTB &= ~(1 << PORTB0); // Force Relay OFF
    PORTB &= ~(1 << PORTB1); // Force Motor OFF
    
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("!!! EMERGENCY !!!");
    lcd.setCursor(0, 1);
    lcd.print("SYSTEM HALTED");
    
    while(1) {
       // Stop everything here until reset
    }
  }

  // Reading temperature from A0
  int raw = analogRead(A0); 
  float tempC = ((raw * (5.0 / 1023.0)) - 0.5) * 100;
  
  // Speed goes from 0 to 255 based on temp
  int speedValue = constrain(map(tempC, 25, 40, 0, 255), 0, 255);
  analogWrite(9, speedValue); 

  // Reading Light level from A1
  int light = analogRead(A1);

  if (light < 400) {
    PORTB |= (1 << PORTB0); // Lamp ON 
  } else {
    PORTB &= ~(1 << PORTB0); // Lamp OFF
  }

  // Update LCD every 1 second (Non-blocking)
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    lcd.setCursor(0, 0);
    lcd.print("T:"); lcd.print(tempC, 1);
    lcd.print("C  S:"); lcd.print(speedValue);
    
    lcd.setCursor(0, 1);
    lcd.print("L:"); lcd.print(light);
    lcd.setCursor(8, 1);
    lcd.print(light < 400 ? "LAMP:ON " : "LAMP:OFF");
  }
}

// What happens when the button is clicked
ISR(INT0_vect) {
  emergencyMode = true;
}