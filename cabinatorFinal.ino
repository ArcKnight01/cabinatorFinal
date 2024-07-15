//variables:
#include <Servo.h>
Servo motor1servo;
Servo motor2servo;

//declare pins
int ledPin = LED_BUILTIN;
int sensorPin = A0;
int sensorPin2 = A1;
int motor1 = 13;
int motor2 = 12;

//OTHER
int sensorValue = 0;
int sensorValue2 = 0;
int sensorMax = 0;
int sensorMax2 = 0;
int sensorMin = 1500;
int sensorMin2 = 1500;
int sensorNorm;
int sensorNorm2;
unsigned int baudRate = 9600;
unsigned long duration;
int deadbandRange = 20;

void setVelocity(double leftvelocity, double rightvelocity) {
  leftvelocity *= -1;
  motor1servo.writeMicroseconds(map(leftvelocity, -100, 100, 670, 2330));
  motor2servo.writeMicroseconds(map(rightvelocity, -100, 100, 670, 2330));
}

void setup() {
  TCCR1B = TCCR1B & 0b11111000 | 0x04; // PWM Freq. at 122Hz
  // put your setup code here, to run once:
  //initialize serial monitor/plotter
  Serial.begin(baudRate);

  //initialize pins
  pinMode(ledPin, OUTPUT);

  motor1servo.attach(motor1);
  motor2servo.attach(motor2);

  pinMode(sensorPin, INPUT);
  setVelocity(0, 0);
  delay(100);
}

void loop() {
  // put your main code here, to run repeatedly:
  //  digitalWrite(ledPin, HIGH);
  //  sensorValue = analogRead(sensorPin);
  delay(3);
  sensorValue = pulseIn(sensorPin, HIGH);
  sensorValue2 = pulseIn(sensorPin2, HIGH);
  if (sensorValue > sensorMax) {
    if (sensorValue < 3000) {
      sensorMax = sensorValue;
    }
  }
  if (sensorValue < sensorMin) {
    sensorMin = sensorValue;
  }
  sensorNorm = (sensorMin + sensorMax) / 2;

  if (sensorValue2 > sensorMax2) {
    if (sensorValue2 < 3000) {
      sensorMax2 = sensorValue2;
    }
  }
  if (sensorValue2 < sensorMin2) {
    sensorMin2 = sensorValue2;
  }
  sensorNorm2 = (sensorMin2 + sensorMax2) / 2;

  //  Serial.println(sensorNorm);
  int joystick1 = map(sensorValue, sensorMin, sensorMax, -100, 100);
  if ((joystick1 < deadbandRange ) && (joystick1 > (-1) * (deadbandRange))) {
    joystick1 = 0;
  }
  int joystick2 = map(sensorValue2, sensorMin2, sensorMax2, -100, 100);
  if ((joystick2 < deadbandRange ) && (joystick2 > (-1) * (deadbandRange))) {
    joystick2 = 0;
  }

  Serial.print(joystick1);
//Serial.print(sensorValue);
  Serial.print("\t");
//  Serial.print(sensorValue2);
  Serial.print(joystick2);
  Serial.print("\n");
  setVelocity(joystick1, joystick2);
//  int count = 0;
//  while (false) {
//    //    Serial.print("hold down calibrate\n");
//    delay(1000 * 5);
//    //    Serial.print("calibrating\n");
//    count = 0;
//    //    while (true) {
//    delay(3);
//    //      Serial.print("fullFwd\n");
//    setVelocity(100, 100);
//    count++;
//    if (count == 1001) {
//      break;
//    }
//  }
//  count = 0;
//  while (true) {
//    //      Serial.print("fullRev\n");
//    delay(3);
//    setVelocity(-100, -100);
//    count++;
//    if (count == 1001) {
//      break;
//    }
//  }
//  //    Serial.print("Done!");
//  setVelocity(0, 0);
//  delay(5000);
////  break;
//  //  }
//  setVelocity(20, 20);
//


  //now that we have the values for the joystick 1 and joystick 2 position, map them to values that work for the motors.
  //  int motor1value = map(joystick1, -100, 100, -255, 255);
  //  int motor2value = map(joystick2, -100, 100, -255, 255);
  //
  //  //  motor1value = 200; motor2value = 200;
  //  motor1value = constrain(motor1value, -255, 255);
  //  motor2value = constrain(motor2value, -255, 255);
  //
  //  float motor1filt = rc_filt(motor1value);
  //  float motor2filt = rc_filt2(motor2value);
  //
  //
  //  analogWrite(motor1, motor1filt);
  //  analogWrite(motor2, motor2filt);
  //  motor1servo.write(map(motor1value, -255, 255, 80, 100));
  //
  //  motor1servo.write(map(motor1value, -255, 255, 80, 100));
  //  if (motor1value > 100) {
  //    motor1servo.write(110);
  //
  //  } else if (motor1value < -100) {
  //    motor1servo.write(70);
  //  }
  //  else {
  //    motor1servo.write(90);
  //  }
  //
  //  if (motor2value > 100) {
  //    motor2servo.write(70);
  //
  //  } else if (motor2value < -100) {
  //    motor2servo.write(70);
  //  }
  //  else {
  //    motor2servo.write(110);
  //  }



  //
  //  Serial.print("j1: ");
  //  Serial.print(joystick1);
  //  Serial.print("\t\tj2: ");
  //  Serial.print(joystick2);
  //  Serial.print("\t\tm1: ");
  //  Serial.print(motor1value);
  //  Serial.print("\t\tm2: ");
  //  Serial.print(motor2value);
  //  Serial.print("\t\tval1: ");
  //  Serial.print(motor1filt);
  //  Serial.print("\t\tval2: ");
  //  Serial.println(motor2filt);
  //  delay(10);
}




