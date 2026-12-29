// ─── PIN DEFINITIONS ───────────────────────────────────────────
#define IN1   8
#define IN2   9
#define EN1   10   // LEFT motor PWM

#define IN3   12
#define IN4   13
#define EN2   11   // RIGHT motor PWM

#define S_FAR_LEFT   A5
#define S_LEFT       A4
#define S_CENTER     A3
#define S_RIGHT      A1
#define S_FAR_RIGHT  A0

// ─── SPEEDS ────────────────────────────────────────────────────
#define BASE_SPEED    160
#define TURN_FAST     200
#define TURN_SLOW      80
#define SHARP_FAST    220
#define SHARP_SLOW      0

// ─── MOTOR HELPERS ─────────────────────────────────────────────
void setLeft(int spd) {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(EN1, constrain(spd, 0, 255));
}

void setRight(int spd) {
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(EN2, constrain(spd, 0, 255));
}

void stopMotors() {
  analogWrite(EN1, 0);
  analogWrite(EN2, 0);
}

// ─── SETUP ─────────────────────────────────────────────────────
void setup() {
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT); pinMode(EN1, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT); pinMode(EN2, OUTPUT);

  pinMode(A5, INPUT);
  pinMode(A4, INPUT);
  pinMode(A3, INPUT);
  pinMode(A1, INPUT);
  pinMode(A0, INPUT);

  stopMotors();
  delay(2000);
}

// ─── MAIN LOOP ─────────────────────────────────────────────────
void loop() {
  bool fl = digitalRead(A5);  // far left
  bool l  = digitalRead(A4);  // left
  bool c  = digitalRead(A3);  // center
  bool r  = digitalRead(A1);  // right
  bool fr = digitalRead(A0);  // far right

  // Both far sensors BLACK → end of track → stop
  if (fl && fr) {
    stopMotors();
    delay(500);
    return;
  }

  // Far RIGHT black → sharp left
  if (fr && !fl) {
    setLeft(SHARP_SLOW);
    setRight(SHARP_FAST);
    return;
  }

  // Far LEFT black → sharp right
  if (fl && !fr) {
    setLeft(SHARP_FAST);
    setRight(SHARP_SLOW);
    return;
  }

  // RIGHT black → gentle left turn
  if (r && !l) {
    setLeft(TURN_SLOW);
    setRight(TURN_FAST);
    return;
  }

  // LEFT black → gentle right turn
  if (l && !r) {
    setLeft(TURN_FAST);
    setRight(TURN_SLOW);
    return;
  }

  // CENTER or all white → go straight
  setLeft(BASE_SPEED);
  setRight(BASE_SPEED);
}
