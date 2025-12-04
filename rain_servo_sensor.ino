#include <Servo.h>

// Pin Definitions
#define RAIN_SENSOR_AO A0      // Analog output pin (rain intensity)
#define RAIN_SENSOR_DO 7       // Digital output pin (rain detection)
#define SERVO_PIN 9            // Servo PWM control pin
#define BUZZER_PIN 8           // Buzzer output pin
#define LED_PIN 13             // LED indicator pin

// Threshold for rain detection (analog value)
#define RAIN_THRESHOLD 250


Servo myServo;

void setup() {
    
    pinMode(RAIN_SENSOR_AO, INPUT);
    pinMode(RAIN_SENSOR_DO, INPUT);
    pinMode(BUZZER_PIN, OUTPUT);
    pinMode(LED_PIN, OUTPUT);
    
    
    myServo.attach(SERVO_PIN);
    myServo.write(45);  
    
    
    Serial.begin(9600);
    
    
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
    
    Serial.println("System initialized!");
}

void loop() {

    int analogValue = analogRead(RAIN_SENSOR_AO);
    int digitalValue = digitalRead(RAIN_SENSOR_DO);
    
    // Print sensor data
    Serial.print("Analog: ");
    Serial.print(analogValue);
    Serial.print("  Digital: ");
    Serial.println(digitalValue);
    
    if (analogValue < RAIN_THRESHOLD || digitalValue == LOW) {
        rainDetected();
    } else {
        noRain();
    }
    
    delay(1000);
}

void rainDetected() {
    // Activate alarm and LED
    digitalWrite(BUZZER_PIN, HIGH);
    digitalWrite(LED_PIN, HIGH);
    
    Serial.println("RAIN DETECTED!");
    
    
    int currentPos = myServo.read();
    for (int pos = currentPos; pos <= 160; pos++) {
        myServo.write(pos);
        delay(15);
    }
}

void noRain() {
    
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
    
    Serial.println("No rain detected");
    
    
    int currentPos = myServo.read();
    for (int pos = currentPos; pos >= 45; pos--) {
        myServo.write(pos);
        delay(15);
    }
}