#include <Arduino.h>
#include <LittleFS.h>
#include <WiFi.h>
int PWMA=25;
int A1N2=27;
int A1N1=26;
int STBY=14;
int channel=1;
const char* ssid="Airtel_saksham";
const char* pass="Momoshiki2003@2008";
WiFiServer server(80);
WiFiClient clientbefore;
class header{
   public:  
   void Beginhtml(){
      clientbefore.println("HTTP/1.1 200 OK");
      clientbefore.println("Content-Type: text/html");
      clientbefore.println("Connection: close");
      clientbefore.println();
   }
   void Begincss(){
      clientbefore.println("HTTP/1.1 200 OK");
      clientbefore.println("Content-Type: text/css");
      clientbefore.println("Connection: close");
      clientbefore.println();
   }
   void Beginjs(){
      clientbefore.println("HTTP/1.1 200 OK");
      clientbefore.println("Content-Type: application/javascript");
      clientbefore.println("Connection: close");
      clientbefore.println();
   }
};
header UIUX;
class Write_Files{
   public:
      void Writehtml(){
      Serial.println("Sending html");
      File file=LittleFS.open("/index.html", "r");
      UIUX.Beginhtml();
     while(file.available()){
      clientbefore.write(file.read());
   }
      file.close();
   }
   void Writecss(){
   Serial.println("Sending CSS");
   File file=LittleFS.open("/style.css", "r");
   UIUX.Begincss();
   while(file.available()){
      clientbefore.write(file.read());
   }
   file.close();
}
   void Writejs(){
      Serial.println("Sending JS");
      File file = LittleFS.open("/script.js", "r");
Serial.println(file.size());

      UIUX.Beginjs();
      while(file.available()){
      clientbefore.write(file.read());
   }
      file.close();
   }
};
class pinouts{
   public:
      void initialize(){
      pinMode(STBY,OUTPUT);
         pinMode(PWMA,OUTPUT);
         pinMode(A1N1,OUTPUT);
         pinMode(A1N2,OUTPUT);
         digitalWrite(STBY,HIGH);
         ledcSetup(channel,1000,8);
         ledcAttachPin(PWMA,channel);
         ledcWrite(channel,255);
         }
      };
class control{
   public:
      void Motorforwards(){
         digitalWrite(A1N1,HIGH);
         digitalWrite(A1N2,LOW);
      } 
      void MotorBackwards(){
         digitalWrite(A1N1,LOW);
         digitalWrite(A1N2,HIGH);
      }
      void breaks(){
         digitalWrite(A1N1,HIGH);
         digitalWrite(A1N2,HIGH);
      }
};
Write_Files language;
pinouts pins;
control motor;
void setup(){
   WiFi.begin(ssid,pass);
  LittleFS.begin(true);
  Serial.begin(115200);
   pins.initialize();
   Serial.println("Connecting");
   while(WiFi.status()!=WL_CONNECTED){
      Serial.print(".");
      delay(500);
   }
   Serial.println("Connected");
   Serial.println(WiFi.localIP());
   server.begin(80);
}  
void loop(){
WiFiClient client = server.available();
if(client){
   Serial.print("hi");
   clientbefore = client;

   while(client.available()){
      

   String request = client.readStringUntil('\n');
   Serial.println(request);
   if(request.indexOf("GET / ") != -1){
      language.Writehtml();
   }
   else if(request.indexOf("GET /style.css") != -1){
      language.Writecss();
   }
   else if(request.indexOf("GET /script.js") != -1){
      language.Writejs();
   }
   else if(request.indexOf("GET /clockwise") != -1){
      motor.Motorforwards();
   }
   else if(request.indexOf("GET /anticlockwise") != -1){
      motor.MotorBackwards();
   }
   else if(request.indexOf("GET /breaks") != -1){
      motor.breaks();
   }
   }
}
client.stop();
}
