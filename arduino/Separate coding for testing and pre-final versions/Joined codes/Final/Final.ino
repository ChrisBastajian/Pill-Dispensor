#include <EEPROM.h>
#include "pitches.h"
#include <Servo.h>
#include<Wire.h>
#include <RTClib.h>

const int Vib1 = 22, Vib2=23, Vib3=24, Vib4=25;

Servo myServo1, myServo2, myServo3, myServo4;
const int servoPin1 = 4, servoPin2 = 5, servoPin3=6, servoPin4 = 7;//Pins for the servo motors
RTC_DS1307 rtc;                                                    //defining the real time clock

const int BUZZER_PIN = 3;                                          //Pin for the piezo buzzer
const int count=16;                                                //The program will take 4 users x 4 medications per user = 16, we could change this so that it saves more...

struct ParsedMessage {
  char name[20];                                                   //fixed-size character array for EEPROM compatibility
  char med_name[20];
  int slot;
  int hour;
  int minute;
};

ParsedMessage messages[count];          // messages will be an array of structures "ParsedMessage" of length "count" with each structure in the array containing the 
                                        //values: name, slot, hour, and minute. THis will later be used to store the data into
int messageCount = 0;                   //This is an integer that stores the amount of messages we have, so if there is 1 user with four medications: messageCount=4

String receivedMessage = "";            //This is where the received message from serial will initially be stored, I send messages in strings from python so we can
                                        //store them into this string...


int melody[] = {                        //this is an array of all the melodies that we want to play, we get this from the library: pitches.h
  NOTE_E4, NOTE_G4, NOTE_A4, NOTE_A4, REST,
  NOTE_A4, NOTE_B4, NOTE_C5, NOTE_C5, REST,
  NOTE_C5, NOTE_D5, NOTE_B4, NOTE_B4, REST,
  NOTE_A4, NOTE_G4, NOTE_A4, REST,
  
  NOTE_E4, NOTE_G4, NOTE_A4, NOTE_A4, REST,
  NOTE_A4, NOTE_B4, NOTE_C5, NOTE_C5, REST,
  NOTE_C5, NOTE_D5, NOTE_B4, NOTE_B4, REST,
  NOTE_A4, NOTE_G4, NOTE_A4, REST,
  
  NOTE_E4, NOTE_G4, NOTE_A4, NOTE_A4, REST,
  NOTE_A4, NOTE_C5, NOTE_D5, NOTE_D5, REST,
  NOTE_D5, NOTE_E5, NOTE_F5, NOTE_F5, REST,
  NOTE_E5, NOTE_D5, NOTE_E5, NOTE_A4, REST,
  
  NOTE_A4, NOTE_B4, NOTE_C5, NOTE_C5, REST,
  NOTE_D5, NOTE_E5, NOTE_A4, REST,
  NOTE_A4, NOTE_C5, NOTE_B4, NOTE_B4, REST,
  NOTE_C5, NOTE_A4, NOTE_B4, REST,
  
  NOTE_A4, NOTE_A4,
 /* //Repeat of first part
  NOTE_A4, NOTE_B4, NOTE_C5, NOTE_C5, REST,
  NOTE_C5, NOTE_D5, NOTE_B4, NOTE_B4, REST,
  NOTE_A4, NOTE_G4, NOTE_A4, REST,
  
  NOTE_E4, NOTE_G4, NOTE_A4, NOTE_A4, REST,
  NOTE_A4, NOTE_B4, NOTE_C5, NOTE_C5, REST,
  NOTE_C5, NOTE_D5, NOTE_B4, NOTE_B4, REST,
  NOTE_A4, NOTE_G4, NOTE_A4, REST,
  
  NOTE_E4, NOTE_G4, NOTE_A4, NOTE_A4, REST,
  NOTE_A4, NOTE_C5, NOTE_D5, NOTE_D5, REST,
  NOTE_D5, NOTE_E5, NOTE_F5, NOTE_F5, REST,
  NOTE_E5, NOTE_D5, NOTE_E5, NOTE_A4, REST,
  
  NOTE_A4, NOTE_B4, NOTE_C5, NOTE_C5, REST,
  NOTE_D5, NOTE_E5, NOTE_A4, REST,
  NOTE_A4, NOTE_C5, NOTE_B4, NOTE_B4, REST,
  NOTE_C5, NOTE_A4, NOTE_B4, REST,
  //End of Repeat*/
  
  /*NOTE_E5, REST, REST, NOTE_F5, REST, REST,
  NOTE_E5, NOTE_E5, REST, NOTE_G5, REST, NOTE_E5, NOTE_D5, REST, REST,
  NOTE_D5, REST, REST, NOTE_C5, REST, REST,
  NOTE_B4, NOTE_C5, REST, NOTE_B4, REST, NOTE_A4,
  
  NOTE_E5, REST, REST, NOTE_F5, REST, REST,
  NOTE_E5, NOTE_E5, REST, NOTE_G5, REST, NOTE_E5, NOTE_D5, REST, REST,
  NOTE_D5, REST, REST, NOTE_C5, REST, REST,
  NOTE_B4, NOTE_C5, REST, NOTE_B4, REST, NOTE_A4*/
};

