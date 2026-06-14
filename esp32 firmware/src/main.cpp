#include <Arduino.h>
#include <DHT.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>


#define led 32
#define DHTTYPE DHT22
#define DHTPIN 12
#define buzzer 27
#define ldr 36


DHT dht(12, DHT22);

unsigned long lastdhttime;
unsigned long lastldrtime;
unsigned long lastsendtime;

const long dhtinterval = 2000;
const long ldrinterval = 500;
const long sendinterval = 3000;

const char* ssid = "your_wifi_ssid";
const char* wifipassword = "your_wifi_password";

const char* serverUrl = "http://your_server_ip:5000/api/data"; 

float globaltemp = 0.0;
float globalhum = 0.0;
int globallightness = 0;

bool automode = true;
float thresholdtemp = 34.5;
int thresholdlight = 3500;
bool manualled = false;
bool manualbuzzer = false;

bool ledstate = false;
bool buzzerstate = false;

void connectwifi();
void senddata();
void logiccontrol();

void setup(){
    pinMode(ldr, INPUT);
    pinMode(led, OUTPUT);
    pinMode(buzzer, OUTPUT);
    Serial.begin(115200);
    dht.begin();

    connectwifi();
}

void loop(){

    unsigned long currenttime = millis();

    if(currenttime - lastdhttime >= dhtinterval){
        lastdhttime = currenttime;

        float temp = dht.readTemperature();
        float hum = dht.readHumidity();

        globaltemp = temp;
        globalhum = hum;

        if(isnan(temp)){
        Serial.println("Failed to read dht sensor");
        }else{
        Serial.println("Temp:");
        Serial.print(temp);
        Serial.println("°C");
        Serial.println("Hum:");
        Serial.print(hum);
        Serial.println("%");
        }
    }

    if(currenttime - lastldrtime >= ldrinterval){
        lastldrtime = currenttime;

        int lightness = analogRead(ldr);

        globallightness = lightness;

        Serial.print("ldr value:");
        Serial.println(lightness);
    
    }
    logiccontrol();

    if(currenttime - lastsendtime >= sendinterval){
        lastsendtime = currenttime;
        senddata();
    }

}

void logiccontrol(){

    if(automode){
        ledstate = globallightness > thresholdlight;
        buzzerstate = globaltemp > thresholdtemp;
    }else{
        ledstate = manualled;
        buzzerstate = manualbuzzer;
    }

    if(ledstate){
        digitalWrite(led, HIGH);
    }else{
        digitalWrite(led, LOW);
    }

    if(buzzerstate){
        tone(buzzer, 500);
    }else{
        noTone(buzzer);
    }
}

void connectwifi(){
    WiFi.begin(ssid, wifipassword);

    int attempts = 0;

    while( WiFi.status() != WL_CONNECTED && attempts < 40){
        delay(500);
        Serial.print(".");
        attempts ++;
    }

    if( WiFi.status() == WL_CONNECTED){
        Serial.println("Wifi connected:");
        Serial.print(WiFi.localIP());
    }else{
        Serial.println("Check the wifi password");
    }
}

void senddata(){
    if(WiFi.status() == WL_CONNECTED){
        HTTPClient http;
        http.begin(serverUrl);
        http.addHeader("Content-Type", "application/json");

        StaticJsonDocument<250> doc;
        doc["temperature"] = globaltemp;
        doc["humidity"] = globalhum;
        doc["light"] = globallightness;

        String jsonString;
        String response;
        serializeJson(doc, jsonString);

        int httpCode = http.POST(jsonString);
        if(httpCode > 0){
            response = http.getString();

            StaticJsonDocument<300> responseDoc;
            DeserializationError error = deserializeJson(responseDoc, response);
            if(!error){
                automode = responseDoc["auto_mode"];
                thresholdtemp = responseDoc["threshold_temp"];
                thresholdlight = responseDoc["threshold_light"];
                manualled = responseDoc["led"];
                manualbuzzer = responseDoc["buzzer"];
                }
                Serial.println("Data sent successfully:");
                Serial.print(response);
            }else{
                Serial.print("Error sending data:");
                Serial.println(httpCode);
            }
        http.end();
    }
}