/*
  Servo leftJagController;
  Servo rightJagController;
  int leftJagPin = 10;
  int rightJagPin = 11;

  void setup() {
  leftJagController.attach(leftJagPin);
  rightJagController.attach(rightJagPin);
  Serial.begin(57600);
  } // the loop routine runs over and over again forever:
  void loop() {
  while (Serial.available()) {
    delay(3);
    //delay to allow buffer to fill
    if (Serial.available() > 0) {
      char c = Serial.read();
      //gets one byte from
      //serial buffer
      //IMPORTANT: commands are space delimited, there
      //are no \r\n in the stream from the laptop (makes
      //it easier to work with manually from the serial
      //monitor
      if (c == ' ') {
        commandString[currentChar] = '\0';
        processCommand(commandString);
        currentChar = 0;
      } else {
        commandString[currentChar++] = c;
      }
    }
  }
  }
  //assumes command over serial port like: //l:150 //r:250 //the range is 100 to 300, subtract 200 to get -100 to //100, since we don't want to deal with the negative sign //and want 3 characters, so range is adjusted to 100 to //300
  void ProcessCommand (char *command) {
  if (command[0] == 'l') {
    //left
    int velocity = GetVelocity(command);
    velocity -= 200;
    leftJagController.writeMicroseconds(map(velocity, -100, 100, 670, 2330));
  } else if (command[1] == 'r') {
    //right
    int velocity = GetVelocity(command);
    velocity -= 200;
    rightJagController.writeMicroseconds(map(velocity, -100, 100, 670, 2330));
  }
  }

  int GetVelocity(char *command) {
  char velocity [4];
  velocity[0] = command[2];
  velocity[1] = command[3];
  velocity[2] = command[4];
  velocity[3] = '\0';
  return atoi(velocity);
  }
  }
  }

  /*
  //int RawData;
  //float SmoothData;
  //float SmoothData2;
  //
  //float LPF_Beta = 0.025; // 0<ß<1
  //
  //float rc_filt(int _RawData) {
  //  // LPF: Y(n) = (1-ß)*Y(n-1) + (ß*X(n))) = Y(n-1) - (ß*(Y(n-1)-X(n)));
  //
  //  // Function that brings Fresh Data into RawData
  //  RawData = _RawData;
  //  SmoothData = SmoothData - (LPF_Beta * (SmoothData - RawData));
  //  float Output = SmoothData;
  //  return (Output);
  //}
  //
  //float rc_filt2(int _RawData) {
  //  // LPF: Y(n) = (1-ß)*Y(n-1) + (ß*X(n))) = Y(n-1) - (ß*(Y(n-1)-X(n)));
  //
  //  // Function that brings Fresh Data into RawData
  //  RawData = _RawData;
  //  SmoothData2 = SmoothData2 - (LPF_Beta * (SmoothData2 - RawData));
  //  float Output = SmoothData2;
  //  return (Output);
  //

*/