int durations[] = {
  8, 8, 4, 8, 8,
  8, 8, 4, 8, 8,
  8, 8, 4, 8, 8,
  8, 8, 4, 8,
  
  8, 8, 4, 8, 8,
  8, 8, 4, 8, 8,
  8, 8, 4, 8, 8,
  8, 8, 4, 8,
  
  8, 8, 4, 8, 8,
  8, 8, 4, 8, 8,
  8, 8, 4, 8, 8,
  8, 8, 8, 4, 8,
  
  8, 8, 4, 8, 8,
  4, 8, 4, 8,
  8, 8, 4, 8, 8,
  8, 8, 4, 4,
  
  4, 8,
/*  //Repeat of First Part            //These are removed because the melody would be too long otherwise
  8, 8, 4, 8, 8,
  8, 8, 4, 8, 8,
  8, 8, 4, 8,
  
  8, 8, 4, 8, 8,
  8, 8, 4, 8, 8,
  8, 8, 4, 8, 8,
  8, 8, 4, 8,
  
  8, 8, 4, 8, 8,
  8, 8, 4, 8, 8,
  8, 8, 4, 8, 8,
  8, 8, 8, 4, 8,
  
  8, 8, 4, 8, 8,
  4, 8, 4, 8,
  8, 8, 4, 8, 8,
  8, 8, 4, 4,
  //End of Repeat*/
  
  /*4, 8, 4, 4, 8, 4,
  8, 8, 8, 8, 8, 8, 8, 8, 4,
  4, 8, 4, 4, 8, 4,
  8, 8, 8, 8, 8, 2,
  
  4, 8, 4, 4, 8, 4,
  8, 8, 8, 8, 8, 8, 8, 8, 4,
  4, 8, 4, 4, 8, 4,
  8, 8, 8, 8, 8, 2*/
};

