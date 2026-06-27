const int led1 = 5;
const int led2 = 6;
const int led3 = 9;
const int led4 = 10;

const int ldrPin = A0;

const int trigPin = 3;
const int echoPin = 4;

int dayThreshold = 500;
int nightThreshold = 400;

// 🔧 Improved detection range
int distanceLimit = 60;   // increased
int minDistance = 2;      // allow closer objects

unsigned long lastDetectionTime = 0;
const unsigned long holdTime = 4000;

bool isNight = false;

void setup() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(led4, OUTPUT);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Serial.begin(9600);
}

long getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) return -1;  // no signal

  return duration * 0.034 / 2;
}

void setBrightness(int value) {
  analogWrite(led1, value);
  analogWrite(led2, value);
  analogWrite(led3, value);
  analogWrite(led4, value);
}

void loop() {
  int lightValue = analogRead(ldrPin);
  long distance = getDistance();

  Serial.print("LDR: ");
  Serial.print(lightValue);
  Serial.print(" | Distance: ");
  Serial.println(distance);

  // 🌗 Day/Night logic
  if (lightValue > dayThreshold) {
    isNight = false;
  } else if (lightValue < nightThreshold) {
    isNight = true;
  }

  if (!isNight) {
    setBrightness(0);
  } 
  else {
   
    if (distance != -1 && distance > minDistance && distance < distanceLimit) {
      lastDetectionTime = millis();
      Serial.println("Vehicle DETECTED");
    }

    // ⏳ Hold FULL
    if (millis() - lastDetectionTime < holdTime) {
      setBrightness(255);
    } else {
      setBrightness(20);  // DIM
    }
  }

  delay(500); // faster response
}