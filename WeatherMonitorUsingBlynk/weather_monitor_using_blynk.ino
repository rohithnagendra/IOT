#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <DHT.h>

#define BLYNK_PRINT Serial
#define BLYNK_TEMPLATE_ID "TMPL3KZc1ww3N"
#define BLYNK_DEVICE_NAME "weather monitor"
char auth[] = "test";

char ssid[] = "xyz"; // Enter your WiFi name
char pass[] = "xyz";    // Enter your WiFi password

#define DHTPIN 2   // D4 - GPIO 2 // Define the pin where your DHT11 is connected
#define DHTTYPE DHT11 // Define the type of DHT sensor you're using

DHT dht(DHTPIN, DHTTYPE);
BlynkTimer timer;

void setup() {
  Serial.begin(9600);
  Blynk.begin(auth, ssid, pass);
  // You can also specify server:
  //Blynk.begin(auth, ssid, pass, "blynk-cloud.com", 8442);
  //Blynk.begin(auth, ssid, pass, IPAddress(192,168,1,100), 8442);
  dht.begin();
  timer.setInterval(1000L, sendSensor);

}


void sendSensor()
{
  float h = dht.readHumidity();
  float t = dht.readTemperature(); // or dht.readTemperature(true) for Fahrenheit
 
  if (isnan(h) || isnan(t)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }
  // You can send any value at any time.
  // Please don't send more that 10 values per second.
  Blynk.virtualWrite(V5, t);
  Blynk.virtualWrite(V6, h);
}

void loop() {
  Blynk.run();
  timer.run();
  delay(2000); // Delay between sensor readings
}
