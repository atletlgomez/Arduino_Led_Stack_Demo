#include <Arduino.h>


int leds[] = {2, 3, 4, 5, 6, 7};
int ledAmount = 6;


//Current Position
int pos = 0;

//Led Controls
void ledOn(int ledPin) {
  digitalWrite(ledPin, HIGH);
};

void ledOff(int ledPin) {
  digitalWrite(ledPin, LOW);
};

//JoyStick Controls
const int xPin = A2;


//Recording
//record and make this act like a rewind/undo 
int record[] = {0, 0, 0, 0, 0};

void recording(int pos) {

  for (int i = 1; i <= 4; ++i) {
    record[i - 1] = record[i];
  }

  record[4] = pos;
}

void lastFiveMoves() {
  for (int i = 4; i >= 0; --i) {
    if (record[i] != -1) {
      ledOff(leds[pos]);
      pos = record[i];
      ledOn(leds[pos]);
      record[i] = -1;
      break;   // only undo one move
    }
  }
}



//Traversing Leds
void move(int xValue) {
  if (xValue < 200 && pos < ledAmount - 1) {
    ledOff(leds[pos]);
    recording(pos);
    pos++;
    ledOn(leds[pos]);
    delay(200);
  };

  if (xValue > 800 && pos > 0) {
    ledOff(leds[pos]);
    recording(pos);
    pos--;
    ledOn(leds[pos]);
    delay(200);
  }
}





void setup() {
  Serial.begin(9600);
  pinMode(xPin, INPUT);
  pinMode(8, INPUT_PULLUP);


  for (int i = 0; i < ledAmount; i++) {
  pinMode(leds[i], OUTPUT);
  };

  //first light stays on
  ledOn(leds[pos]);
}

void loop() {
  //0 - 1023;
  int rewindButtonState = digitalRead(8);
  int xValue = analogRead(xPin);

  if(rewindButtonState == LOW) {
    lastFiveMoves();
  };

  move(xValue);



  Serial.print("RECORD: ");
  for (int moves : record) {
    Serial.print(moves);
    Serial.print(" ");
  };


  Serial.println();


  delay(200);


}

