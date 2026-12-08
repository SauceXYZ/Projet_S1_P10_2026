#include "deplacement.h"
#include <LibRobus.h>
#include "../config.h"

float clamp(float max, float min, float valeur)
{
    if(valeur > max)
    {
        valeur = max;
    }
    else if(valeur < min)
    {
        valeur = min;
    }
    return valeur;
}

void avance_offset(float offset)
{
    offset = clamp(1, -1, offset / MAX_DEPLACEMENT_OFFSET);
    float vitesseDroit = MaxSpeed * (1.0f -max(0.0f, offset));
    float vitesseGauche = MaxSpeed * (1.0f -max(0.0f, -offset));

    MOTOR_SetSpeed(RIGHT, vitesseDroit);
    MOTOR_SetSpeed(LEFT, vitesseGauche);
}

void recule_temps(int ms)
{
    MOTOR_SetSpeed(RIGHT, -VITESSE_RECULER);
    MOTOR_SetSpeed(LEFT, -VITESSE_RECULER);
    delay(ms);
    MOTOR_SetSpeed(RIGHT, 0);
    MOTOR_SetSpeed(LEFT, 0);
}

void avance_temps(int ms)
{
    MOTOR_SetSpeed(RIGHT, VITESSE_AVANCER);
    MOTOR_SetSpeed(LEFT, VITESSE_AVANCER);
    delay(ms);
    MOTOR_SetSpeed(RIGHT, 0);
    MOTOR_SetSpeed(LEFT, 0);
}

void tourner180(void)
{
    ENCODER_Reset(RIGHT);
    ENCODER_Reset(LEFT);
    MOTOR_SetSpeed(RIGHT, VITESSE_TOURNER180);
    MOTOR_SetSpeed(LEFT, -VITESSE_TOURNER180);
    while(ENCODER_Read(RIGHT) < PULSE_TOURNER180 || ENCODER_Read(LEFT) > -PULSE_TOURNER180);
    MOTOR_SetSpeed(RIGHT, 0);
    MOTOR_SetSpeed(LEFT, 0);
}