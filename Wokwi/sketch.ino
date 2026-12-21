// Virtual ESP32 greenhouse. All outputs are indicators only.
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <DHTesp.h>
DHTesp dht;
WiFiClient wifi;
PubSubClient mqtt(wifi);
const char* host=""; // Optional private simulation broker reachable from Wokwi
String mode="Auto";
bool rain=false;
unsigned long lastSample=0,lastConnect=0;
void control(char*,byte* data,unsigned int len){
  StaticJsonDocument<384> doc;
  if(deserializeJson(doc,data,len))return;
  String m=doc["mode"]|"Auto";
  if(m=="Auto"||m=="Manual ON"||m=="Manual OFF")mode=m;
  rain=doc["rain"]|false;
}
void setup(){
  Serial.begin(115200);
  for(int pin:{25,26,27})pinMode(pin,OUTPUT);
  digitalWrite(25,HIGH);
  dht.setup(4,DHTesp::DHT22);
  if(*host){
    WiFi.begin("Wokwi-GUEST","",6);
    mqtt.setServer(host,1883);
    mqtt.setCallback(control);
    mqtt.setBufferSize(512);
  }
}
void loop(){
  if(*host && WiFi.status()==WL_CONNECTED){
    if(!mqtt.connected() && millis()-lastConnect>=5000){
      lastConnect=millis();
      if(mqtt.connect("farm-esp32-demo"))mqtt.subscribe("farm/node1/control");
    }
    mqtt.loop();
  }
  if(millis()-lastSample<5000){delay(10);return;}
  lastSample=millis();
  TempAndHumidity a=dht.getTempAndHumidity();
  if(isnan(a.temperature)||isnan(a.humidity)){
    digitalWrite(25,HIGH);digitalWrite(26,LOW);digitalWrite(27,LOW);
    Serial.println("DHT fault. Outputs off.");return;
  }
  int soil=analogRead(34),light=analogRead(35);
  bool pump=!rain && (mode=="Manual ON" || (mode=="Auto" && soil<1500 && light>500));
  bool fan=a.temperature>=32,lamp=light<=500;
  digitalWrite(25,pump?LOW:HIGH);
  digitalWrite(26,fan);digitalWrite(27,lamp);
  StaticJsonDocument<384> doc;
  doc["temp"]=a.temperature;doc["hum"]=a.humidity;
  doc["soil"]=soil;doc["light"]=light;
  doc["pump"]=pump;doc["fan"]=fan;doc["lamp"]=lamp;
  doc["rain"]=rain;doc["mode"]=mode;
  char packet[320];serializeJson(doc,packet,sizeof packet);
  Serial.println(packet);
  if(mqtt.connected()){
    mqtt.publish("farm/node1/data",packet);
    mqtt.publish("farm/node1/status",pump?"PumpON":"PumpOFF");
  }
}
