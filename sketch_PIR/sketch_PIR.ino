int PIR_Pin = 13;               // sets PIR sensor output pin as GPIO 35
int DelayPeriod = 1000;    // sets DelayPeriod for pausing the program as 1000 ms

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);                // opens serial port, and sets baud rate as 115200 bps
  pinMode(PIR_Pin, INPUT);     // sets PIR_Pin as an Input 
}

void loop() {
  // put your main code here, to run repeatedly:
  // If motion is detected (PIR_Pin==HIGH), do the following:
  if (digitalRead(PIR_Pin) == HIGH) {
    Serial.println("Motion detected!");   // prints data to the serial port
  } else {
    Serial.println("Nothing!");                // prints data to the serial port
  }
  delay(DelayPeriod);                            // Pauses the program for DelayPeriod ms
}