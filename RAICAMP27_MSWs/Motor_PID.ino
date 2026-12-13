void FF(long time) {
  move(35, 35, time);
}

void LL(long time) {
  FF(time);
  move(-40, 30, 50);
  Read(F);
  while (F[0] < 100) {
    move(-40, 30, 0); Read(F);
  }
  pidTime(BaseSpeed, Kp, Kd, 200);
}

void RR(long time) {
  FF(time);
  move(30, -40, 50);
  Read(F);
  while (F[4] < 100) {
    move(30, -40, 0); Read(F);
  }
  pidTime(BaseSpeed, Kp, Kd, 200);
}

void Uturn() {
  move(-40, 30, 50);
  Read(F);
  while (F[0] < 100) {
    move(-40, 30, 0); Read(F);
  }
  pidTime(BaseSpeed, Kp, Kd, 200);
}

void motor(int powL, int powR) {
  powL = constrain(powL, -100, 100);
  powR = constrain(powR, -100, 100);

  powL = (powL * 255) / 100;
  powR = (powR * 255) / 100;

  if (powL > 0) {
    digitalWrite(INA1, HIGH);
    digitalWrite(INB1, LOW);
    analogWrite(PWM1, powL);
  } else if (powL == 0) {
    digitalWrite(INA1, HIGH);
    digitalWrite(INB1, HIGH);
    analogWrite(PWM1, 255);
  } else {
    digitalWrite(INA1, LOW);
    digitalWrite(INB1, HIGH);
    analogWrite(PWM1, -powL);
  }

  if (powR > 0) {
    digitalWrite(INA2, HIGH);
    digitalWrite(INB2, LOW);
    analogWrite(PWM2, powR);
  } else if (powR == 0) {
    digitalWrite(INA2, HIGH);
    digitalWrite(INB2, HIGH);
    analogWrite(PWM2, 0);
  } else {
    digitalWrite(INA2, LOW);
    digitalWrite(INB2, HIGH);
    analogWrite(PWM2, -powR);
  }
}

void move(int powL, int powR, long time) {
  motor(powL, powR); delay(time);
}

void pid(int BaseSpeed, float Kp, float Kd) {
  Position = ReadLine(F);
  Error = Position - 2000;
  PowerMotor = (Kp * Error) + (Kd * (Error - Last_Error));
  Last_Error = Error;
  LeftMotor = BaseSpeed + PowerMotor;
  RightMotor = BaseSpeed - PowerMotor;
  if (LeftMotor > BaseSpeed + (BaseSpeed * 0.88)) LeftMotor = BaseSpeed + (BaseSpeed * 0.88);
  if (LeftMotor <= 0) LeftMotor = -15;
  if (RightMotor > BaseSpeed + (BaseSpeed * 0.88)) RightMotor = BaseSpeed + (BaseSpeed * 0.88);
  if (RightMotor <= 0) RightMotor = -15;
  move(LeftMotor, RightMotor, 0);
}

void pidTime(int BaseSpeed, float Kp, float Kd, long Time) {
  unsigned long Start = millis();
  while (millis() - Start < Time) pid(BaseSpeed, Kp, Kd);
  move(0, 0, 0);
}