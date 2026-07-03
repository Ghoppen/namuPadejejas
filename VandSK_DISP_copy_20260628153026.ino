#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <WiFi.h> //wifi
#include <Preferences.h>
#define LED_BUILTIN 2
#define SENSOR  27
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET     -1 // Reset pin # (or -1 if sharing ESP32 reset pin)
  // Nuskaito išsaugotą reikšmę paleidžiant sistemą
  //EEPROM.get(adresas, flowRate); 
unsigned long oldTime;
int adresas = 0;
float flowRate;
long currentMillis = 0;
long previousMillis = 0;
int interval = 1000;
boolean ledState = LOW;
float calibrationFactor = 4.5;
volatile byte pulseCount;
byte pulse1Sec = 0;
unsigned int flowMilliLitres;
unsigned long totalMilliLitres;
int rssi = 0;
const char* ssid     = "5G 1804"; //wifi
const char* password = "123456987";//wifi
void IRAM_ATTR pulseCounter(){
  pulseCount++;
 
}

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

Preferences preferences;

// Simulated variable that changes in your code
int currentInteger = 42; 

void saveIfChanged(int newValue) {
  // 1. Open the storage namespace
  preferences.begin("my-app", false);
  
  // 2. Read the currently stored value (default to 0 if it doesn't exist)
  int storedValue = preferences.getInt("myIntKey", 0);
  
  // 3. Only write if the value has actually changed
  if (newValue != storedValue) {
    preferences.putInt("myIntKey", newValue);
    Serial.println("Value changed! Saved new value to flash: " + String(newValue));
  } else {
    Serial.println("Value is identical. Skipped writing to protect flash life.");
  }
  
  // 4. Close the preferences
  preferences.end();
}



void setup() {
   
   Serial.begin(115200);
   delay(1000);

  // Example 1: This will write to flash because it's a new/different value
  saveIfChanged(currentInteger);

  // Example 2: This will skip writing because 42 is already saved
  saveIfChanged(currentInteger); 


    pinMode(LED_BUILTIN, OUTPUT);
    pinMode(SENSOR, INPUT_PULLUP);
    pulseCount = 0;
    flowRate = 0.0; 
    flowMilliLitres = 0;
    previousMillis = 0;
 
    attachInterrupt(digitalPinToInterrupt(SENSOR), pulseCounter, FALLING);
    // Address 0x3C is the most common I2C address for 128x64 OLEDs
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
    
  }
  
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0,0);
  //display.println(F("Vandens skaitiklis"));
  display.println(F("Taupiai naudokime vandeni"));
  //display.println(F("Leiskit vanden3"));
  display.display();
// Rekomenduojama: nustatome ESP į „kliento“ (Station) režimą
  WiFi.mode(WIFI_STA);
    // 3. Aktyviname WiFi ir pradedame jungtis
  WiFi.begin(ssid, password);
  display.println("");
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.println(F("Jungiamasi prie WiFi..."));
  display.display();
  // Ciklas laukia, kol ESP sėkmingai prisijungs
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    display.println(F("...."));
    }
    
    
}

 void loop() {
  currentMillis = millis();
  if (currentMillis - previousMillis > interval) {
    
    pulse1Sec = pulseCount;
    pulseCount = 0;

    // Because this loop may not complete in exactly 1 second intervals we calculate
    // the number of milliseconds that have passed since the last execution and use
    // that to scale the output. We also apply the calibrationFactor to scale the output
    // based on the number of pulses per second per units of measure (litres/minute in
    // this case) coming from the sensor.
    flowRate = ((1000.0 / (millis() - previousMillis)) * pulse1Sec) / calibrationFactor;
    previousMillis = millis();

    // Divide the flow rate in litres/minute by 60 to determine how many litres have
    // passed through the sensor in this 1 second interval, then multiply by 1000 to
    // convert to millilitres.
    flowMilliLitres = (flowRate / 60) * 1000;

    // Add the millilitres passed in this second to the cumulative total
    totalMilliLitres += flowMilliLitres;
   
    // Print the flow rate for this second in litres / minute
    //Serial.print("Flow rate: ");
    //Serial.print(int(flowRate));  // Print the integer part of the variable
    //Serial.print("L/min");
    //Serial.print("\t");
           // Print tab space
    rssi = WiFi.RSSI(); //wifi
    display.clearDisplay(); 
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(0,0);
    display.print(int(flowRate)); // Replace with your actual variable name
    display.println(F(" L/min"));
    display.setCursor(55,0);
    display.print(F("WiFi:"));
    display.print(rssi);
    display.println(F(" dBm"));
    display.println();
    display.setTextSize(2);
    display.print(totalMilliLitres/1000); // Replace with your actual variable name
    //display.setTextSize(2);
    display.println(F(" L"));
    display.display();
     //myPreferences.putFloat(totalMilliLitres, 10)

    // Print the cumulative total of litres flowed since starting
   // Serial.print("Output Liquid Quantity: ");
    //Serial.print(totalMilliLitres/1000);
    //Serial.print("");
    //Serial.print("mL / ");
    //Serial.print(totalMilliLitres / 1000);
    //Serial.println("L");
  }// put your main code here, to run repeatedly:
 
}
