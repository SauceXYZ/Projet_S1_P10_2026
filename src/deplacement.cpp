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
    float vitesseDroit = VITESSE_MAXIMAL * (1.0f -max(0.0f, offset));
    float vitesseGauche = VITESSE_MAXIMAL * (1.0f -max(0.0f, -offset));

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
    MOTOR_SetSpeed(RIGHT, VITESSE_TOURNER);
    MOTOR_SetSpeed(LEFT, -VITESSE_TOURNER);
    while(ENCODER_Read(RIGHT) < PULSE_TOURNER180 || ENCODER_Read(LEFT) > -PULSE_TOURNER180);
    MOTOR_SetSpeed(RIGHT, 0);
    MOTOR_SetSpeed(LEFT, 0);
}

void scanCup(void)
{
    static bool scanning = false;
    static bool tournerDroite = false;
    static bool retourCentre = false;
    if(!scanning)
    {
        scanning = true;
        MOTOR_SetSpeed(RIGHT, VITESSE_TOURNER);
        MOTOR_SetSpeed(LEFT, -VITESSE_TOURNER);
        ENCODER_Reset(RIGHT);
        ENCODER_Reset(LEFT);
        tournerDroite = true;
    }
    if((ENCODER_Read(RIGHT) >= PULSE_TOURNER90 || ENCODER_Read(LEFT) <= -PULSE_TOURNER90) && tournerDroite)
    {
        tournerDroite = false;
        MOTOR_SetSpeed(RIGHT, -VITESSE_TOURNER);
        MOTOR_SetSpeed(LEFT, VITESSE_TOURNER);
        ENCODER_Reset(RIGHT);
        ENCODER_Reset(LEFT);
    }
    else if((ENCODER_Read(RIGHT) <= -PULSE_TOURNER180 || ENCODER_Read(LEFT) >= PULSE_TOURNER180) && !tournerDroite && !retourCentre)
    {
        MOTOR_SetSpeed(RIGHT, VITESSE_TOURNER);
        MOTOR_SetSpeed(LEFT, -VITESSE_TOURNER);
        ENCODER_Reset(RIGHT);
        ENCODER_Reset(LEFT);
        retourCentre = true;
    }
    else if((ENCODER_Read(RIGHT) >= PULSE_TOURNER90 || ENCODER_Read(LEFT) <= -PULSE_TOURNER90) && !tournerDroite && retourCentre)
    {
        MOTOR_SetSpeed(RIGHT, 0);
        MOTOR_SetSpeed(LEFT, 0);
        ENCODER_Reset(RIGHT);
        ENCODER_Reset(RIGHT);
        scanning = false;
        retourCentre = false;
    }
}

bool scanCupStep(void)
{
    static_assert(SCAN_CUP_ANGLE > 0 && SCAN_CUP_ANGLE % 5 == 0,
                  "SCAN_CUP_ANGLE must be a positive multiple of 5");
    constexpr int stepsPerSide = SCAN_CUP_ANGLE / 5;
    constexpr int stepsPerSweep = 4 * stepsPerSide;

    static int step = 0;
    static long target = 0;
    static bool moving = false;

    const int direction = (step < stepsPerSide || step >= 3 * stepsPerSide) ? 1 : -1;
    if(!moving)
    {
        if(step == 0)
        {
            ENCODER_Reset(RIGHT);
            ENCODER_Reset(LEFT);
            target = 0;
        }
        target += direction * (PULSE_TOURNER5);
        MOTOR_SetSpeed(RIGHT, direction * VITESSE_TOURNER);
        MOTOR_SetSpeed(LEFT, -direction * VITESSE_TOURNER);
        moving = true;
        return false;
    }

    if(direction * ENCODER_Read(RIGHT) < direction * target &&
       -direction * ENCODER_Read(LEFT) < direction * target)
    {
        return false;
    }

    MOTOR_SetSpeed(RIGHT, 0);
    MOTOR_SetSpeed(LEFT, 0);
    moving = false;
    step = (step + 1) % stepsPerSweep;
    return true;
}
