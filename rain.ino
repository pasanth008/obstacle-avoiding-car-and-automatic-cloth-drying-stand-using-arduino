#define RAIN_SENSOR_AO A0     // Analog output pin
#define RAIN_SENSOR_DO 7      // Digital output pin
#define BUZZER 8
#define LED 13

void setup() {
    pinMode(RAIN_SENSOR_AO, INPUT);
    pinMode(RAIN_SENSOR_DO, INPUT);
    pinMode(BUZZER, OUTPUT);
    pinMode(LED, OUTPUT);
    Serial.begin(9600);
}

void loop() {
    int analogValue = analogRead(RAIN_SENSOR_AO);
    int digitalValue = digitalRead(RAIN_SENSOR_DO);
    
    Serial.print("AO: ");
    Serial.print(analogValue);
    Serial.print("  DO: ");
    Serial.println(digitalValue);
    
    // Conditions to turn ON buzzer and LED
    // AO less than 350 or DO = LOW means rain detected
    if (analogValue < 350 || digitalValue == LOW) {
        digitalWrite(BUZZER, HIGH);
        digitalWrite(LED, HIGH); 
    } else {
        digitalWrite(BUZZER, LOW);
        digitalWrite(LED, LOW);
    }
    delay(1000);
}
