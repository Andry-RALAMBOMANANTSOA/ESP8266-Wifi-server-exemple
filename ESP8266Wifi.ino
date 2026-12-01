                                         

#include <ESP8266WiFi.h>
#include <EEPROM.h>
#ifndef STASSID
#define STASSID "Wifi2"
#define STAPSK  "Wifi22"
#endif                                           

int grammage,delayStop,facteur,stateint;
String state;

const char* ssid = STASSID;
const char* password = STAPSK;
IPAddress ip(192, 168, 43, 212); 
IPAddress gateway(192, 168, 43, 1);
IPAddress subnet(255, 255, 255, 0); 
 int compte = 0;

WiFiServer server(80);

void setup() {
 
  pinMode(5,OUTPUT);//(bobine)D1
  pinMode(4, OUTPUT);//(vert)D2
  
  pinMode(2, OUTPUT);//(orange)D4
  pinMode(14, INPUT);//(contact)D5

  Serial.begin(115200);

 

  // Connect to WiFi network
  Serial.println();
  Serial.println();
  Serial.print(F("Connecting to "));
  Serial.println(ssid);

  WiFi.mode(WIFI_STA);
  WiFi.config(ip, gateway, subnet);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(F("."));
    digitalWrite(4, 1);
  }
  Serial.println();
  Serial.println(F("WiFi connected"));
   digitalWrite(4, 0);

   Serial.print(F("IP Address: "));
  Serial.println(WiFi.localIP());
  /*Serial.print(F("Gateway IP: "));
  Serial.println(WiFi.gatewayIP());
  Serial.print(F("Subnet Mask: "));
  Serial.println(WiFi.subnetMask());*/

  // Start the server
  server.begin();
  Serial.println(F("Server started"));

  // Print the IP address
  Serial.println(WiFi.localIP());
}

void loop() {

 
  
  // Vérifie si un client est connecté
  WiFiClient client = server.available();


 

  client.setTimeout(5000); // default is 1000
if(client){

  String req = client.readStringUntil('\r');
  
  if ((client.parseInt()!=1000)|| (client.parseInt()!=1010)){
  int Index1 = req.indexOf('/');
int Index2 = req.indexOf('/', Index1+1);
int Index3 = req.indexOf('/', Index2+1);
int Index4 = req.indexOf('/', Index3+1);
int Index5 = req.indexOf('/', Index4+1);
int Index6 = req.indexOf('/', Index5+1);
grammage = (req.substring(Index1+1, Index2)).toInt()-100;
delayStop = (req.substring(Index2+1, Index3)).toInt()-100;  
facteur = (req.substring(Index3+1, Index4)).toInt()-100;
stateint  = (req.substring(Index4+1, Index5)).toInt()-100;
state = req.substring(Index5+1, Index6);
 String s = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n";
  s += state;
  client.print(s); 
  Serial.println(grammage);
  Serial.println(delayStop);
  Serial.println(facteur);
  Serial.println(stateint);
  Serial.println(state);
}
  
   
} 
  
   if(digitalRead(14) == 1){
  digitalWrite(5,0);
  }
  else if(digitalRead(14) == 0){
  
digitalWrite(5,stateint);
  digitalWrite(2,~stateint);
  delay(grammage*facteur);
 digitalWrite(5,0);
  digitalWrite(2,1);

 delay(delayStop);
 
 
  
   
  }


 
}

/*void Active(int gramme, int Delay, int facteur)
{
   WiFiClient client = server.available();
   if(digitalRead(14) == 1){
  digitalWrite(5,0);
  }
  else if(digitalRead(14) == 0){
    compte += 1;
     String s = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n";
  s += compte;
  client.print(s); 
digitalWrite(5,1);
  digitalWrite(2,0);
  delay(gramme*facteur);
 digitalWrite(5,0);
  digitalWrite(2,1);
 delay(Delay);
  }
}*/