void setup() {
  Serial.begin(9600);
    //attaching servo poins:
  myServo1.attach(servoPin1);
  myServo2.attach(servoPin2);
  myServo3.attach(servoPin3);
  myServo4.attach(servoPin4);
  myServo1.write(0);
  myServo2.write(0);
  myServo3.write(0);
  myServo4.write(0);
  

    //setting the real time clock paramaters
  rtc.begin();
  //rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));//sets the rtc to the correct date and time
  
  pinMode(BUZZER_PIN, OUTPUT);

  pinMode(Vib1, OUTPUT);
  pinMode(Vib2, OUTPUT);
  pinMode(Vib3, OUTPUT);
  pinMode(Vib4, OUTPUT);
  
  delay(100);
  loadMessagesFromEEPROM();                                          //Whenver the Serial Monitor is closed, the arduino resets, so in order the store the values into the array messages and keep
                                                                     //track of the messageCount, the data is reloaded every time the arduino is reset (the function for this is in the end of the code)
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void loop() {
  checkForData();                                                    //everytime the loop runs, we check for new data
  DateTime now = rtc.now();                                          //reads current time (gives date and time)
  checking_time(now.hour(), now.minute());                           //the function is below, it diposes of the pills needed and plays the alarm
                                                                     
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Functions that relate to reading and saving data:

void checkForData() {
  if (Serial.available() > 0) {                                       //if there is available input in serial:
    char incomingChar = Serial.read();                                //read one character  
    if (incomingChar == '\n') {                                       //check if the incoming character is a new line, every message sent from python ends in a new line '\n'
      if (parseMessage(receivedMessage)) {                            //the function parseMessage() will return a true or false value, based on if the parsing
                                                                      //of the received message is successful or not  
        saveMessagesToEEPROM();                                       //store the message in EEPROM in case the arduino needs to be reset
        displayAllMessages();                                         //displayAllMessages() will allow us the see the saved messages in the serial monitor
      }
      checkClear(receivedMessage);                                    //this is a message that triggers the arduino to clear the EEPROM and reset (clear all data)
      receivedMessage = "";                                           //since the character is a new line, the receivedMessage can be reset to get new messages...
    } 
    else {                                                            //if incomingChar is not a new line, we can just add it to the receivedMessage string
      receivedMessage += incomingChar;
    }
  }
}

bool parseMessage(String message) {                                   //The expected message should be string that looks like this: "username,med,slot,hour:min\n" 
  int firstComma = message.indexOf(',');                              //index of the first comma (between username and slot)                          
  int secondComma = message.indexOf(',', firstComma + 1);             //index of second comma (between slot and hour)
  int thirdComma = message.indexOf(',', secondComma +1);              //index of the third comma
  
  if (firstComma > 0 && secondComma > firstComma && thirdComma>secondComma)
  {                                                                   //checks if the string structure makes sense      
    String name = message.substring(0, firstComma);                   //the name will be all the characters before the first comma
    String med_name = message.substring(firstComma +1, secondComma);  //The name of the medication will be all the characters between the first and second comma
     
    int slot = message.substring(secondComma + 1, thirdComma).toInt();//the slot number will be the character between the first comma and the the second comma,
                                                                      //the slot is also converted from string to int as it's a number from 1 to 4   
    String timeStr = message.substring(thirdComma + 1);               //this saves the time to be all the characters after the second comma: timeStr = hour:minute

    //now that all the parts are separated, we need the hour and minute value from the time:
    int colonIdx = timeStr.indexOf(':');                              
    if (colonIdx > 0) {                                               //checks if the time structure makes sense
      int hour = timeStr.substring(0, colonIdx).toInt();              //same logic for 
      int minute = timeStr.substring(colonIdx + 1).toInt();           //these two as before...

      if (messageCount < count) {                                     //now we save everything into one array of the structure messages[]
        
        //(1)To make this possible, I first save the data into a single elements of structure ParsedMessage:
        ParsedMessage newMessage;
        name.toCharArray(newMessage.name, sizeof(newMessage.name)-1);
        newMessage.name[sizeof(newMessage.name) - 1] = '\0';         // this with the line above ensure a correct storage of  the name string to later save it in the eeprom
        med_name.toCharArray(newMessage.med_name, sizeof(newMessage.med_name)-1);
        newMessage.med_name[sizeof(newMessage.med_name) - 1] = '\0'; // this with the line above ensure a correct storage of  the medication name string to later save it in the eeprom
         
        newMessage.slot = slot;
        newMessage.hour = hour;
        newMessage.minute = minute;

        //(2)Then save that structure into the array of structures (messages) with the index (messageCount)
        messages[messageCount] = newMessage;
        messageCount++;                                               //Now that we have added data to our array (messages[]) we can add the count
      }
      else{
        
        Serial.println("Clearing database");
        memset(messages, 0, sizeof(messages));
        messageCount = 0;                                             // Reset the count
        clearEEPROM();                                                //clear the EEPROM
        Serial.println("All messages cleared.");
        displayAllMessages();
        
      }

      return true;                                                    //the parsing of the message has been done at this point and we can exit the function
    } 
    else {
      Serial.println("Error: Invalid time format");                   //if the code skips the if statement the time format is incorrect
    }
  } 
  else {
    Serial.println("Error: Invalid message format");                  //if the code skips the initial if statement, it means the message has the wrong format   
  }
  return false;                                                       //this line will only execute if the return true line doesn't get executed (something went wrong)  
}

//Function to display all the message in the array message[] of structure ParsedMessage
void displayAllMessages() {
  Serial.println("---- All Received Data ----");
  for (int i = 0; i < messageCount; i++) {
    Serial.print("Name: ");
    Serial.print(messages[i].name);
    Serial.print(", Medication: ");
    Serial.print(messages[i].med_name);
    Serial.print(", Slot: ");
    Serial.print(messages[i].slot);
    Serial.print(", Hour: ");
    Serial.print(messages[i].hour);
    Serial.print(", Minute: ");
    Serial.println(messages[i].minute);
  }
  Serial.println("---------------------------");
}

//The next functions allow to save the srtuct to EEPROM which basically operates without having to reset the arduino, they hold 
//varibales and we can load them from the EEPROM
void saveMessagesToEEPROM() {
  EEPROM.put(0, messageCount);
  for (int i = 0; i < messageCount; i++) {
    EEPROM.put(sizeof(int) + i * sizeof(ParsedMessage), messages[i]);
  }
}

void loadMessagesFromEEPROM() {
  EEPROM.get(0, messageCount);
  if (messageCount > count){                                               //redundant but I'm keeping it in case we change anything later
    messageCount = 0;                                                      //prevent overflow (limit of "count" messages allowed in the struct above
  }

  for (int i = 0; i < messageCount; i++) {
    EEPROM.get(sizeof(int) + i * sizeof(ParsedMessage), messages[i]);
    messages[i].name[sizeof(messages[i].name) - 1] = '\0';                 //ensure null-termination
    messages[i].med_name[sizeof(messages[i].med_name)-1] = '\0';           //this will make sure that the strings are saved correctly from one run to the next one
  }
}
//To clear data:
void checkClear(String message){                                              
  if (message == "clear"){                                                 //this will effectively clear all the data if the received message from python is equal to "clear"
    Serial.println("Clearing database");
    memset(messages, 0, sizeof(messages));
    messageCount = 0;                                                      // Reset the count
    clearEEPROM();                                                         //clear the EEPROM
    Serial.println("All messages cleared.");
    displayAllMessages();                                                  // To confirm the array is empty
    
  }
  if(message.startsWith("clear_user,")){                                   //To clear data for one user only
    Serial.println("Clearing user paramaters");
    int Comma = message.indexOf(',');                                      //index of the first comma (between clear_user and name)
    if(Comma >0){
      String username = message.substring(Comma+1);                        //the name will be all the characters after the first comma

      char name[20];
      username.toCharArray(name, sizeof(name)-1);
      name[sizeof(name) - 1] = '\0';                                       // this with the line above ensure a correct storage of  the name string to later save it in the eeprom

      int i =0;                                                            //keeps track of how many loops are needed   
      while (i<messageCount){
        if(strcmp(messages[i].name, name) == 0){                           //if the name in the data is the same as the name that we want to clear the data for:
          //delete the array that stores the data for the user:
 
          for (int j=i; j<messageCount-1;j++){
            messages[j] = messages[j+1];                                                         
          }
          messageCount-=1;                                                 //there is one less of a message in the data structure
        }
        else{                                                              //if there is no name detected we can increase i and check if the next array has the name    
          i++;
        }
      }
      Serial.println(messageCount);
      displayAllMessages();                                                //to check that the paramaters were adjusted, prin all the data
      saveMessagesToEEPROM();                                              //resave the new data
    }
    else{
      Serial.println("Invalid message");
    }
   
  }
}


//To clear the EEPROM:
void clearEEPROM() {
  for (int i = 0; i < EEPROM.length(); i++) {
    EEPROM.write(i, 0);  // Set all EEPROM bytes to 0
  }
  Serial.println("EEPROM cleared!");
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Buzzer tone function:
void buzz () {
  int size = sizeof(durations) / sizeof(int);

  for (int note = 0; note < size; note++) {
    //to calculate the note duration, take one second divided by the note type.
    //e.g. quarter note = 1000 / 4, eighth note = 1000/8, etc.
    int duration = 1000 / durations[note];
    tone(BUZZER_PIN, melody[note], duration);

    //to distinguish the notes, set a minimum time between them.
    //the note's duration + 30% seems to work well:
    int pauseBetweenNotes = duration * 1.30;
    delay(pauseBetweenNotes);

    //stop the tone playing:
    noTone(BUZZER_PIN);
  }
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Function that checks if it's the right time and then turns on the piezo buzzer and the servo motor by 90 degrees and back
void checking_time(int current_hour, int current_min){
  int state =0;
  int limit_hour = 0;
  int limit_min = 0;
  for(int i=0; i<=messageCount; i++){
    limit_hour = messages[i].hour;
    limit_min = messages[i].minute;
    
    if(current_hour == limit_hour &&current_min == limit_min){
       state=1;                                                                          //switching the state to play the buzzer
       Serial.print(" It\'s time!");                                                      
       Serial.print(messages[i].name);
       Serial.println(" come take your medication!");                                    //Need to add what type of medication, which won't be hard but it's a small detail for now
       
       if(messages[i].slot == 1){
          digitalWrite(Vib1,HIGH);
          delay(3000);
          digitalWrite(Vib1, LOW);
          myServo1.write(180);
          delay(3000);                                                                   //delay 1seconds
          myServo1.write(0);                                                             //since the servo is initially set at 90 degrees when we attach it to a pwm pin
       }
       if(messages[i].slot == 2){
          digitalWrite(Vib2,HIGH);
          delay(3000);                                                                   //delay 1seconds
          digitalWrite(Vib2, LOW);
          myServo2.write(180);
          delay(3000);
          myServo2.write(0);                                                             //since the servo is initially set at 90 degrees when we attach it to a pwm pin
       }
       if(messages[i].slot == 3){
          digitalWrite(Vib3,HIGH);
          delay(3000);                                                                   //delay 1seconds
          digitalWrite(Vib3, LOW);
          myServo3.write(180);
          delay(3000);                                                                    //delay 10seconds
          myServo3.write(0);                                                              //since the servo is initially set at 90 degrees when we attach it to a pwm pin
       }
       if(messages[i].slot == 4){
          digitalWrite(Vib4,HIGH);
          delay(3000);                                                                   //delay 1seconds
          digitalWrite(Vib4, LOW);
          myServo4.write(180);          
          delay(3000);                                                                    //delay 10seconds
          myServo4.write(0);                                                              //since the servo is initially set at 90 degrees when we attach it to a pwm pin
       }
    }
 }
 if(state==1){                                                                            //if the current hour is equal to the current minute
  buzz();                                                                                 //play the song on the buzzer
  delay(30000);                                                                           //delay to wait for the next minute (so the pills won't keep dispensing many times for one input)
 }
 

}
