String medication;
String timeStr; //time and medication will be received as strings from serial
String user, message;

void setup() {
  Serial.begin(9600);
}

void loop() {
  if (Serial.available() > 0) {
    message = Serial.readStringUntil('\n'); // Read the incoming message
    delay(100);
    Serial.println("Received " + message); // Print received message for debugging

    // Parse the message to get medication and time
    int separator_index1 = message.indexOf(':'); //this is the delimiter to know what the different components are (user name:medication,time)chris:ibuprofen,1755
    int separator_index2 = message.indexOf(',');
    if (separator_index1 != -1 && separator_index2 !=-1) {
      user= message.substring(0, separator_index1);
      medication = message.substring(separator_index1, separator_index2);
      timeStr = message.substring(separator_index2);
      
      }
      
    }

    if(message!=""){
      Serial.println(message);
      //Serial.print(message);
      //Serial.print("User: ");
      //Serial.print(user);
      //Serial.print("  |Medication: ");
      //Serial.print(medication);
      //Serial.print("  |Time: ");
      //Serial.println(timeStr);
    }
    delay(100);
  }
