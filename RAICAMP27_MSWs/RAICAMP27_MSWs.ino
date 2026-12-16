#define PWM1 5
#define INA1 2
#define INB1 3
#define PWM2 6
#define INA2 4
#define INB2 7

#define MAX_PATH 100
#define numSensors 5
#define numSamplesPerSensor 4

#define SW 11

int pins[numSensors] = { A0,A1,A2,A3,A4};
int Max[numSensors] = { 600, 600, 600, 600, 600 };
int Min[numSensors] = { 300, 300, 300, 300, 300 };
long F[numSensors];

int Background = 0, last_value = 0;
int Error, Last_Error, Integral, LeftMotor, RightMotor, PowerMotor, Position;
int BaseSpeed;
float Kp, Kd;

char path[MAX_PATH], shortPATH[MAX_PATH];
int pathLength = 0, shortPathLength = 0;

bool w(int pin) { if (analogRead(pins[pin]) > 400 return true; return false; } //330 , 360 , 400 ,450
bool b(int pin) { if (analogRead(pins[pin]) < 400 return true; return false; } //330 , 360 ,400 ,450


void initt() {
  Serial.begin(9600);
  pinMode(PWM1, OUTPUT);
  pinMode(INA1, OUTPUT);
  pinMode(INB1, OUTPUT);
  pinMode(PWM2, OUTPUT);
  pinMode(INA2, OUTPUT);
  pinMode(INB2, OUTPUT);
  pinMode(SW,INPUT_PULLUP);
}

void setup() {
  initt();

  // viewSerial();
  // viewReadLineSerial();

  BaseSpeed = 100; Kp = 0.1; Kd = 0.35;
  while(digitalRead(SW) == 0)  delay(300);


  scanMaze();

  while(digitalRead(SW) == 0)  delay(300);

  runMazePATH();
}

void loop() {
  move(0, 0, 0);
}
