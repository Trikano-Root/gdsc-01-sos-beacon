# Project Report

This is how I built my SOS beacon on Arduino Uno. It has one LED and one button. Pressing the button changes the mode between SOS, slow blink, fast blink and off. I used `millis()` for all the timing.

![Circuit diagram](circuit.png)

## Aim

To make one LED work in four modes (SOS, slow blink, fast blink and off) and change the mode with one push button, using `millis()` instead of `delay()`.

## My Starting Point

I started learning Arduino and the breadboard only during this task. Before doing it, I tried LED blink and traffic light. It took me 3 days to get here.

## Components Used

All of it was simulated in Wokwi.

- Arduino Uno
- Breadboard
- Red LED
- 220 ohm resistor
- Push button
- Jumper wires

## Approach

First I understood the given task and applied what I learned from my LED blink project. Then I prepared a checklist of things to do and implemented them one by one.

- [x] Detect the button press
- [x] Debounce the button
- [x] Add a mode variable
- [x] Make the off, slow blink and fast blink modes
- [x] Build the SOS pattern
- [x] Test mode switching

## Circuit

Pin 8 goes to the 220 ohm resistor, then to the LED anode, and the cathode goes to GND. The resistor limits the current through the LED. The button is between pin 2 and GND. I used `INPUT_PULLUP`, so pin 2 reads `HIGH` when the button is released and `LOW` when pressed.

## 01 Button Press Detection

First I only wanted to check if the button press is detected. Pin 2 is `HIGH` when the button is released and `LOW` when pressed, so I print Pressed when it goes from `HIGH` to `LOW`. But one press printed around 16 times. This was because of button bounce.

<details>
<summary>View code</summary>

```cpp
int lastButtonState = HIGH;

void setup() {
  pinMode(2, INPUT_PULLUP);
  Serial.begin(9600);
}

void loop() {
  int buttonState = digitalRead(2);

  if (lastButtonState == HIGH && buttonState == LOW) {
    Serial.println("Pressed");
  }

  lastButtonState = buttonState;
}
```

</details>

## 02 Button Debouncing

To fix the bounce, I wait until the reading stays the same for 50 ms before accepting it. After this, one press printed only once.

<details>
<summary>View code</summary>

```cpp
int lastReading = HIGH;              // pin value one loop ago
int buttonState = HIGH;              // accepted button state
unsigned long lastChangeTime = 0;    // when the pin last changed
const unsigned long DEBOUNCE = 50;   // steady time needed, in ms

void setup() {
  pinMode(2, INPUT_PULLUP);          // button pin
  Serial.begin(9600);                // for printing messages
}

void loop() {
  int reading = digitalRead(2);      // look at the pin

  if (reading != lastReading) {      // it changed
    lastChangeTime = millis();       // restart the timer
  }

  if (millis() - lastChangeTime >= DEBOUNCE && reading != buttonState) {
    buttonState = reading;           // accept the steady value
    if (buttonState == LOW) {
      Serial.println("Pressed");     // once per press
    }
  }

  lastReading = reading;             // remember for next loop
}
```

</details>

## 03 Mode Selection

Next I replaced the Pressed message with a mode variable. Every press adds 1 to it, and after 3 it goes back to 0. At first nothing showed in the Serial Monitor because I had left out the print line.

<details>
<summary>View code</summary>

```cpp
int lastReading = HIGH;              // pin value one loop ago
int buttonState = HIGH;              // accepted button state
unsigned long lastChangeTime = 0;    // when the pin last changed
const unsigned long DEBOUNCE = 50;   // steady time needed, in ms
int mode = 0; // start in SOS

void setup() {
  pinMode(2, INPUT_PULLUP);          // button pin
  Serial.begin(9600);                // for printing messages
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
      Serial.println(mode);
    }
  }

  lastReading = reading;             // remember for next loop
}
```

</details>

## 04 Blink Modes

Then I added the LED on pin 8. Mode 1 is slow blink and mode 2 is fast blink. I started with 2000 ms and 200 ms, and later changed them to 1000 ms and 100 ms. In modes 0 and 3 the LED stays off for now.

<details>
<summary>View code</summary>

```cpp
int lastReading = HIGH;              // pin value one loop ago
int buttonState = HIGH;              // accepted button state
unsigned long lastChangeTime = 0;    // when the pin last changed
const unsigned long DEBOUNCE = 50;   // steady time needed, in ms
int mode = 0; // start in SOS
int ledState = LOW;
unsigned long previousMillis = 0;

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
      Serial.println(mode);
    }
  }

  lastReading = reading;             // remember for next loop

  unsigned long interval = 2000;
  if (mode == 2) {
    interval = 200;
  }

  if (mode == 1 || mode == 2) {
    if (millis() - previousMillis >= interval) {
      previousMillis = millis();
      ledState = !ledState;
    }
  }
  else {
    ledState = LOW;
  }
  digitalWrite(8, ledState);
}
```

</details>

## 05 SOS Pattern and Mode Testing

For SOS the time is not the same at every step, so I put all 18 timings in an array and used step to keep track of where I am. It did not work at first. I had missed an else, so the off part was turning the LED off again. After fixing that it worked. I also reset step on every press, so SOS starts from the beginning.

<details>
<summary>View code</summary>

```cpp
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
```

</details>

## Summary

I started with just detecting a button press and added one thing at a time. Now the code reads the button, changes the mode and controls the LED without using `delay()`.

## Challenges Faced

The hardest part for me was understanding the if statement with the push button. I wanted one press to turn the LED on and only the next press to change it again. That took a lot of time. The LED toggling is not used in the final code, but the idea of acting only at the moment the button is pressed is used to change the mode. After understanding this, the later parts were easy.

I also faced the problems below.

- The button had no connection to GND at first.
- I had connected the LED in reverse.
- One press was detected many times until I added debouncing.
- Nothing showed in the Serial Monitor because I had left out the print line.
- SOS did not light up because I had missed an else.

## Links

- [GitHub repository](https://github.com/Trikano-Root/gdsc-01-sos-beacon)
- [Demo video](https://youtu.be/AKie-ZxCl4w)
- [SOS beacon on Wokwi](https://wokwi.com/projects/484308960445861889)

### Earlier practice

- [LED blink](https://wokwi.com/projects/484083041586754561)
- [Traffic light](https://wokwi.com/projects/484204634568169473)

## References

1. [Jeremy Blum, Arduino Tutorial 01, Getting Acquainted with Arduino](https://youtu.be/fCxzA9_kg6s)
2. [Jeremy Blum, Arduino Tutorial 02, Buttons, PWM, and Functions](https://www.youtube.com/watch?v=_LCCGFSMOr4)
3. [Arduino to Go, Chapter 3, Building the Circuit](https://arduinotogo.com/2016/09/09/chapter-3-building-the-circuit/)
4. [Arduino to Go, Chapter 3, SOS signal](https://arduinotogo.com/2016/09/09/chapter-3-sos-signal/)
5. Other Arduino and breadboard pages on the Arduino to Go website

## AI Usage

|AI|Model|Thinking|
|---|---|---|
|Claude|Sonnet 5.6|Medium|

I used AI as my main help for learning during this project. AI helped me understand the given task, use `millis()` for timing and debounce the button. It cleared most of the doubts I had from the website and YouTube videos, and also helped me write and format the project report and README files.
