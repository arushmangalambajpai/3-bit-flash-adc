const int dataPins[8] = {6, 7, 8, 9, 10, 11, 12, 13}; // Digital output pins
const int outputPins[3] = {2, 3, 4}; // Pins for reading 3-bit digital value

void setup() {
  Serial.begin(9600);
  // Set dataPins as OUTPUT
  for (int i = 0; i < 8; i++) {
    pinMode(dataPins[i], OUTPUT);
  }
  // Set outputPins as INPUT_PULLUP
  for (int i = 0; i < 3; i++) {
    pinMode(outputPins[i], INPUT_PULLUP);
  }
}

void loop() {
  // Wait until data is available in the serial buffer
  while (Serial.available() == 0);
  
  // Read the 8-bit binary value from the serial monitor
  byte binaryValue = Serial.parseInt();
  
  // Set the digital output on pins 6 to 13 based on the received data
  for (int i = 0; i < 8; i++) {
    digitalWrite(dataPins[i], bitRead(binaryValue, i));
  }

  // Wait for 0.5 seconds
  delay(500);

  // Read the 3-bit digital value from pins 2 to 4
  int outputValue = 0;
  for (int i = 0; i < 3; i++) {
    outputValue |= digitalRead(outputPins[i]) << i;
  }

  // Print the 3-bit digital value to the serial monitor
  Serial.print("Output Value: ");
  Serial.println(outputValue);

  // Wait for a moment before reading the next data
  delay(1000);
}

