int lastReading = HIGH;              // pin value one loop ago
int buttonState = HIGH;              // accepted button state
unsigned long lastChangeTime = 0;    // when the pin last changed
const unsigned long DEBOUNCE = 50;   // steady time needed, in ms
int mode = 0;                        // 0 SOS, 1 slow, 2 fast, 3 off
int ledState = LOW;
unsigned long previousMillis = 0;
// SOS durations in ms. Even positions are LED on, odd are LED off
int sosTimes[18] = {200,200,200,200,200,600,600,200,600,200,600,600,200,200,200,200,200,1400};
int step = 0;                        // current position in sosTimes

void setup() {
  pinMode(2, INPUT_PULLUP);          // button pin
  Serial.begin(9600);                // for printing messages
  pinMode(8, OUTPUT);
}

void loop() {
  int reading = digitalRead(2);      // look at the pin

  if (reading != lastReading) {      // it changed
    lastChangeTime = millis();       // restart the timer
  }

  if (millis() - lastChangeTime >= DEBOUNCE && reading != buttonState) {
    buttonState = reading;           // accept the steady value
    if (buttonState == LOW) {
      mode = mode + 1;
      if (mode > 3) {
        mode = 0;
      }
      step = 0;                      // restart patterns on every press
      previousMillis = millis();
      ledState = LOW;
      Serial.println(mode);
    }
  }

  lastReading = reading;             // remember for next loop

  unsigned long interval = 1000;
  if (mode == 2) {
    interval = 100;
  }

  if (mode == 0) {                   // SOS
    if (step % 2 == 0) {
      ledState = HIGH;
    }
    else {
      ledState = LOW;
    }

    if (millis() - previousMillis >= sosTimes[step]) {
      previousMillis = millis();
      step = step + 1;
      if (step > 17) {
        step = 0;
      }
    }
  }

  else if (mode == 1 || mode == 2) { // blink
    if (millis() - previousMillis >= interval) {
      previousMillis = millis();
      ledState = !ledState;
    }
  }
  else {                             // off
    ledState = LOW;
  }
  digitalWrite(8, ledState);
}
