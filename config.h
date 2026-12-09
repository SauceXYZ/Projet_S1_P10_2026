#ifndef CONFIG_H
#define CONFIG_H

#define BAUD 115200

#define VID_WIDTH 640
#define VID_CENTER VID_WIDTH/2

#define VITESSE_MAXIMAL 0.2

#define MAX_DEPLACEMENT_OFFSET 100
#define MIN_DEPLACEMNT_OFFSET -100

//PID deplacement vers verre
#define V_KP 0.5
#define V_KI 0
#define V_KD 0
#define V_CLAMP_MAX MAX_DEPLACEMENT_OFFSET
#define V_CLAMP_MIN MIN_DEPLACEMNT_OFFSET

//Reception RPI
#define CUP 'c'
#define STATION 's'

//Pompe
#define PIN_POMPE_DROITE 49
#define PIN_POMPE_GAUCHE 47
#define POMPE_DELAY 1500
#define CHOIX_BOISSON1 0
#define CHOIX_BOISSON2 1
#define VOLUME_LIQUIDE_VERSE 45

//Interaction
#define BOUTONVERTPIN 40
#define BOUTONORANGEPIN 38
#define BOISSON1 "Jus de pomme"
#define BOISSON2 "Jus d'orange"
#define BAUD_RFID 9600


//Etat Boucle Principale
#define ETAT_ATTENTE 0
#define ETAT_INTERACTION 1
#define ETAT_DEPLACEMENT_VERRRE 2
#define ETAT_REMPLISSAGE_VERRE 3
#define ETAT_RETOUR_STATION 4
#define ETAT_REMPLISSAGE_STATION 5

//IR
#define IR_PIN 13

#define IR_ADDRESS 0x00
#define IR_BOISSON1       0x10
#define  IR_BOISSON2        0x11

//Mouvement predefini
#define TEMPS_RECULER 1300
#define VITESSE_RECULER 0.15
#define VITESSE_AVANCER 0.15
#define VITESSE_TOURNER 0.15
#define PULSE_TOURNER180 3980
#define PULSE_TOURNER90 PULSE_TOURNER180/2


//station
#define VOLUME_REMPLISSAGE 125
#define TEMPS_RECULER_STATION 1500

#endif