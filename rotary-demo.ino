#define DEBUG       false
#define DEMO        true
#define SCOPE       false
#define BAUD        9600

#define INIT_STEP   4
#define MIN_STEP    0
#define MAX_STEP    20

#define CLK         21  // Kontakt A
#define DT          20  // Kontakt B
#define SW          19  // Button

int step = INIT_STEP;

volatile bool currentEventUp = false;
volatile bool updateEvent = false;

// Ausgabe der Zeiger-Position
void printPos() {
    Serial.print("[");
    for (int i = MIN_STEP; i < step; i++) {
        Serial.print("_");
    }
    Serial.print("X");
    for (int i = step; i < MAX_STEP; i++) {
        Serial.print("_");
    }
    Serial.print("]  (");
    Serial.print("STEP: ");
    Serial.print(step);
    Serial.print(" / ");
    Serial.print(MAX_STEP);
    Serial.print(")");
    Serial.println();
}

void setup() {
    Serial.begin(BAUD);

    // pinMode(CLK, INPUT_PULLUP);
    // pinMode(DT, INPUT_PULLUP);
    // pinMode(SW, INPUT_PULLUP);

    pinMode(CLK, INPUT);
    pinMode(DT, INPUT);
    pinMode(SW, INPUT);

    // Methode updateEncoder wird ausgeführt, wenn Drehbewegung
    attachInterrupt(digitalPinToInterrupt(CLK), updateEncoder, RISING);
    // Methode handleButton wird ausgeführt, wenn Button gedrückt
    attachInterrupt(digitalPinToInterrupt(SW), handleButton, RISING);

    if (!DEBUG) printPos();
}

// Main
void loop() {
    if (updateEvent) {
        // Serial.println("Encoder Update");
        if (currentEventUp && step != MAX_STEP) {
            if (DEBUG)Serial.println("Drehung rechts");
            step += 1;
        } else if (!currentEventUp && step != MIN_STEP) {
            if (DEBUG) Serial.println("Drehung links");
            step -= 1;
        }
        updateEvent = false;
        if (DEMO) printPos();
    }

    if (SCOPE) {
        int scope_clk = digitalRead(CLK);
        int scope_dt  = digitalRead(DT);
        Serial.print(scope_clk); Serial.print(' ');
        Serial.print(scope_dt);  Serial.print(' ');
        Serial.println();
    }

    delay(2);
}

// ISR für Drehung
void updateEncoder() {
    bool dt = digitalRead(DT);
    currentEventUp = (dt == LOW);  // Richtung bestimmen
    updateEvent = true;
}

// ISR für Button
void handleButton() {
    step = INIT_STEP;
    if (DEBUG) Serial.println("Button gedrückt");
    if (DEMO) printPos();
}