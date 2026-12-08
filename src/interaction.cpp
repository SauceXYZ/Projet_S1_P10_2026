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
        msg.trim();
        msg = msg.substring(1, 13);
        //Serial.println(msg);
        if(msg == "480073E64D90")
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
  /*Serial1.println("Rhum");
  delay(2000);
  Serial1.println("Coke");
  delay(2000);*/
  if (Serial2.available()) 
  {
    String msg = Serial2.readStringUntil('\n');
    msg.trim();
    // if(msg == BOISSON1){
    //   //verser boisson1
    //   Serial.println("boisson 1");
    //   etat = ETAT_REMPLISSAGE_VERRE;
    //   return CHOIX_BOISSON1;
    //}
    // if(msg == BOISSON2){
    //   Serial.println("boisson 2");
    //   //verser boisson2
    //   etat=ETAT_REMPLISSAGE_VERRE;
    //   return CHOIX_BOISSON2;
    //}
  }

  receptionRFID();
  return -1;
}

