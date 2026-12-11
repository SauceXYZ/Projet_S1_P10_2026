#include <Arduino.h>
#define SEND_NEC

#include <IRremote.hpp>
#include "IR.h"
#include "../config.h"



void initIR() {
  pinMode(IR_PIN, OUTPUT);
  IrSender.begin(IR_PIN);
}
void envoyerLiquide(uint8_t liquide) {
  IrSender.sendNEC(IR_ADDRESS, liquide, 0);
}
