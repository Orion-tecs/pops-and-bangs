// Pin definitions
const int button1Pin = 2;
const int button2Pin = 3;
const int button3Pin = 4;
const int relayPin   = 8;

// Debounce variables
bool lastButton1 = HIGH;
bool lastButton2 = HIGH;
bool lastButton3 = HIGH;

unsigned long debounceDelay = 50;
unsigned long lastDebounceTime1 = 0;
unsigned long lastDebounceTime2 = 0;
unsigned long lastDebounceTime3 = 0;

void setup() {
  pinMode(button1Pin, INPUT_PULLUP);
  pinMode(button2Pin, INPUT_PULLUP);
  pinMode(button3Pin, INPUT_PULLUP);
  pinMode(relayPin, OUTPUT);

  digitalWrite(relayPin, LOW);  // Relay off
  Serial.begin(9600);
}

void loop() {
  // Read buttons (active LOW)
  bool button1State = digitalRead(button1Pin);
  bool button2State = digitalRead(button2Pin);
  bool button3State = digitalRead(button3Pin);

  // Mode 1: short pops
  if (button1State == LOW && lastButton1 == HIGH && millis() - lastDebounceTime1 > debounceDelay) {
    lastDebounceTime1 = millis();
    triggerRelay(200);  // 200ms ON
    Serial.println("Mode 1: Light Pops");
  }

  // Mode 2: medium pops
  if (button2State == LOW && lastButton2 == HIGH && millis() - lastDebounceTime2 > debounceDelay) {
    lastDebounceTime2 = millis();
    triggerRelay(500);  // 500ms ON
    Serial.println("Mode 2: Aggressive Pops");
  }

  // Mode 3: long ON time (e.g., flames)
  if (button3State == LOW && lastButton3 == HIGH && millis() - lastDebounceTime3 > debounceDelay) {
    lastDebounceTime3 = millis();
    triggerRelay(1000);  // 1000ms ON
    Serial.println("Mode 3: Max Pops / Flames");
  }

  // Store last button states
  lastButton1 = button1State;
  lastButton2 = button2State;
  lastButton3 = button3State;
}

// Function to trigger relay
void triggerRelay(int durationMs) {
  digitalWrite(relayPin, LOW);
  delay(durationMs);
  digitalWrite(relayPin, HIGH);
}
