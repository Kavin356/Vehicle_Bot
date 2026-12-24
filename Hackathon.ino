#include <ESP8266WiFi.h>
#include <ThingSpeak.h>
#include <DHT.h>

// Wi-Fi Credentials
const char* ssid = "Gokulkavin";  
const char* password = "Gokul@356";  

// ThingSpeak API Key & Channel ID
unsigned long channelID = 2823436;
const char* apiKey = "N5UVWYE9W56PVM3T";

WiFiClient client;

// Sensor Pins
#define TRIG_PIN 6        // Ultrasonic Sensor Trigger
#define ECHO_PIN 7        // Ultrasonic Sensor Echo
#define DHTPIN 5          // Temperature Sensor Pin
#define DHTTYPE DHT11     // DHT Type
#define GAS_SENSOR A0     // MQ-135 Gas Sensor
#define VIBRATION_SENSOR 8 // Vibration Sensor (SW-420)
#define SPEED_SENSOR 2    // Speed Measurement (IR Sensor)

// Output Components
#define BUZZER 9
#define RED_LED 10
#define GREEN_LED 11

DHT dht(DHTPIN, DHTTYPE);

void setup() {
    Serial.begin(115200);   
    WiFi.begin(ssid, password);

    Serial.print("Connecting to Wi-Fi");
    while (WiFi.status() != WL_CONNECTED) {
        delay(1000);
        Serial.print(".");
    }
    Serial.println("\nConnected!");

    // Initialize ThingSpeak
    ThingSpeak.begin(client);

    // Initialize Sensors
    pinMode(TRIG_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);
    pinMode(GAS_SENSOR, INPUT);
    pinMode(VIBRATION_SENSOR, INPUT);
    pinMode(SPEED_SENSOR, INPUT);
    pinMode(BUZZER, OUTPUT);
    pinMode(RED_LED, OUTPUT);
    pinMode(GREEN_LED, OUTPUT);

    dht.begin();
}

void loop() {
    float distance = getDistance();
    float temperature = dht.readTemperature();
    int gasLevel = analogRead(GAS_SENSOR);
    int vibration = digitalRead(VIBRATION_SENSOR);
    int speed = digitalRead(SPEED_SENSOR) * 10; // Example speed calculation

    Serial.print("Distance: "); Serial.print(distance); Serial.println(" cm");
    Serial.print("Temperature: "); Serial.print(temperature); Serial.println(" °C");
    Serial.print("Gas Level: "); Serial.println(gasLevel);
    Serial.print("Speed: "); Serial.print(speed); Serial.println(" km/h");

    // Collision Alert
    if (distance < 20) {
        digitalWrite(RED_LED, HIGH);
        digitalWrite(BUZZER, HIGH);
    } else {
        digitalWrite(RED_LED, LOW);
        digitalWrite(BUZZER, LOW);
    }

    // Accident Detection
    if (vibration == HIGH) {
        Serial.println("Accident Detected! Sending Alert...");
        digitalWrite(RED_LED, HIGH);
        digitalWrite(BUZZER, HIGH);
    }

    // Send Data to ThingSpeak
    ThingSpeak.setField(1, distance);
    ThingSpeak.setField(2, temperature);
    ThingSpeak.setField(3, gasLevel);
    ThingSpeak.setField(4, speed);
    ThingSpeak.setField(5, vibration);

    int response = ThingSpeak.writeFields(channelID, apiKey);
    if (response == 200) {
        Serial.println("Data successfully sent to ThingSpeak!");
    } else {
        Serial.println("Failed to send data. Error code: " + String(response));
    }

    delay(15000); // ThingSpeak allows updates every 15 seconds
}

// Function to Measure Distance using Ultrasonic Sensor
float getDistance() {
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    long duration = pulseIn(ECHO_PIN, HIGH);
    float distance = duration * 0.034 / 2;
    return distance;
}

