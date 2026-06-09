// PIN MAP

// controle de velocidade PWM - analog signal
const uint8_t PIN_SPEED_RIGHT = 5;  // ENA
const uint8_t PIN_SPEED_LEFT  = 3;  // ENB

// control de direção dos motores H L298N
const uint8_t PIN_MOTOR_RIGHT_FWD = 8;  // IN1
const uint8_t PIN_MOTOR_RIGHT_REV = 9;  // IN2
const uint8_t PIN_MOTOR_LEFT_FWD  = 11; // IN3
const uint8_t PIN_MOTOR_LEFT_REV  = 10; // IN4

// sensors 
const uint8_t PIN_SENSOR_LEFT  = 7;
const uint8_t PIN_SENSOR_RIGHT = 6;

const uint8_t BASE_SPEED = 80; 
// Init
void setup() {
  // configuração dos pinos de saída
  pinMode(PIN_SPEED_RIGHT, OUTPUT);
  pinMode(PIN_SPEED_LEFT, OUTPUT);
  pinMode(PIN_MOTOR_RIGHT_FWD, OUTPUT);
  pinMode(PIN_MOTOR_RIGHT_REV, OUTPUT);
  pinMode(PIN_MOTOR_LEFT_FWD, OUTPUT);
  pinMode(PIN_MOTOR_LEFT_REV, OUTPUT);

  // setup dos pinos de entrada sensors
  pinMode(PIN_SENSOR_LEFT, INPUT);
  pinMode(PIN_SENSOR_RIGHT, INPUT);

  // def a velocidade inicial do chassi
  setRobotSpeed(BASE_SPEED);
}

// loop Principal de Controle

void loop() {
  // read dos sensores bools
  bool isLeftOnBlack = digitalRead(PIN_SENSOR_LEFT);
  bool isRightOnBlack = digitalRead(PIN_SENSOR_RIGHT);

  // tree
  if (!isLeftOnBlack && !isRightOnBlack) {
    moveForward();
  } 
  else if (isLeftOnBlack && !isRightOnBlack) {
    turnLeft();
  } 
  else if (!isLeftOnBlack && isRightOnBlack) {
    turnRight();
  } 
  else {
    stopRobot();
  }
}

// functions de controle de movimento

void setRobotSpeed(uint8_t speed) {
  analogWrite(PIN_SPEED_RIGHT, speed);
  analogWrite(PIN_SPEED_LEFT, speed);
}

void moveForward() {
  digitalWrite(PIN_MOTOR_RIGHT_FWD, HIGH);
  digitalWrite(PIN_MOTOR_RIGHT_REV, LOW);
  digitalWrite(PIN_MOTOR_LEFT_FWD, HIGH);
  digitalWrite(PIN_MOTOR_LEFT_REV, LOW);
}

void turnLeft() {
  digitalWrite(PIN_MOTOR_RIGHT_FWD, HIGH);
  digitalWrite(PIN_MOTOR_RIGHT_REV, LOW);
  digitalWrite(PIN_MOTOR_LEFT_FWD, LOW);
  digitalWrite(PIN_MOTOR_LEFT_REV, HIGH);
}

void turnRight() {
  digitalWrite(PIN_MOTOR_RIGHT_FWD, LOW);
  digitalWrite(PIN_MOTOR_RIGHT_REV, HIGH);
  digitalWrite(PIN_MOTOR_LEFT_FWD, HIGH);
  digitalWrite(PIN_MOTOR_LEFT_REV, LOW);
}

void stopRobot() {
  digitalWrite(PIN_MOTOR_RIGHT_FWD, LOW);
  digitalWrite(PIN_MOTOR_RIGHT_REV, LOW);
  digitalWrite(PIN_MOTOR_LEFT_FWD, LOW);
  digitalWrite(PIN_MOTOR_LEFT_REV, LOW);
}