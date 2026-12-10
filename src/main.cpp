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
int positionCup = -3;
int grosseurCup = -3;
int positionStation = -3;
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
  if(etat != ETAT_INTERACTION)
  {
    Serial1RX(positionCup, positionStation, grosseurCup);
    if(positionCup >= 0 && positionCup < VID_WIDTH)
    {
      Serial.println(positionCup);
    }
    else if(positionCup == -2)
    {
      Serial.println("STOP");
      stopCup();
    }
    else if(positionCup < 0 && positionCup != -3 && positionCup != -2)
    {
      Serial2.println("attente");
      //stopCup();
    }
  }

  switch (etat)
  {
    case ETAT_ATTENTE:
       if(positionCup >= 0 && positionCup < VID_WIDTH)
        {
          Serial.println("En route!");
          Serial2.println("deplacement");
          stopCup();
          delay(250);
          etat = ETAT_DEPLACEMENT_VERRRE;
        }
        else
        {
          scanCup();
        }
      break;
    
    case ETAT_DEPLACEMENT_VERRRE:
      if(positionCup >= 0)
      {
        goToCup(positionCup);
      }
      else if(positionCup == -2)
      {
        stopCup();
        Serial.println("Arrivee au verre");
        AX_BuzzerON(50,100);
        evoyerDebutEcran();
        etat = ETAT_INTERACTION;
      }
      else if(positionCup == -1)
      {
        Serial.println("J'ai perdu le verre");
        stopCup();
      }
      else if(positionCup == -3)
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
      if(SKIP_INTERACTION)
      {
        choixBoisson = CHOIX_BOISSON1;
        etat = ETAT_REMPLISSAGE_VERRE;
        break;
      }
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
      etat = ETAT_RETOUR_MAISON;
      niveauLiquide1 -= VOLUME_LIQUIDE_VERSE;
      niveauLiquide2 -= VOLUME_LIQUIDE_VERSE;
      break;
    case ETAT_RETOUR_MAISON:
      static bool vaVersMaison = false;
      if(!vaVersMaison)
      {
        Serial.print("Pos station"); Serial.println(positionStation);
      }
      while(positionStation <= 0 && !vaVersMaison)
      {
        Serial1RX(positionCup, positionStation, grosseurCup);
        if(positionStation<=0)
        {
          scanCup();
        }
      }
      vaVersMaison = true;
      if(positionCup > 0 && vaVersMaison && grosseurCup < STATION_GROSSEUR_CUP)
      {
        goToCup(positionCup);
      }
      else if ((positionCup == -2 || positionCup == -1) && vaVersMaison)
      {
        stopCup();
        delay(250);
        tourner180();
        vaVersMaison = false;
        etat = ETAT_REMPLISSAGE_STATION;
        stopCup();
        while(true);
      }

      break;
    case ETAT_REMPLISSAGE_STATION:

      recule_temps(TEMPS_RECULER_STATION);

      if(niveauLiquide1 < VOLUME_REMPLISSAGE)
      {
        Serial.println("Remplissage boisson 1");
        niveauLiquide1 += VOLUME_REMPLISSAGE;
      }
      if(niveauLiquide2 < VOLUME_REMPLISSAGE)
      {
        Serial.println("Remplissage boisson 2");
        niveauLiquide2 += VOLUME_REMPLISSAGE;
      }

      avance_temps(TEMPS_AVANCE_STATION);
      etat = ETAT_ATTENTE;
      break;

    default:
      break;
  }
  
}
