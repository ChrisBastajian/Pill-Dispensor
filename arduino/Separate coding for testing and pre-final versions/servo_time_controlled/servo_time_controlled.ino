#include <Servo.h>
#include<Wire.h>
#include <RTClib.h>

RTC_DS1307 rtc;

Servo myServo1, myServo2, myServo3, myServo4;
const int servoPin1 = 3, servoPin2 = 5, servoPin3=6, servoPin4 = 9;
const int piezoPin = 10;

//Function that checks if it's the right time and then turns on the piezo buzzer and the servo motor by 90 degrees and back
void checking_time(int current_hour, int current_min, int limit_hour, int limit_min){
  if(current_hour == limit_hour &&current_min == limit_min){
    Serial.print(" It\'s time!");
    for(int i=50; i<20000; i+=30){ //will play frequencies from 50Hz to 20000Hz
      tone(piezoPin, i, 1000);
      delay(10);  
    }
     myServo1.write(180);
     delay(10000); //delay 10seconds
     myServo1.write(90);//since the servo is initially set at 90 degrees when we attach it to a pwm pin

     //to make sure that the servo ony turns once:
     while(current_hour == limit_hour &&current_min == limit_min){//while we are still in the limit hour and minute, we wait
      delay(10);
     }
  }
  
}

void setup() {
  Serial.begin(9600);
  //attaching servo poins:
  myServo1.attach(servoPin1);
  myServo2.attach(servoPin2);
  myServo3.attach(servoPin3);
  myServo4.attach(servoPin4);
  pinMode(piezoPin, OUTPUT);//this is for the buzzer, We still need to define pins for the vibration motors

  //setting the real time clock paramaters
  rtc.begin();
  //rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));//sets the rtc to the correct date and time
  
  
}

void loop() {
  int targetHour = 17;//these will be given by python by serial input...
  int targetMinute = 10;//these will be given by python by serial input...
  DateTime now = rtc.now(); //reads current time (gives date and time)
  checking_time(now.hour(), now.minute(), targetHour, targetMinute); //the function is above, it plays a range of frequencies
                                                                    //in the piezo buzzer from 50Hz to 20000Hz then turns the servo motor by 90 degrees


  //for debugging the date and time:
  
  Serial.print(now.year(), DEC);
  Serial.print('/');
  Serial.print(now.month(), DEC);
  Serial.print('/');
  Serial.print(now.day(), DEC);
  Serial.print(" ");
  Serial.print(now.hour(), DEC);
  Serial.print(':');
  Serial.print(now.minute(), DEC);
  Serial.print(':');
  Serial.print(now.second(), DEC);
  Serial.println();
  
  delay(1000);

}
