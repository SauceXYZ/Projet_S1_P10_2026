#include <Arduino.h>
#include "../config.h"

void initInteraction()
{
    pinMode(BOUTONVERTPIN, INPUT_PULLUP);
    pinMode(BOUTONORANGEPIN, INPUT_PULLUP);
}

void receptionRFID()
{
    if(Serial3.available())
    {
        String msg = Serial3.readStringUntil('\n');
        Serial.println(msg);
        msg.trim();
        msg = msg.substring(1, 13);
        Serial.println(msg);
        if(msg == "480073E64D90" || msg == "480073DE9A7F" || msg == "48007593EF41")
        {
            Serial2.println("rfid");
        }
    }
}

void evoyerDebutEcran()
{
    Serial2.println("debut");
    Serial.println("debut");
    delay(300);
}
int interactionEcran(int& etat)
{
    if (digitalRead(BOUTONVERTPIN) == HIGH) {
    Serial2.println("vert");
    Serial.println("vert");
    delay(300);
  }
  if (digitalRead(BOUTONORANGEPIN) == LOW) {
    Serial2.println("orange");
    Serial.println("orange");
    delay(300);
  }

  if (Serial2.available()) 
  {
    String msg = Serial2.readStringUntil('\n');
    msg.trim();
    //Serial.println(msg);
    if(msg == BOISSON1){
      //verser boisson1
      Serial.println("boisson 1");
      etat = ETAT_REMPLISSAGE_VERRE;
      return CHOIX_BOISSON1;
    }
    else if(msg == BOISSON2){
      Serial.println("boisson 2");
      //verser boisson2
      etat=ETAT_REMPLISSAGE_VERRE;
      return CHOIX_BOISSON2;
    }
    else if(msg == "annuler"){
      Serial.println("retour");
      etat = ETAT_ATTENTE;
      return -1;
    }
  }
  if(SKIP_RFID)
  {
    Serial2.println("rfid");

  }
  receptionRFID();
  return -1;
}

