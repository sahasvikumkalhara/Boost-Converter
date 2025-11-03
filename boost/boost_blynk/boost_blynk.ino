const int pwmPin = 9; // PWM pin for MOSFET control
const int feedbackPin = A0; // Analog pin for voltage feedback
int pwmValue = 128; // Starting PWM value (50% duty cycle)
const int desiredVoltage = 48; // Desired output voltage
float feedbackVoltage;

void setup() {
  Serial.begin(9600);

  pinMode(pwmPin, OUTPUT);
  analogWrite(pwmPin, pwmValue);
  
}
void loop() {
  // Read the feedback voltage (scaled down by the voltage divider)
  feedbackVoltage = analogRead(feedbackPin) * (48.0 / (1023.0 * 16.0)); // 16 is the ratio for the voltage divider
  Serial.println(feedbackVoltage);
  // Adjust the PWM to regulate the voltage
  if (feedbackVoltage < desiredVoltage) {
    pwmValue++;
  } else if (feedbackVoltage > desiredVoltage) {
    pwmValue--;
  }

  // Constrain the PWM value between 0 and 255
  pwmValue = constrain(pwmValue, 0, 255);
  analogWrite(pwmPin, pwmValue); // Adjust PWM duty cycle

  delay(100); // Small delay for stability
}
