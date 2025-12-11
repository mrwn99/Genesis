#include <Bluepad32.h>

#define AIN1 33
#define AIN2 25
#define PWMA 32
#define BIN1 27
#define BIN2 14
#define PWMB 26

ControllerPtr myControllers[BP32_MAX_GAMEPADS];

void setup() {
  Serial.begin(115200);
  pinMode(AIN1, OUTPUT); pinMode(AIN2, OUTPUT); pinMode(PWMA, OUTPUT);
  pinMode(BIN1, OUTPUT); pinMode(BIN2, OUTPUT); pinMode(PWMB, OUTPUT);

  // Configuration Bluepad32 intégrée
  BP32.setup(&onConnectedController, &onDisconnectedController);
  BP32.forgetBluetoothKeys(); 
  BP32.enableVirtualDevice(false);
}

void loop() {
  bool dataUpdated = BP32.update();
  if (dataUpdated) {
    for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
      ControllerPtr ctl = myControllers[i];
      if (ctl && ctl->isConnected()) {
        processGamepad(ctl);
      }
    }
  }
  delay(15);
}

void processGamepad(ControllerPtr ctl) {
  // Pilotage Arcade (Joystick Gauche)
  int y = -ctl->axisY(); // Inversé
  int x = ctl->axisX();
  
  if (abs(y) < 15) y = 0;
  if (abs(x) < 15) x = 0;

  long l = y + x;
  long r = y - x;

  l = constrain(l, -511, 511);
  r = constrain(r, -511, 511);

  // Moteur Gauche
  if (l > 0) { digitalWrite(AIN1, HIGH); digitalWrite(AIN2, LOW); }
  else if (l < 0) { digitalWrite(AIN1, LOW); digitalWrite(AIN2, HIGH); }
  else { digitalWrite(AIN1, LOW); digitalWrite(AIN2, LOW); }
  analogWrite(PWMA, map(abs(l), 0, 511, 0, 255));

  // Moteur Droit
  if (r > 0) { digitalWrite(BIN1, HIGH); digitalWrite(BIN2, LOW); }
  else if (r < 0) { digitalWrite(BIN1, LOW); digitalWrite(BIN2, HIGH); }
  else { digitalWrite(BIN1, LOW); digitalWrite(BIN2, LOW); }
  analogWrite(PWMB, map(abs(r), 0, 511, 0, 255));
}

void onConnectedController(ControllerPtr ctl) {
  for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
    if (myControllers[i] == nullptr) {
      myControllers[i] = ctl; break;
    }
  }
}

void onDisconnectedController(ControllerPtr ctl) {
  for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
    if (myControllers[i] == ctl) {
      myControllers[i] = nullptr; break;
    }
  }
}