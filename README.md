# Stacja-meteorologiczna-z-czujnikiem-dymu-
Prosty projekt systemu wbudowanego na Arduino, który mierzy temperaturę, wilgotność i poziom gazu/dymu, a wyniki pokazuje na wyświetlaczu LCD. Dodatkowo jest obsługa przycisków i prosty alarm dźwiękowy.

Projekt zrobiłem głównie żeby poćwiczyć:

pracę z czujnikami
obsługę wyświetlacza
przyciski (menu)
organizację kodu
Co robi
mierzy temperaturę i wilgotność (DHT11)
odczytuje poziom gazu/dymu (czujnik MQ – analogowo)
pokazuje dane na LCD 16x2
ma kilka ekranów przełączanych przyciskami
zapisuje min/max temperatury
uruchamia buzzer przy przekroczeniu progu
Ekrany

Są 3 widoki:

1. Dane bieżące

Temp: 24.7C
Wilg: 37%

2. Gaz

Gaz: 320
Status: OK / ALERT

3. Min / Max

Tmin: 21.2C
Tmax: 25.8C

Sterowanie
LEFT / RIGHT → zmiana ekranu
SELECT → reset min/max
Podłączenie

DHT11

VCC → 5V
GND → GND
DATA → A1

(jeśli to wersja bez modułu → rezystor 10k między 5V a DATA)

Czujnik gazu (MQ)

VCC → 5V
GND → GND
AO → A2

Buzzer

→ D3
– → GND

LCD shield jest po prostu wpięty w Arduino.

Jak działa kod

Starałem się nie robić wszystkiego w loop(), tylko podzielić na funkcje:

odczyt czujników
obsługa przycisków
aktualizacja wyświetlacza
logika alarmów

Dzięki temu łatwiej to ogarnąć i coś zmienić później.

Ograniczenia
DHT11 jest mało dokładny
czujnik MQ nie jest skalibrowany, więc pokazuje raczej „poziom” niż konkretne wartości
wyniki są OK do demonstracji, ale nie do dokładnych pomiarów
Co można poprawić
lepszy czujnik (np. BME280)
zapis danych
komunikacja z PC albo WiFi
lepsze filtrowanie odczytów

Jak uruchomić
Podłącz wszystko jak wyżej
Zainstaluj biblioteki:
DHT (Adafruit)
Adafruit Unified Sensor
Wgraj kod
Poczekaj chwilę aż czujniki się ustabilizują
