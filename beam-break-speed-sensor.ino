const int sensor = A0;
bool isFirstStartTime = true;
bool isFirstEndTime = false;
unsigned long startTime;
unsigned long endTime;
unsigned long changeInTime; // microseconds
float distance = 0; // meters
float speed; // m/s

void setup() {
  Serial.begin(2000000);
}

void loop() {
  Serial.print("0 1000 "); // for serial plotter
  Serial.print(speed);
  Serial.print(" ");
  Serial.print(analogRead(sensor));
  Serial.print(" ");
  Serial.print(distance);
  Serial.print(" ");
  Serial.println(changeInTime);
  getDistance();
  getTime();
  displaySpeed();
}

void getDistance() {
  distance = 0.01;
}

void getTime() {
  // the first time sensor goes from high to low (covered), start timer
  if (analogRead(sensor) < 500 && isFirstStartTime == true) {
    startTime = micros();
    isFirstStartTime = false;
    isFirstEndTime = true;
  }
  // the first time sensor goes from low back to high (uncovered), stop timer
  if (analogRead(sensor) > 500 && isFirstEndTime == true) {
    endTime = micros();
    changeInTime = endTime - startTime;
    isFirstStartTime = true;
    isFirstEndTime = false;
  }
}

void displaySpeed() {
  speed = 1000000 * distance / changeInTime;
}