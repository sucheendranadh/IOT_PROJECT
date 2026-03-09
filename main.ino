#include <ESP8266WiFi.h>
#include <ThingSpeak.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define LDR A0
#define PIR D5
#define LED D6

const char* ssid = "Suchee_Network";
const char* password = "streetlight123";

WiFiClient client;

unsigned long channelNumber = 8765432;
const char * writeAPIKey = "9K7L3P8X2Q5M4N1B";

LiquidCrystal_I2C lcd(0x27,16,2);

int ldrValue;
int pirState;
int brightness;

void setup()
{

Serial.begin(115200);

pinMode(PIR,INPUT);
pinMode(LED,OUTPUT);

lcd.init();
lcd.backlight();

WiFi.begin(ssid,password);

lcd.setCursor(0,0);
lcd.print("Connecting WiFi");

while(WiFi.status()!=WL_CONNECTED)
{
delay(500);
Serial.print(".");
}

lcd.clear();
lcd.print("WiFi Connected");

ThingSpeak.begin(client);

}

void loop()
{

ldrValue = analogRead(LDR);
pirState = digitalRead(PIR);

if(ldrValue < 400)
{
if(pirState == HIGH)
{
brightness = 255;
}
else
{
brightness = 80;
}
}
else
{
brightness = 0;
}

analogWrite(LED,brightness);

float voltage = brightness * (3.3/255);
float power = voltage * 0.02;

lcd.clear();
lcd.setCursor(0,0);
lcd.print("LDR:");
lcd.print(ldrValue);

lcd.setCursor(0,1);
lcd.print("Power:");
lcd.print(power);

ThingSpeak.setField(1,ldrValue);
ThingSpeak.setField(2,pirState);
ThingSpeak.setField(3,power);

ThingSpeak.writeFields(channelNumber,writeAPIKey);

delay(15000);

}