#include <WiFi.h>
#include <esp_now.h>
#include <TinyGPS++.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_MPU6050.h>

#define RELAY 23

HardwareSerial sim900(1);
HardwareSerial gpsSerial(2);

TinyGPSPlus gps;

LiquidCrystal_I2C lcd(
  0x27,
  16,
  2
);

Adafruit_MPU6050 mpu;

typedef struct {
 bool helmet;
 bool alcohol;
} HelmetData;

HelmetData incoming;

bool accidentSent=false;

void sendSMS(String msg){

 sim900.println("AT+CMGF=1");
 delay(1000);

 sim900.println(
   "AT+CMGS=\"+91XXXXXXXXXX\""
 );

 delay(1000);

 sim900.print(msg);

 delay(500);

 sim900.write(26);
}

void onReceive(
const esp_now_recv_info* info,
const uint8_t* data,
int len){

 memcpy(
   &incoming,
   data,
   sizeof(incoming)
 );

 if(
 incoming.helmet &&
 !incoming.alcohol
 ){
   digitalWrite(
   RELAY,
   HIGH
   );

   lcd.clear();

   lcd.print(
   "Bike Enabled"
   );
 }
 else{

   digitalWrite(
   RELAY,
   LOW
   );

   lcd.clear();

   lcd.print(
   "Wear Helmet"
   );
 }
}

void setup(){

 Serial.begin(115200);

 pinMode(
 RELAY,
 OUTPUT
 );

 Wire.begin();

 lcd.init();

 lcd.backlight();

 mpu.begin();

 sim900.begin(
 9600,
 SERIAL_8N1,
 16,
 17
 );

 gpsSerial.begin(
 9600,
 SERIAL_8N1,
 4,
 2
 );

 WiFi.mode(
 WIFI_STA
 );

 esp_now_init();

 esp_now_register_recv_cb(
 onReceive
 );
}

void loop(){

 while(
 gpsSerial.available()
 ){
  gps.encode(
  gpsSerial.read()
  );
 }

 sensors_event_t a,g,t;

 mpu.getEvent(
 &a,
 &g,
 &t
 );

 float impact =
 abs(a.acceleration.x)+
 abs(a.acceleration.y)+
 abs(a.acceleration.z);

 if(
 impact > 35 &&
 !accidentSent
 ){

   accidentSent=true;

   String sms=
   "ACCIDENT DETECTED\n";

   if(
   gps.location.isValid()
   ){

     sms +=
     "Lat:" +
     String(
     gps.location.lat()
     );

     sms +=
     "\nLng:" +
     String(
     gps.location.lng()
     );
   }

   sendSMS(
   sms
   );

   lcd.clear();

   lcd.print(
   "ACCIDENT!"
   );
 }

 delay(500);
}