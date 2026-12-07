/*
Projet: Le nom du script
Equipe: Votre numero d'equipe
Auteurs: Les membres auteurs du script
Description: Breve description du script
Date: Derniere date de modification
*/

/*
Inclure les librairies de functions que vous voulez utiliser
*/
#include <LibRobus.h>
#include "robusSerial.h"
#include "../config.h"
#include "cupDetection.h"
#include "Pompe.h"
#include "interaction.h"

int etat = ETAT_ATTENTE;
int choixBoisson = -1;

/*
Variables globales et defines
 -> defines...
 -> L'ensemble des fonctions y ont acces
*/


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
}

/*
Fonctions de boucle infini
 -> Se fait appeler perpetuellement suite au "setup"
*/
void loop() 
{
  int rx = Serial1RX();
  if(rx >= 0)
  {
    Serial.println(rx);
  }
  else if(rx == -1)
  {
    Serial.println("STOP");
    stopCup();
  }
  switch (etat)
  {
    case ETAT_ATTENTE:
      // ETAT ATTENTE
      break;
    
    case ETAT_DEPLACEMENT_VERRRE:
      goToCup(rx);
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
