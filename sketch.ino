#include <ESP32Servo.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Servo myServo;
int servoPin = 4; 
int TRIGpin=5;
int ECHOpin=18;
int buzpin=15;
long duration;
float distance;

Adafruit_SSD1306 display(SCREEN_WIDTH,SCREEN_HEIGHT,&Wire);

void setup() {
  myServo.setPeriodHertz(50); 
  myServo.attach(servoPin);
  pinMode(TRIGpin,OUTPUT);
  pinMode(ECHOpin, INPUT);
  pinMode(buzpin,OUTPUT);
  Serial.begin(9600);
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)){
    Serial.println("OLED Init Failed!");
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,20);
  display.print("SMART RADAR");
  display.display();
}

void loop() {

  for(int i=0;i<=180;i++){
    myServo.write(i);   
    delay(15);
    digitalWrite(TRIGpin,LOW);
    delayMicroseconds(2);
    digitalWrite(TRIGpin, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIGpin,LOW);

    duration=pulseIn(ECHOpin,HIGH);
  
    distance=(duration*0.0343)/2;
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0,0);
    display.println("SMART RADAR");
  
    display.print("Angle: ");
    display.println(i);
    display.print("Distance: ");
    display.println(distance);
    
    display.display();
    if(distance<20){
      tone(buzpin,1000);
    }else{
      noTone(buzpin);
    }
  }
  for (int i=180;i>=0;i--){
    myServo.write(i);   
    delay(15);
    digitalWrite(TRIGpin,LOW);
    delayMicroseconds(2);
    digitalWrite(TRIGpin, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIGpin,LOW);

    duration=pulseIn(ECHOpin,HIGH);
  
    distance=(duration*0.0343)/2;
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0,0);
    display.println("SMART RADAR");
    
    display.print("Angle: ");
    display.println(i);
    display.print("Distance: ");
    display.println(distance);
    
    display.display();
    if(distance<20){
      tone(buzpin,1000);
    }else{
      noTone(buzpin);
    }
  }

}
