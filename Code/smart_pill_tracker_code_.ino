// =============================================
//   Medicine Tracker — No RTC
//   IR edge detection + confirmation beep
//   Arduino Uno/Nano
// =============================================

#include <EEPROM.h>

#define IR_PIN     2
#define BUZZ_PIN   8
#define SW_SNOOZE  4
#define SW_CONFIRM 5

// ---- EEPROM ----
#define EE_FLAG     10
#define EE_VAL      0xAB
#define EE_INTERVAL 11

// ---- Defaults ----
uint32_t DOSE_INTERVAL = 28800000UL;  // 8 hrs
uint32_t lastDoseT     = 0;
bool     timerRunning  = false;

// ---- Timings ----
#define SNOOZE_MS  300000UL
#define TIMEOUT_MS 120000UL
#define BEEP_MS    100UL              // fast urgent beep

// ---- State ----
enum State : uint8_t { WAIT, ALERT, SNOOZE };
State state = WAIT;

uint32_t alertT  = 0;
uint32_t snoozeT = 0;
uint32_t beepT   = 0;
uint8_t  taken   = 0;
uint8_t  missed  = 0;
bool     buzOn   = false;

// ---- IR edge detection ----
bool prevIR = HIGH;   // HIGH = no object, LOW = object present

// ---- Button debounce ----
bool prevSnz = HIGH, prevCnf = HIGH;

// ================================================
bool btnPress(uint8_t pin, bool &prev) {
  bool cur = digitalRead(pin);
  bool pressed = (prev == HIGH && cur == LOW);
  prev = cur;
  if (pressed) delay(40);
  return pressed;
}

// ================================================
//   Confirmation beep — 3 short beeps
//   Distinct from alarm so user knows dose is logged
// ================================================
void confirmBeep() {
  digitalWrite(BUZZ_PIN, LOW);   // stop alarm first
  delay(150);
  for (uint8_t i = 0; i < 3; i++) {
    digitalWrite(BUZZ_PIN, HIGH);
    delay(100);
    digitalWrite(BUZZ_PIN, LOW);
    delay(80);
  }
}

// ================================================
void readLine(char *buf, uint8_t maxLen) {
  uint8_t i = 0;
  while (true) {
    if (Serial.available()) {
      char c = Serial.read();
      if (c == '\n' || c == '\r') {
        if (i > 0) { buf[i] = '\0'; return; }
      } else if (i < maxLen - 1) {
        buf[i++] = c;
      }
    }
  }
}

// ================================================
void saveInterval() {
  EEPROM.put(EE_INTERVAL, DOSE_INTERVAL);
  EEPROM.write(EE_FLAG, EE_VAL);
}

void loadInterval() {
  if (EEPROM.read(EE_FLAG) == EE_VAL) {
    uint32_t saved;
    EEPROM.get(EE_INTERVAL, saved);
    if (saved >= 60000UL && saved <= 86400000UL)
      DOSE_INTERVAL = saved;
  }
}

// ================================================
void printInterval() {
  uint32_t h = DOSE_INTERVAL / 3600000UL;
  uint32_t m = (DOSE_INTERVAL % 3600000UL) / 60000UL;
  Serial.print(F("Interval: "));
  Serial.print(h); Serial.print(F("h "));
  Serial.print(m); Serial.println(F("m"));
}

void printStatus() {
  printInterval();
  Serial.print(F("Taken: "));  Serial.println(taken);
  Serial.print(F("Missed: ")); Serial.println(missed);
  Serial.print(F("Timer: "));
  if (!timerRunning) {
    Serial.println(F("not started"));
  } else {
    uint32_t elapsed = millis() - lastDoseT;
    uint32_t left    = (elapsed >= DOSE_INTERVAL) ? 0 : DOSE_INTERVAL - elapsed;
    uint32_t lh = left / 3600000UL;
    uint32_t lm = (left % 3600000UL) / 60000UL;
    uint32_t ls = (left % 60000UL) / 1000UL;
    Serial.print(lh); Serial.print(F("h "));
    Serial.print(lm); Serial.print(F("m "));
    Serial.print(ls); Serial.println(F("s left"));
  }
}

void printHelp() {
  Serial.println(F("---- Commands ----"));
  Serial.println(F("i HH MM  set interval"));
  Serial.println(F("start    start timer"));
  Serial.println(F("status   show status"));
  Serial.println(F("reset    clear counts"));
  Serial.println(F("help     show commands"));
  Serial.println(F("------------------"));
}

// ================================================
void confirmDose() {
  digitalWrite(BUZZ_PIN, LOW);
  buzOn        = false;
  state        = WAIT;
  taken++;
  lastDoseT    = millis();
  timerRunning = true;
  Serial.print(F("Taken T:"));
  Serial.print(taken);
  Serial.print(F(" M:"));
  Serial.println(missed);
  printInterval();
}

