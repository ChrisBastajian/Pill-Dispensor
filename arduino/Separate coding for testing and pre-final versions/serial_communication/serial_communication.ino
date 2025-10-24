#include <EEPROM.h>

const int resetPin = 2;
const int count=16;                           //The program will take 4 users x 4 medications per user = 16, we could change this so that it saves more...

struct ParsedMessage {
  char name[20];                        //fixed-size character array for EEPROM compatibility
  int slot;
  int hour;
  int minute;
};

ParsedMessage messages[count];          // messages will be an array of structures "ParsedMessage" of length "count" with each structure in the array containing the 
                                        //values: name, slot, hour, and minute. THis will later be used to store the data into
int messageCount = 0;                   //This is an integer that stores the amount of messages we have, so if there is 1 user with four medications: messageCount=4

String receivedMessage = "";            //This is where the received message from serial will initially be stored, I send messages in strings from python so we can
                                        //store them into this string...
void setup() {
  Serial.begin(9600);
  pinMode(resetPin, OUTPUT);
  delay(100);
  loadMessagesFromEEPROM();             //Whenver the Serial Monitor is closed, the arduino resets, so in order the store the values into the array messages and keep
}                                       //track of the messageCount, the data is reloaded every time the arduino is reset (the function for this is in the end of the code)

void loop() {
  checkForData();                       //everytime the loop runs, we check for new data
}


void checkForData() {
  if (Serial.available() > 0) {                                       //if there is available input in serial:
    char incomingChar = Serial.read();                                //read one character  
    if (incomingChar == '\n') {                                       //check if the incoming character is a new line, every message sent from python ends in a new line '\n'
      if (parseMessage(receivedMessage)) {                            //the function parseMessage() will return a true or false value, based on if the parsing
                                                                      //of the received message is successful or not  
        saveMessagesToEEPROM();                                       //store the message in EEPROM in case the arduino needs to be reset
        displayAllMessages();                                         //displayAllMessages() will allow us the see the saved messages in the serial monitor
      }
      receivedMessage = "";                                           //since the character is a new line, the receivedMessage can be reset to get new messages...
    } 
    else {                                                            //if incomingChar is not a new line, we can just add it to the receivedMessage string
      receivedMessage += incomingChar;
    }
  }
}

bool parseMessage(String message) {                                   //The expected message should be string that looks like this: "username,slot,hour:time\n" 
  int firstComma = message.indexOf(',');                              //index of the first comma (between username and slot)                          
  int secondComma = message.indexOf(',', firstComma + 1);             //index of second comma (between slot and hour)

  if (firstComma > 0 && secondComma > firstComma) {                   //checks if the string structure makes sense      
    String name = message.substring(0, firstComma);                   //the name will be all the characters before the first comma
    int slot = message.substring(firstComma + 1, secondComma).toInt();//the slot number will be the character between the first comma and the the second comma,
                                                                      //the slot is also converted from string to int as it's a number from 1 to 4   
    String timeStr = message.substring(secondComma + 1);              //this saves the time to be all the characters after the second comma: timeStr = hour:minute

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
        newMessage.slot = slot;
        newMessage.hour = hour;
        newMessage.minute = minute;

        //(2)Then save that structure into the array of structures (messages) with the index (messageCount)
        messages[messageCount] = newMessage;
        messageCount++;                                               //Now that we have added data to our array (messages[]) we can add the count
      }
      else{
        clearEEPROM();
        digitalWrite(resetPin, HIGH);
        delay(10);
        digitalWrite(resetPin, LOW);
        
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
  if (messageCount > 50){
    messageCount = 0; //prevent overflow (limit of 50 messages allowed in the struct above
  }

  for (int i = 0; i < messageCount; i++) {
    EEPROM.get(sizeof(int) + i * sizeof(ParsedMessage), messages[i]);
    messages[i].name[sizeof(messages[i].name) - 1] = '\0';  //ensure null-termination
    //this will make sure that the strings are saved correctly from one run to the next one
  }
}

//To clear the EEPROM:
void clearEEPROM() {
  for (int i = 0; i < EEPROM.length(); i++) {
    EEPROM.write(i, 0);  // Set all EEPROM bytes to 0
  }
  Serial.println("EEPROM cleared!");
}
