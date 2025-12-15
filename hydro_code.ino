#include <ESP8266WiFi.h>
#define NAME "Hydro"
#define PASS "Varun@123"
const char* host = "10.237.205.138";

String data = "";
String inst = "";

WiFiClient client;

#define SensorPin A0
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,16,2); 
#include <DHT.h>
int dhtpin = D5;
DHT dht11(dhtpin,DHT11);
int pump1 = D0;
int pump2 = D3;
int led = D6;
int echo = D7;
int trig = D8;

void setup() {

   Serial.begin(9600);
  while (!Serial) continue;

  WiFi.mode(WIFI_STA);

  WiFi.begin(NAME, PASS);

  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(200);
    Serial.print(".");
  }
  Serial.println();

  Serial.print("Connected, IP address: ");
  Serial.println(WiFi.localIP());
  delay(200);

  dht11.begin();
  lcd.init();
  lcd.backlight();
  pinMode(pump1,OUTPUT);
  pinMode(pump2,OUTPUT);
  pinMode(led,OUTPUT);
  digitalWrite(pump1,HIGH);
  digitalWrite(pump2,HIGH);
  digitalWrite(led,HIGH);
  pinMode(trig,OUTPUT);
  pinMode(echo,INPUT);
  

}
void loop() {
  digitalWrite(trig,LOW);
  delayMicroseconds(5);
  digitalWrite(trig,HIGH);
  delayMicroseconds(10);
  digitalWrite(trig,LOW);
  
  int duration = pulseIn(echo,HIGH);
  int distance =(duration/2)/29.2;
  

  float humi = dht11.readHumidity();
  float temp = dht11.readTemperature();
  // lcd.clear();
  // lcd.setCursor(0, 0);
  // lcd.print("Humi: ");
  // lcd.print(humi);
  // lcd.print(" %  "); 
  // lcd.setCursor(0, 1);
  // lcd.print("Temp: ");
  // lcd.print(temp);
  
  

  int rawValue = 0;
  for (int i = 0; i < 10; i++) {
    rawValue += analogRead(SensorPin);
    delay(10);
  }

   rawValue = rawValue / 10;
  
  float voltage = rawValue * (5.0 / 1024.0);
  
  
  float acidicValue = 14.0 - (voltage * 3.0);  
  float alkalineValue = (rawValue * 0.01);     
  

  float finalValue;
  
  if (acidicValue < 7.0) { 
    finalValue = acidicValue;
  } else if (alkalineValue > 7.0) {
    finalValue = alkalineValue;
  } else {
    finalValue = (acidicValue + alkalineValue) / 2.0;
  }
  
 
  finalValue = finalValue + 4.5;  

  // if (finalValue < 6.2) {
  //   Serial.println(" --> LEMON WATER (ACIDIC)");
  // } else if (finalValue > 7.2) {
  //   Serial.println(" --> DETERGENT (ALKALINE)");

  // } else if (finalValue > 6.5 || finalValue < 7.2) {
  //   Serial.println(" --> NORMAL/SALT WATER (NEUTRAL)");
  // }

   data =String(temp)+"#"+String(humi)+"#"+String(distance)+"#"+String(finalValue);
    Serial.println(data);
if (client.connect(host, 9091))
  {
    client.println(data);
   
    unsigned long timeout = millis();
    while (client.available() == 0)
    {
      if (millis() - timeout > 5000)
      {  
        break;
      }
    }
    while (client.available() > 0)
    {
      inst = client.readStringUntil('\n');
      Serial.println(inst);


String arr[2];
  int index = inst.indexOf('#'); // find position of #

  if (index != -1) {
    arr[0] = inst.substring(0, index);           // before #
    arr[1] = inst.substring(index + 1);          // after #

    
  }
  Serial.println(arr[0]);
  Serial.println(arr[1]);
  

    //inst =String(c);
    if(arr[0] =="1"){
      digitalWrite(pump1,LOW);

    }else if(arr[0]=="2"){
      digitalWrite(pump1,HIGH);
   
    }else if(arr[0] =="3"){
      digitalWrite(pump2,LOW);

    }else if(arr[0] == "4"){
       digitalWrite(pump2,HIGH);   
    
    }else if(arr[0] =="5"){
        digitalWrite(led,LOW);

   }else if(arr[0] =="6"){
     digitalWrite(led,HIGH);
     
    }
  

// for (int i = 0; i < arr[1].length(); i++) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(arr[1]);//.substring(i));
   // delay(300);
 //// }

    }  
    client.stop();
  }
  else
  {
    client.stop();
  }
inst="";
delay(500);

}