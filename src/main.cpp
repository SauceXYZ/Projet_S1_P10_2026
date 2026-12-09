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
#include "deplacement.h"
#include "IR.h"

int etat = ETAT_ATTENTE;
int choixBoisson = -1;
int niveauLiquide1 = 0;
int niveauLiquide2 = 0;
char objetDetecte = ' ';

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
  if(etat != ETAT_INTERACTION)
  {
     rx = Serial1RX(objetDetecte);
  if(rx >= 0 && rx < VID_WIDTH)
  {
    Serial.println(rx);
  }
  else if(rx == -2)
  {
    stopCup();
  }
  else if(rx < 0 && rx != -3 && rx != -2)
  {
    Serial.println("STOP");
    Serial2.println("attente");
    //stopCup();
  }
  }
  
  switch (etat)
  {
    case ETAT_ATTENTE:
       if(rx >= 0 && rx < VID_WIDTH && objetDetecte == CUP)
        {
          Serial.println("En route!");
          Serial2.println("deplacement");
          etat = ETAT_DEPLACEMENT_VERRRE;
        }
        else
        {
          scanCup();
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
        AX_BuzzerON(50,100);
        evoyerDebutEcran();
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
    Serial.println("Remplissage du verre");
      if(choixBoisson == CHOIX_BOISSON1)
      {
        Serial.println("Actionner pompe gauche");
        actionner_pompe_Gauche();
      }
      else if(choixBoisson == CHOIX_BOISSON2)
      {
        Serial.println("Actionner pompe droite");
        actionner_pompe_Droite();
      }
      else
      {
        Serial.println("Erreur de choix de boisson");
      }
      delay(1000);
      recule_temps(TEMPS_RECULER);
      tourner180();
      etat = ETAT_RETOUR_STATION;
      niveauLiquide1 -= VOLUME_LIQUIDE_VERSE;
      niveauLiquide2 -= VOLUME_LIQUIDE_VERSE;
      break;
    case ETAT_RETOUR_STATION:
      if(rx >= 0 && objetDetecte == STATION)
      {
        goToCup(rx);
      }
      else if(rx == -2)
      {
        stopCup();
        Serial.println("Arrivee a la station");
        etat = ETAT_REMPLISSAGE_STATION;
      }
      else if(rx == -1)
      {
        Serial.println("J'ai perdu la station");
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
    case ETAT_REMPLISSAGE_STATION:
      if(niveauLiquide1 < VOLUME_REMPLISSAGE)
      {
        Serial.println("Remplissage boisson 1");
        actionner_pompe_Gauche();
        niveauLiquide1 += VOLUME_REMPLISSAGE;
      }
      if(niveauLiquide2 < VOLUME_REMPLISSAGE)
      {
        Serial.println("Remplissage boisson 2");
        actionner_pompe_Droite();
        niveauLiquide2 += VOLUME_REMPLISSAGE;
      }

      recule_temps(TEMPS_RECULER_STATION);
      tourner180();

      etat = ETAT_ATTENTE;
      break;

    default:
      break;
  }
  
}
