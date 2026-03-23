#include <LiquidCrystal.h>
#include <DHT.h>

#define DHTPIN A1
#define DHTTYPE DHT11
#define GAS_PIN A2
#define BUZZER_PIN 3

LiquidCrystal lcd(8, 9, 4, 5, 6, 7);
DHT dht(DHTPIN, DHTTYPE);

int currentScreen = 0;
const int screenCount = 3;

float temperature = NAN;
float humidity = NAN;
int gasValue = 0;

float minTemp = 999.0;
float maxTemp = -999.0;

unsigned long lastSensorRead = 0;
unsigned long lastDisplayUpdate = 0;
unsigned long lastButtonRead = 0;

const unsigned long sensorInterval = 2000;
const unsigned long displayInterval = 300;
const unsigned long buttonInterval = 120;

const int gasThreshold = 400;
const float tempThreshold = 30.0;

unsigned long lastBeep = 0;
bool buzzerState = false;

enum Button {
  BTN_NONE,
  BTN_RIGHT,
  BTN_UP,
  BTN_DOWN,
  BTN_LEFT,
  BTN_SELECT
};

void setup() {
  lcd.begin(16, 2);
  dht.begin();
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  lcd.setCursor(0, 0);
  lcd.print("Env Monitor");
  lcd.setCursor(0, 1);
  lcd.print("Start...");
  delay(1200);
  lcd.clear();
}

void loop() {
  unsigned long now = millis();

  if (now - lastSensorRead >= sensorInterval) {
    lastSensorRead = now;
    readSensors();
    updateMinMax();
  }

  if (now - lastButtonRead >= buttonInterval) {
    lastButtonRead = now;
    handleButtons();
  }

  checkAlarms();

  if (now - lastDisplayUpdate >= displayInterval) {
    lastDisplayUpdate = now;
    updateDisplay();
  }
}

void readSensors() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  if (!isnan(t)) {
    temperature = t;
  }

  if (!isnan(h)) {
    humidity = h;
  }

  gasValue = analogRead(GAS_PIN);
}

void updateMinMax() {
  if (!isnan(temperature)) {
    if (temperature < minTemp) minTemp = temperature;
    if (temperature > maxTemp) maxTemp = temperature;
  }
}

void handleButtons() {
  Button btn = readButton();
  static Button lastButton = BTN_NONE;

  if (btn != BTN_NONE && lastButton == BTN_NONE) {
    if (btn == BTN_RIGHT) {
      currentScreen++;
      if (currentScreen >= screenCount) currentScreen = 0;
    }
    else if (btn == BTN_LEFT) {
      currentScreen--;
      if (currentScreen < 0) currentScreen = screenCount - 1;
    }
    else if (btn == BTN_SELECT) {
      if (!isnan(temperature)) {
        minTemp = temperature;
        maxTemp = temperature;
      }
    }
  }

  lastButton = btn;
}

Button readButton() {
  int adc = analogRead(A0);

  if (adc > 1000) return BTN_NONE;
  if (adc < 50)   return BTN_RIGHT;
  if (adc < 200)  return BTN_UP;
  if (adc < 400)  return BTN_DOWN;
  if (adc < 600)  return BTN_LEFT;
  if (adc < 800)  return BTN_SELECT;

  return BTN_NONE;
}

void checkAlarms() {
  bool tempAlarm = (!isnan(temperature) && temperature > tempThreshold);
  bool gasAlarm = (gasValue > gasThreshold);

  if (tempAlarm || gasAlarm) {
    if (millis() - lastBeep > 300) {
      lastBeep = millis();
      buzzerState = !buzzerState;
      digitalWrite(BUZZER_PIN, buzzerState);
    }
  } else {
    buzzerState = false;
    digitalWrite(BUZZER_PIN, LOW);
  }
}

void updateDisplay() {
  switch (currentScreen) {
    case 0:
      showTempHumidity();
      break;

    case 1:
      showAirQuality();
      break;

    case 2:
      showMinMax();
      break;
  }
}

void showTempHumidity() {
  lcd.setCursor(0, 0);
  if (isnan(temperature)) {
    lcd.print("Temp: ---.- C   ");
  } else {
    lcd.print("Temp:");
    lcd.print(temperature, 1);
    lcd.print((char)223);
    lcd.print("C   ");
  }

  lcd.setCursor(0, 1);
  if (isnan(humidity)) {
    lcd.print("Wilg: --- %    ");
  } else {
    lcd.print("Wilg:");
    lcd.print(humidity, 0);
    lcd.print("%     ");
  }
}

void showAirQuality() {
  lcd.setCursor(0, 0);
  lcd.print("Gaz:");
  lcd.print(gasValue);
  lcd.print("       ");

  lcd.setCursor(0, 1);
  if (gasValue > gasThreshold) {
    lcd.print("Status: ALERT  ");
  } else {
    lcd.print("Status: OK     ");
  }
}

void showMinMax() {
  lcd.setCursor(0, 0);
  if (minTemp > 900) {
    lcd.print("Tmin: ---.- C  ");
  } else {
    lcd.print("Tmin:");
    lcd.print(minTemp, 1);
    lcd.print((char)223);
    lcd.print("C   ");
  }

  lcd.setCursor(0, 1);
  if (maxTemp < -900) {
    lcd.print("Tmax: ---.- C  ");
  } else {
    lcd.print("Tmax:");
    lcd.print(maxTemp, 1);
    lcd.print((char)223);
    lcd.print("C   ");
  }
}