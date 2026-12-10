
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
