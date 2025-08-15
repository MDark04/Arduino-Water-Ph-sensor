/* Fill-in information from Blynk Device Info here */
#define BLYNK_TEMPLATE_ID "TMPL63tI2yNZO"
#define BLYNK_TEMPLATE_NAME "Final Project PH Air"
#define BLYNK_AUTH_TOKEN "YrTN13ZH171CEeNDz_qKRsV2NguBdWUk"
/* Comment this out to disable prints and save space */
#define BLYNK_PRINT Serial


#include <ESP8266_Lib.h>
#include <BlynkSimpleShieldEsp8266.h>
#include <SoftwareSerial.h>

// Your WiFi credentials.
char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "realme 3";
char pass[] = "sans1506";

// or Software Serial on Uno, Nano...
SoftwareSerial EspSerial(2, 3); // RX, TX

// Your ESP8266 baud rate:
#define ESP8266_BAUD 115200
ESP8266 wifi(&EspSerial);

// Variables for pH sensor
unsigned int pH_Value = 0;
float Voltage = 0.0;

void setup()
{
  // Initialize Serial Monitor
  Serial.begin(115200);

  // Initialize ESP8266
  EspSerial.begin(ESP8266_BAUD);
  delay(10);

  //Blynk.begin(auth, wifi, ssid, pass);
  // You can also specify server:
  Blynk.begin(auth, wifi, ssid, pass, "blynk.cloud", 80);
  //Blynk.begin(BLYNK_AUTH_TOKEN, wifi, ssid, pass, IPAddress(192,168,1,100), 8080);

  // Configure pin mode
  pinMode(2, INPUT);
}

void loop()
{
  Blynk.run();

  // Read and calculate pH
  pH_Value = 0;
  for (int test_cycle = 1; test_cycle <= 10; test_cycle++) {
    pH_Value = pH_Value + analogRead(A0);
    delay(10);
  }
  float analog = (float)pH_Value / 10.0;
  Voltage = analog * (5.0 / 1023.0);

  // Display data on Serial Monitor
  Serial.print("Tegangan Analog= ");
  Serial.print(Voltage);
  Serial.print(" _ ");
  float calibration_value = 21.34 - 0.1; // Calibration adjustment
  float ph_act = -5.70 * Voltage + calibration_value;
  Serial.print("pH= ");
  Serial.println(ph_act);

  // Send data to Blynk (Virtual Pin V0 for pH value)
  Blynk.virtualWrite(V0, ph_act);

  // Add a small delay to avoid flooding the network
  delay(500);

}
