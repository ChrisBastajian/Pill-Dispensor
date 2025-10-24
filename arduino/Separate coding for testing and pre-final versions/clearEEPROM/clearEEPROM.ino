#include <EEPROM.h>

void clearEEPROM() {
  for (int i = 0; i < EEPROM.length(); i++) {
    EEPROM.write(i, 0);  // Set all EEPROM bytes to 0
  }
  Serial.println("EEPROM cleared!");
}

void setup() {
  Serial.begin(9600);
  clearEEPROM();  
}

void loop() {
}