// ================================================
void handleSerial() {
  char cmd[12];
  readLine(cmd, 12);

  if (cmd[0] == 'i' && cmd[1] == ' ') {
    uint8_t h = 0, m = 0;
    sscanf(cmd + 2, "%hhu %hhu", &h, &m);
    uint32_t ms = ((uint32_t)h * 3600UL + (uint32_t)m * 60UL) * 1000UL;
    if (ms >= 60000UL && ms <= 86400000UL) {
      DOSE_INTERVAL = ms;
      saveInterval();
      Serial.print(F("Set: "));
      printInterval();
    } else {
      Serial.println(F("Invalid. Min:00 01 Max:24 00"));
    }
  }
  else if (cmd[0]=='s' && cmd[1]=='t' && cmd[2]=='a') {
    lastDoseT    = millis();
    timerRunning = true;
    state        = WAIT;
    digitalWrite(BUZZ_PIN, LOW);
    Serial.println(F("Timer started."));
    printInterval();
  }
  else if (cmd[0]=='s' && cmd[1]=='t') { printStatus(); }
  else if (cmd[0]=='r')                { taken=missed=0; Serial.println(F("Counts reset.")); }
  else if (cmd[0]=='h')                { printHelp(); }
  else                                 { Serial.println(F("Unknown. Type help")); }
}

// ================================================
void setup() {
  pinMode(IR_PIN,     INPUT);
  pinMode(BUZZ_PIN,   OUTPUT);
  pinMode(SW_SNOOZE,  INPUT_PULLUP);
  pinMode(SW_CONFIRM, INPUT_PULLUP);
  digitalWrite(BUZZ_PIN, LOW);

  Serial.begin(9600);
  loadInterval();

  Serial.println(F("=== Medicine Tracker ==="));
  printInterval();
  printHelp();
  Serial.println(F("Type 'start' to begin."));
}

// ================================================
void loop() {
  uint32_t now_ms = millis();

  // ---- IR edge detection ----
  bool irRaw    = (digitalRead(IR_PIN) == LOW);     // LOW = medicine present
  bool irPlaced = (prevIR == HIGH && irRaw == LOW);  // just placed
  bool irLifted = (prevIR == LOW  && irRaw == HIGH); // just removed = TAKEN
  prevIR = irRaw;

  bool cnf = btnPress(SW_CONFIRM, prevCnf);
  bool snz = btnPress(SW_SNOOZE,  prevSnz);

  if (Serial.available()) handleSerial();

  // ---- Trigger alarm ----
  if (state == WAIT && timerRunning &&
      now_ms - lastDoseT >= DOSE_INTERVAL) {
    state  = ALERT;
    alertT = now_ms;
    buzOn  = false;
    Serial.println(F("** TAKE MEDICINE **"));
  }

  switch (state) {

    case WAIT:
      digitalWrite(BUZZ_PIN, LOW);

      // Optional: single beep if medicine placed while waiting
      // (reminds user sensor is working)
      if (irPlaced) {
        digitalWrite(BUZZ_PIN, HIGH); delay(50);
        digitalWrite(BUZZ_PIN, LOW);
      }
      break;

    case ALERT:
      // Continuous loud tone (transistor circuit recommended)
      digitalWrite(BUZZ_PIN, HIGH);

      // ---- IR removal = medicine taken ----
      if (irLifted) {
        confirmBeep();
        Serial.println(F("IR: medicine taken."));
        confirmDose();
        break;
      }

      // ---- Manual confirm via SW2 ----
      if (cnf) {
        confirmBeep();
        Serial.println(F("BTN: confirmed."));
        confirmDose();
        break;
      }

      // ---- Snooze via SW1 ----
      if (snz) {
        digitalWrite(BUZZ_PIN, LOW);
        buzOn   = false;
        state   = SNOOZE;
        snoozeT = now_ms;
        Serial.println(F("Snoozed 5min."));
        break;
      }

      // ---- Timeout = missed ----
      if (now_ms - alertT >= TIMEOUT_MS) {
        digitalWrite(BUZZ_PIN, LOW);
        buzOn        = false;
        missed++;
        lastDoseT    = now_ms;
        timerRunning = true;
        state        = WAIT;
        Serial.print(F("Missed. M:")); Serial.println(missed);
      }
      break;

    case SNOOZE:
      digitalWrite(BUZZ_PIN, LOW);

      if (irLifted) {
        confirmBeep();
        Serial.println(F("IR: taken during snooze."));
        confirmDose();
        break;
      }

      if (cnf) {
        confirmBeep();
        Serial.println(F("BTN: confirmed during snooze."));
        confirmDose();
        break;
      }

      if (now_ms - snoozeT >= SNOOZE_MS) {
        state  = ALERT;
        alertT = now_ms;
        Serial.println(F("Snooze over!"));
      }
      break;
  }
}