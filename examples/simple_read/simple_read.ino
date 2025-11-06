#include <Wire.h>
#include "PCA9555.h"

PCA9555 pca1(0x20); // první expander

void setup() {
  Serial.begin(115200);
  Wire.begin();

  pca1.begin();

  // Nastavení pinů
  pca1.pinMode(0, INPUT);   // P0_0 vstup
  pca1.pinMode(1, OUTPUT);  // P0_1 výstup
}

void loop() {
  int stav = pca1.digitalRead(0);
  pca1.digitalWrite(1, stav); // kopíruje vstup na výstup

  Serial.print("P0_0: ");
  Serial.println(stav);
  delay(500);
}
