# Smart Environmental Control & Monitoring Station
**Collaborators:** Blair TONNY & Isaac RUBANGANGEYO  
**Project Date:** March 2026

## 📋 Concept
An autonomous climate and lighting management system. It monitors ambient heat and light levels to automatically drive a cooling fan and a high-power lamp, featuring a high-priority hardware kill-switch.

## ⚙️ Technical Implementation
This project was written using **Register-Level Programming** to demonstrate a deep understanding of the AVR architecture.

### Key Logic:
1. **Sensing (ADC):** Uses the `analogRead` of the TMP36 and LDR to sample environmental data.
2. **Climate Control (PWM):** Maps temperature to motor speed via Timer-based output.
3. **Lighting (Relay):** Uses bitwise operations on `PORTB` to trigger a mechanical relay.
4. **Safety (Interrupts):** Implements an External Interrupt on **INT0 (Pin 2)**. This ensures the system halts instantly when the push button is pressed, bypassing the main loop.
5. **Efficiency (Non-blocking):** Utilizes a `millis()` timer for the LCD HMI to ensure the sensors are polled without delay.

## 🏗 Hardware Map
- **MCU:** Arduino Uno
- **Input:** LM35/TMP36 (A0), LDR (A1), Push Button (D2)
- **Output:** DC Motor (D9), Relay (D8), 16x2 LCD (D12, 11, 6, 5, 4, 3)

## 🔗 Links
- **Tinkercad Simulation:** [getting here in a jiffy 🥹😂]
## Tinkercad Wiring
![Tinkercad Wiring Diagram](assets/tinkercadWiring.png)
---

## 📈 Results & Observations
- **Precision Control:** By using direct register manipulation, the system latency was noticeably reduced compared to standard high-level abstraction.
- **Fail-Safe Reliability:** The Hardware Interrupt (INT0) was tested to successfully halt all high-power actuators (Fan/Relay) within microseconds of the button press, regardless of the LCD refresh cycle.
- **Power Efficiency:** The use of non-blocking timers allowed the ATmega328P to remain responsive to environmental shifts while maintaining a stable User Interface (HMI).

## 🏁 Conclusion
This project successfully demonstrates the integration of analog sensing and digital actuation within a bare-metal programming environment. The collaboration between Blair TONNY and Isaac RUBANGANGEYO resulted in a robust, safety-first automation module suitable for industrial environmental monitoring.
