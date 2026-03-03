// ===== MOTORS =====
const int MR2 = 8, MR1 = 9, ML2 = 10, ML1 = 11;
const int ENL = 5, ENR = 6;

// ===== SENSORS =====
#include <QTRSensors.h>

#define NUM_SENSORS 8
#define THRESHOLD 500

QTRSensors qtr;
uint16_t sensorValues[NUM_SENSORS];

// ===== SETUP =====
void setup() {
  pinMode(MR1, OUTPUT); 
  pinMode(MR2, OUTPUT);
  pinMode(ML1, OUTPUT); 
  pinMode(ML2, OUTPUT);
  pinMode(ENR, OUTPUT); 
  pinMode(ENL, OUTPUT);
  Serial.begin(9600);
  Serial.println("START");

  qtr.setTypeAnalog();
  qtr.setSensorPins((const uint8_t[]){A7,A6,A5,A4,A3,A2,A1,A0}, NUM_SENSORS);
}

void loop(){
  int pos = fpos();
  int speedR;
  int speedL;

  
  if(pos > 0){
    speedL = 200;
    speedR /= abs(pos);
  }
  else if(pos < 0){
    speedL /= abs(pos);
    speedR = 200;
  }
  else{
    speedL = 250;
    speedR = 250;
  }
  move(speedR, speedL);
}

// ===== Рух =====
int fpos(){
  int pos;
  qtr.read(sensorValues);

  uint8_t pattern = 0; 

  for(int i = 0; i < NUM_SENSORS; i++)
  {
    if(sensorValues[i] > THRESHOLD)
    {
      pattern |= (1 << (7 - i));  
      // записуємо біт у число
    }
  }

  Serial.println(pattern, BIN);  // виведе 11000 і т.д.

  switch (pattern) {
    case 0b00011000: pos = 0; break;
    case 0b00010000: pos = 0; break;//forward
    case 0b00001000: pos = 0; break;
    case 0b00111000: pos = -2; break;
    case 0b00011100: pos = 2; break;
    case 0b00111100: pos = 0; break;

    case 0b10000000: pos = -4; break;
    case 0b11000000: pos = -4; break;
    case 0b11100000: pos = -3; break;//left
    case 0b01100000: pos = -3; break;
    case 0b01000000: pos = -3; break;
    case 0b00100000: pos = -2; break;
    case 0b01110000: pos = -3; break;
    case 0b11110000: pos = -5; break;

    case 0b00000001: pos = 4; break;
    case 0b00000011: pos = 4; break;
    case 0b00000111: pos = 3; break;//right
    case 0b00000110: pos = 3; break;
    case 0b00000010: pos = 3; break;
    case 0b00000100: pos = 2; break;
    case 0b00001110: pos = 3; break;
    case 0b00001111: pos = 5; break;

    //case 0b00000: move(255, 255, 1,0,0,1); break; //back
    //default: move(255, 255, 1,0,0,1); break; //def
  }
  return pos;
}

void move(int speedL, int speedR) {
  digitalWrite(ML1, speedL > 0); digitalWrite(ML2, speedL < 0);
  digitalWrite(MR1, speedR < 0); digitalWrite(MR2, speedR > 0);
  analogWrite(ENL, abs(speedL));
  analogWrite(ENR, abs(speedR));
}
