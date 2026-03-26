#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 6, 5, 4, 3);
volatile bool emergencyMode = false;
unsigned long previousMillis = 0;
const long interval = 1000;

uint16_t readADC(uint8_t channel) {
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F); // Select channel
    ADCSRA |= (1 << ADSC);                      // Start conversion
    while (ADCSRA & (1 << ADSC));               // Wait for completion
    return ADC;
}

void setup() {
    // Pin directions
    DDRB |= (1 << DDB0);           // Pin 8 = Relay OUTPUT
    DDRB |= (1 << DDB1);           // Pin 9 = Motor OUTPUT
    DDRD &= ~(1 << DDD2);          // Pin 2 = Button INPUT
    PORTD |= (1 << PORTD2);        // Pull-up on Pin 2

    // External interrupt (button)
    EICRA |= (1 << ISC01);
    EICRA &= ~(1 << ISC00);        // Falling edge trigger
    EIMSK |= (1 << INT0);

    // ADC setup
    ADMUX  = (1 << REFS0);         // AVcc reference, channel A0
    ADCSRA = (1 << ADEN)           // Enable ADC
           | (1 << ADPS2)          // Prescaler = 128
           | (1 << ADPS1)
           | (1 << ADPS0);

    // Timer1 PWM setup (Pin 9)
    TCCR1A = (1 << COM1A1)         // Non-inverting PWM on OC1A
           | (1 << WGM10);         // Fast PWM 8-bit (part 1)
    TCCR1B = (1 << WGM12)          // Fast PWM 8-bit (part 2)
           | (1 << CS11)           // Prescaler = 64
           | (1 << CS10);

    lcd.begin(16, 2);
    lcd.print("System Active");

    sei();
    delay(1000);
    lcd.clear();
}

void loop() {
    if (emergencyMode) {
        PORTB &= ~(1 << PORTB0);   // Relay OFF
        OCR1A = 0;                 // Motor speed = 0 (register way)
        TCCR1A &= ~(1 << COM1A1);  // Disconnect PWM → pin goes LOW

        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("!!! EMERGENCY !!!");
        lcd.setCursor(0, 1);
        lcd.print("SYSTEM HALTED");

        while (1) {}
    }

    // Temperature from A0
    uint16_t raw = readADC(0);
    float voltage = raw * (5.0 / 1023.0);
    float tempC   = (voltage - 0.5) * 100.0;

    // Fan speed via OCR1A (replaces analogWrite)
    uint8_t speedValue = (uint8_t) constrain(map((long)tempC, 25, 40, 0, 255), 0, 255);
    OCR1A = speedValue;

    // Light from A1
    uint16_t light = readADC(1);
    if (light < 900) {
        PORTB |= (1 << PORTB0);    // Lamp ON
    } else {
        PORTB &= ~(1 << PORTB0);   // Lamp OFF
    }

    // LCD update every 1 second
    unsigned long currentMillis = millis();
    if (currentMillis - previousMillis >= interval) {
        previousMillis = currentMillis;

        lcd.setCursor(0, 0);
        lcd.print("T:"); lcd.print(tempC, 1);
        lcd.print("C  S:"); lcd.print(speedValue);

        lcd.setCursor(0, 1);
        lcd.print("L:"); lcd.print(light);
        lcd.setCursor(8, 1);
        lcd.print(light < 900 ? "LAMP:ON " : "LAMP:OFF");
    }
}

ISR(INT0_vect) {
    emergencyMode = true;
}
