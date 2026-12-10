# Simulated Digital Doorbell System

An Arduino Uno-based digital doorbell prototype built and tested in the
**Wokwi simulator** using **Arduino C++**. When the push button is
pressed, the system plays a two-tone doorbell sound, illuminates an LED,
and increments a visitor counter displayed in the Serial Monitor.

## Project Details

  Field                  Details
  ---------------------- --------------------------------------------
  Project title          Simulated Digital Doorbell System
  Project type           Individual Mini Project
  Submitted by           Aditya Srivastava
  Internship programme   Robotics Internship Mini Project
  Organization           E Cell IIT Hyderabad × Bleep Education LLP
  Batch                  October 2026
  ID                     12035136
  Platform               Wokwi -- Arduino Uno
  Programming language   Arduino C++

## Live Simulation

**[Open the project in
Wokwi](https://wokwi.com/projects/483012980065187841)**

## Overview

The Arduino Uno acts as the controller. It continuously monitors the
push button and responds when a valid press is detected. The piezo
buzzer generates two tones, the LED provides a visual indication, and
the program records the number of accepted button presses.

The project demonstrates:

-   Digital input and output using Arduino GPIO pins.
-   Button-state detection with the `INPUT_PULLUP` configuration.
-   Software debouncing using `millis()`.
-   Audio output using `tone()` and `noTone()`.
-   LED control using `digitalWrite()`.
-   Visitor-count tracking and serial communication.

## Components

  Component             Quantity Purpose
  ---------------- ------------- --------------------------------
  Arduino Uno                  1 Main microcontroller
  Push button                  1 Doorbell input
  Piezo buzzer                 1 Audible doorbell signal
  LED                          1 Visual activation indicator
  220 Ω resistor               1 Limits current through the LED
  Jumper wires       As required Circuit connections

## Circuit Connections

  -----------------------------------------------------------------------
  Component               Arduino connection      Notes
  ----------------------- ----------------------- -----------------------
  Push button             D2 and GND              Configured as
                                                  `INPUT_PULLUP`; a press
                                                  reads `LOW`.

  Piezo buzzer (+)        D8                      Receives the tone
                                                  signal.

  Piezo buzzer (−)        GND                     Ground connection.

  LED anode               D7 through a 220 Ω      LED output connection.
                          resistor                

  LED cathode             GND                     Ground connection.
  -----------------------------------------------------------------------

**Important:** With `INPUT_PULLUP`, the button is normally read as
`HIGH` and reads `LOW` when pressed.

## How It Works

1.  **Initialization:** `setup()` configures the button, buzzer and LED
    pins, starts serial communication at 9600 baud, and prints the ready
    message.
2.  **Input monitoring:** `loop()` continuously reads the button state.
3.  **Debouncing:** The sketch waits for the input to remain stable for
    more than 50 milliseconds before accepting a state change.
4.  **Visitor counting:** When a debounced transition to `LOW` is
    detected, the visitor counter increases by one.
5.  **Doorbell response:** The LED turns on and the buzzer plays a 1000
    Hz tone for 200 ms, followed by a 1500 Hz tone for 200 ms.
6.  **Reset to idle:** The buzzer is stopped and the LED turns off. The
    updated visitor count is printed in the Serial Monitor.

## Running the Simulation

1.  Open the [Wokwi
    project](https://wokwi.com/projects/483012980065187841).

2.  Start the simulation using the green **Play** button.

3.  Open the Serial Monitor if it is not already visible.

4.  Confirm that the startup message appears:

    ``` text
    Digital Doorbell System Ready!
    ```

5.  Press the push button in the simulation.

6.  Observe the LED and buzzer response.

7.  Check the Serial Monitor for the updated visitor count.

No separate third-party Arduino library is required; the sketch uses
standard Arduino core functions.

## Arduino C++ Code

``` cpp
const int buttonPin = 2;
const int buzzerPin = 8;
const int ledPin = 7;

int visitorCount = 0;
int lastButtonState = HIGH;

unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(buzzerPin, OUTPUT);
  pinMode(ledPin, OUTPUT);

  Serial.begin(9600);
  Serial.println("Digital Doorbell System Ready!");
}

void loop() {
  int reading = digitalRead(buttonPin);

  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    static int buttonState = HIGH;

    if (reading != buttonState) {
      buttonState = reading;

      if (buttonState == LOW) {
        visitorCount++;

        Serial.print("Visitor Count: ");
        Serial.println(visitorCount);

        digitalWrite(ledPin, HIGH);

        tone(buzzerPin, 1000, 200);
        delay(250);
        tone(buzzerPin, 1500, 200);
        delay(250);

        noTone(buzzerPin);
        digitalWrite(ledPin, LOW);
      }
    }
  }

  lastButtonState = reading;
}
```

## Expected Serial Monitor Output

Each accepted button press increments the visitor count. A sample run is
shown below:

``` text
Digital Doorbell System Ready!
Visitor Count: 1
Visitor Count: 2
Visitor Count: 3
Visitor Count: 4
Visitor Count: 5
```

## Testing and Results

The simulation was run in Wokwi. The reported checks include:

-   The startup message appeared in the Serial Monitor.
-   Button activation triggered the doorbell response.
-   The LED illuminated during activation.
-   The buzzer produced the programmed two-tone response.
-   The Serial Monitor displayed visitor counts from 1 through 5.
-   A 50 ms debounce interval was implemented to reduce duplicate
    detections caused by switch bounce.

## Project Structure

A typical Arduino/Wokwi project contains:

``` text
Digital-Doorbell-System/
├── sketch.ino       # Arduino C++ source code
├── diagram.json     # Wokwi circuit configuration
└── README.md        # Project documentation
```

The exact files present may depend on how the Wokwi project is exported
or shared.

## Future Improvements

Possible extensions to the prototype include:

-   Add an LCD or OLED display to show the visitor count.
-   Add a reset button for the visitor counter.
-   Store the count in non-volatile memory so it can persist after a
    restart.
-   Add different sound patterns for different doorbell events.
-   Extend the prototype with wireless notifications using a compatible
    microcontroller or communication module.

## Author

**Aditya Srivastava**\
Robotics Internship Mini Project --- October 2026\
E Cell IIT Hyderabad × Bleep Education LLP\
ID: 12035136

------------------------------------------------------------------------

*This project is an individual internship mini project demonstrated
through Wokwi simulation.*
