#include <Wire.h>
#include <Adafruit_INA219.h>

Adafruit_INA219 ina219;

// L293D 핀
#define IN1        2
#define IN2        5
#define FAN_PIN    4
#define BTN_L293D  7   // L293D 상태 토글 버튼

// MAX14870 핀
#define PIN_PWM    9
#define PIN_DIR    8
#define BTN_MOTOR  6   // 모터 방향 토글 버튼

// MAX14870 설정
const int   MOTOR_SPEED    = 230;
const float OVERCURRENT_MA = 120.0;
const int   TRIGGER_COUNT  = 3;

// L293D 상태
enum ThermoState { OFF, COOL, HEAT };
ThermoState thermoState = OFF;
bool lastBtnL293D = HIGH;

// MAX14870 상태
enum MotorState { STOP, FORWARD, REVERSE };
MotorState motorState = STOP;
MotorState lastDir    = FORWARD;
bool lastBtnMotor = HIGH;
int overCount = 0;

unsigned long lastPrintTime = 0;

// ===== L293D =====
void applyThermoState(ThermoState state) {
  switch (state) {
    case OFF:
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, LOW);
      digitalWrite(FAN_PIN, LOW);
      Serial.println("[THERMO] OFF");
      break;
    case COOL:
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, HIGH);
      digitalWrite(FAN_PIN, HIGH);
      Serial.println("[THERMO] COOL | 쿨러=ON");
      break;
    case HEAT:
      digitalWrite(IN1, HIGH);
      digitalWrite(IN2, LOW);
      digitalWrite(FAN_PIN, LOW);
      Serial.println("[THERMO] HEAT | 쿨러=OFF");
      break;
  }
}

void checkL293DButton() {
  bool current = digitalRead(BTN_L293D);
  if (lastBtnL293D == HIGH && current == LOW) {
    delay(20);
    if      (thermoState == OFF)  thermoState = COOL;
    else if (thermoState == COOL) thermoState = HEAT;
    else                          thermoState = OFF;
    applyThermoState(thermoState);
  }
  lastBtnL293D = current;
}

// ===== MAX14870 =====
void motorForward(int speed) {
  digitalWrite(PIN_DIR, HIGH);
  analogWrite(PIN_PWM, constrain(speed, 0, 255));
}

void motorReverse(int speed) {
  digitalWrite(PIN_DIR, LOW);
  analogWrite(PIN_PWM, constrain(speed, 0, 255));
}

void brakeStop() {
  analogWrite(PIN_PWM, 0);
}

void checkMotorButton() {
  bool current = digitalRead(BTN_MOTOR);
  if (lastBtnMotor == HIGH && current == LOW) {
    delay(20);
    if (motorState == STOP) {
      if (lastDir == FORWARD) {
        motorState = REVERSE;
        motorReverse(MOTOR_SPEED);
        Serial.println("[MOTOR] 역방향 구동");
      } else {
        motorState = FORWARD;
        motorForward(MOTOR_SPEED);
        Serial.println("[MOTOR] 정방향 구동");
      }
      overCount = 0;
    }
  }
  lastBtnMotor = current;
}

void checkOvercurrent() {
  if (motorState == STOP) return;

  float mA = ina219.getCurrent_mA();

  if (mA >= OVERCURRENT_MA) {
    overCount++;
    Serial.print("[MOTOR] 과전류 ");
    Serial.print(overCount); Serial.print("/");
    Serial.print(TRIGGER_COUNT); Serial.print(" : ");
    Serial.print(mA, 1); Serial.println("mA");

    if (overCount >= TRIGGER_COUNT) {
      brakeStop();
      lastDir    = motorState;
      motorState = STOP;
      overCount  = 0;
      Serial.println("[MOTOR] 정지: OVERCURRENT");
      Serial.println("[MOTOR] 버튼을 눌러 반대방향으로 재시작");
    }
    return;
  }

  overCount = 0;
  unsigned long now = millis();
  if (now - lastPrintTime >= 200) {
    lastPrintTime = now;
    Serial.print(motorState == FORWARD ? "[MOTOR] 정방향 " : "[MOTOR] 역방향 ");
    Serial.print(mA, 1);
    Serial.println("mA, RUNNING");
  }
}

// ===== Setup / Loop =====
void setup() {
  pinMode(IN1,       OUTPUT);
  pinMode(IN2,       OUTPUT);
  pinMode(FAN_PIN,   OUTPUT);
  pinMode(BTN_L293D, INPUT_PULLUP);
  pinMode(PIN_PWM,   OUTPUT);
  pinMode(PIN_DIR,   OUTPUT);
  pinMode(BTN_MOTOR, INPUT_PULLUP);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(FAN_PIN, LOW);
  brakeStop();

  Serial.begin(9600);

  if (!ina219.begin()) {
    Serial.println("INA219 연결 실패!");
    while (1);
  }

  Serial.println("=== 초기화 완료 ===");
  Serial.println("[THERMO] 버튼: OFF→COOL→HEAT→OFF");
  Serial.println("[MOTOR] 버튼: 정방향↔역방향 토글, 과전류 시 정지");
}

void loop() {
  checkL293DButton();
  checkMotorButton();
  checkOvercurrent();
}