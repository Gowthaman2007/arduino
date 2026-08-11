#include <Servo.h>
#define LIGHT_PIN 13
#define TRIG_PIN 9
#define ECHO_PIN 10
#define SERVO_PIN 11
Servo servo;
String cmd="";
int angle=0;
float distance=999;
void light(bool on){digitalWrite(LIGHT_PIN,on?HIGH:LOW);Serial.print("LIGHT:");Serial.println(on?"ON":"OFF");}
float readDistance(){digitalWrite(TRIG_PIN,LOW);delayMicroseconds(2);digitalWrite(TRIG_PIN,HIGH);delayMicroseconds(10);digitalWrite(TRIG_PIN,LOW);unsigned long t=pulseIn(ECHO_PIN,HIGH,30000UL);return t? t*0.0343/2.0:999;}
void setServo(int a){a=constrain(a,0,180);angle=a;servo.write(a);Serial.print("SERVO:");Serial.println(a);}
void process(String c){c.trim();if(c=="PING")Serial.println("PONG");else if(c=="LIGHT_ON")light(true);else if(c=="LIGHT_OFF")light(false);else if(c.startsWith("SERVO_"))setServo(c.substring(6).toInt());}
void setup(){pinMode(LIGHT_PIN,OUTPUT);pinMode(TRIG_PIN,OUTPUT);pinMode(ECHO_PIN,INPUT);servo.attach(SERVO_PIN);servo.write(0);Serial.begin(9600);light(false);Serial.println("ARDUINO_READY");Serial.println("BOARD:CONNECTED");Serial.println("BAUD:9600");Serial.println("SERVO:0");}
void loop(){while(Serial.available()){char c=Serial.read();if(c=='\n'){process(cmd);cmd="";}else if(c!='\r')cmd+=c;}static unsigned long last=0;if(millis()-last>=200){last=millis();distance=readDistance();Serial.print("DISTANCE:");Serial.println(distance,1);int target=distance<5?45:0;if(target!=angle)setServo(target);}}