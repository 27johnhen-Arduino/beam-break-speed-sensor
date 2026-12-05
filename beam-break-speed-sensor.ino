const int sensor = A0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  Serial.print("0 1000 "); // for serial plotter
  Serial.println(analogRead(sensor));
}
