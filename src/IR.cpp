#include <Arduino.h>
#include <IRremote.hpp>
#include "IR.h"
#include "../config.h"

#define SEND_NEC

//static IRsend IrSender;

void initIR() {
  IrSender.begin(IR_PIN);
}
void envoyerLiquide(uint8_t liquide) {
  IrSender.sendNEC(IR_ADDRESS, liquide, 0);
}

// int main(void) {
//   init();
//   Serial.begin(9600);
//   IrSender.begin(IR_PIN);

//   while (1) {
//     Serial.println("Entrez 1 pour Rhum, 0 pour Coke :");

//     // Attend un '0' ou un '1' (ignore \n, \r, etc.)
//     char choix = 0;
//     while (choix != '0' && choix != '1') {
//       if (Serial.available() > 0) {
//         choix = Serial.read();
//       }
//     }

//     if (choix == '1') {
//       envoyerLiquide(RUM);
//       Serial.println("IR RHUM envoye");
//     } else {
//       envoyerLiquide(COKE);
//       Serial.println("IR COKE envoye");
//     }
//   }

//   return 0;
// }