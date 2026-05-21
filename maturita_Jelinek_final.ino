#include <BleGamepad.h>

BleGamepad bleGamepad("ESP32 Maturitní Controler", "Michal", 100);

//joystick levý
const int joyLX = 32;
const int joyLY = 33;
const int joyLSW = 18;

//joystick pravý
const int joyRX = 34;
const int joyRY = 35;
const int joyRSW = 19;

//ABXY
const int buttonA = 25;
const int buttonB = 26;
const int buttonX = 27;
const int buttonY = 14;

//D-PAD
const int dUp = 12;
const int dDown = 13;
const int dLeft = 22;
const int dRight = 23;

//LT,LB,RT,RB
const int LB = 16;
const int LT = 17;
const int RB = 4;
const int RT = 5;

void setup() {

  Serial.begin(115200);

  bleGamepad.begin();

  //ABXY
  pinMode(buttonA, INPUT_PULLUP);
  pinMode(buttonB, INPUT_PULLUP);
  pinMode(buttonX, INPUT_PULLUP);
  pinMode(buttonY, INPUT_PULLUP);

  //D-PAD
  pinMode(dUp, INPUT_PULLUP);
  pinMode(dDown, INPUT_PULLUP);
  pinMode(dLeft, INPUT_PULLUP);
  pinMode(dRight, INPUT_PULLUP);

  //LT,LB,RT,RB
  pinMode(LB, INPUT_PULLUP);
  pinMode(LT, INPUT_PULLUP);
  pinMode(RB, INPUT_PULLUP);
  pinMode(RT, INPUT_PULLUP);

  //Stisk joysticků
  pinMode(joyLSW, INPUT_PULLUP);
  pinMode(joyRSW, INPUT_PULLUP);

  Serial.println("CONTROLLER READY");
}

void loop() {

  //Čtení joysticků
  int LX = analogRead(joyLX);
  int LY = analogRead(joyLY);

  int RX = analogRead(joyRX);
  int RY = analogRead(joyRY);

  //Mapování
  LX = map(LX, 0, 4095, -100, 100);
  LY = map(LY, 0, 4095, 100, -100);

  RX = map(RX, 0, 4095, -32767, 32767);
  RY = map(RY, 0, 4095, 32767, -32767);

  //Deadzone
  if (abs(LX) < 10) LX = 0;
  if (abs(LY) < 10) LY = 0;

  if (abs(RX) < 2500) RX = 0;
  if (abs(RY) < 2500) RY = 0;


  if (bleGamepad.isConnected()) {

    bleGamepad.setAxes(LX, LY, 0, 0, 0, 0);

    //A
  if (!digitalRead(buttonA)) {
    bleGamepad.press(BUTTON_1);
  } else {
    bleGamepad.release(BUTTON_1);
  }

  //B
  if (!digitalRead(buttonB)) {
    bleGamepad.press(BUTTON_2);
  } else {
    bleGamepad.release(BUTTON_2);
  }

  //X
  if (!digitalRead(buttonX)) {
    bleGamepad.press(BUTTON_3);
  } else {
    bleGamepad.release(BUTTON_3);
  }

  //Y
  if (!digitalRead(buttonY)) {
    bleGamepad.press(BUTTON_4);
  } else {
    bleGamepad.release(BUTTON_4);
  }

  //D-PAD
  if (!digitalRead(dUp)) {
    bleGamepad.press(BUTTON_5);
  } else {
    bleGamepad.release(BUTTON_5);
  }

  if (!digitalRead(dDown)) {
    bleGamepad.press(BUTTON_6);
  } else {
    bleGamepad.release(BUTTON_6);
  }

  if (!digitalRead(dLeft)) {
    bleGamepad.press(BUTTON_7);
  } else {
   bleGamepad.release(BUTTON_7);
  }

  if (!digitalRead(dRight)) {
    bleGamepad.press(BUTTON_8);
  } else {
    bleGamepad.release(BUTTON_8);
  }

  //LB
  if (!digitalRead(LB)) {
    bleGamepad.press(BUTTON_9);
  } else {
    bleGamepad.release(BUTTON_9);
  }

  //LT
  if (!digitalRead(LT)) {
    bleGamepad.press(BUTTON_10);
  } else {
    bleGamepad.release(BUTTON_10);
  } 

  //RB
  if (!digitalRead(RB)) {
    bleGamepad.press(BUTTON_11);
  } else {
    bleGamepad.release(BUTTON_11);
  }

  //RT
  if (!digitalRead(RT)) {
    bleGamepad.press(BUTTON_12);
  } else {
    bleGamepad.release(BUTTON_12);
  }

  //Stisk levého joysticku
  if (!digitalRead(joyLSW)) {
    bleGamepad.press(BUTTON_13);
  } else {
    bleGamepad.release(BUTTON_13);
  }

  //Stisk pravého joysticku
  if (!digitalRead(joyRSW)) {
    bleGamepad.press(BUTTON_14);
  } else {
    bleGamepad.release(BUTTON_14);
  }
}

  //serial debug
  Serial.print("LX: ");
  Serial.print(LX);

  Serial.print("  LY: ");
  Serial.print(LY);

  Serial.print("  RX: ");
  Serial.print(RX);

  Serial.print("  RY: ");
  Serial.println(RY);
  
  delay(10);
}