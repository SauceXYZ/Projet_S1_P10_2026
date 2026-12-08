/*
Inclure les librairies de functions que vous voulez utiliser
*/
#include <Arduino.h>
#include <LibRobus.h>
#include "robusSerial.h"
#include "../config.h"
#include "cupDetection.h"
#include "Pompe.h"
#include "interaction.h"
#include "IR.h"

int etat = ETAT_ATTENTE;
int choixBoisson = -1;


/*
Fonctions d'initialisation (setup)
 -> Se fait appeler au debut du programme
 -> Se fait appeler seulement un fois
 -> Generalement on y initilise les varibbles globales
*/
void setup(){
  BoardInit();
  Serial.begin(BAUD);
  Serial2.begin(BAUD);
  Serial3.begin(BAUD_RFID);
  serialInit3_3V(BAUD);
  initInteraction();
  initPompe();
  delay(100);
  Serial.println("Initialisation complete");

  Serial2.println("Initialisation complete");
}

/*
Fonctions de boucle infini
 -> Se fait appeler perpetuellement suite au "setup"
*/
void loop() 
{
  static int rx = -3;
  rx = Serial1RX();
  if(rx >= 0)
  {
    Serial.println(rx);
  }
  else if(rx < 0 && rx != -3)
  {
    Serial.println("STOP");
    Serial2.println("debut");
    stopCup();
  }
  
  switch (etat)
  {
    case ETAT_ATTENTE:
       if(rx >= 0)
        {
          Serial.println("En route!");
          Serial2.println("deplacement");
          etat = ETAT_DEPLACEMENT_VERRRE;
        }
        else
        {
          Serial2.println("attente");
          delay(500);
        }
      break;
    
    case ETAT_DEPLACEMENT_VERRRE:
      if(rx >= 0)
      {
        goToCup(rx);
      }
      else if(rx == -2)
      {
        stopCup();
        Serial.println("Arrivee au verre");
        etat = ETAT_INTERACTION;
      }
      else if(rx == -1)
      {
        Serial.println("J'ai perdu le verre");
        stopCup();
      }
      else if(rx == -3)
      {
       break; 
      }
      else
      {
        Serial.println("Erreur de detection");
        stopCup();
      }
      break;
    
    case ETAT_INTERACTION:
      choixBoisson = interactionEcran(etat);
      break;
    case ETAT_REMPLISSAGE_VERRE:
      if(choixBoisson == CHOIX_BOISSON1)
      {
        actionner_pompe_Gauche();
      }
      else if(choixBoisson == CHOIX_BOISSON2)
      {
        actionner_pompe_Droite();
      }
      delay(1000);
      etat = ETAT_RETOUR_STATION;
      break;
    case ETAT_RETOUR_STATION:
    // a faire
      break;
    case ETAT_REMPLISSAGE_STATION:
      // a faire
      break;

    default:
      break;
  }
  
}
