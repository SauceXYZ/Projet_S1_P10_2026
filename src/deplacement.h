#ifndef DEPLACEMENT_H
#define DEPLACEMENT_H

void avance_offset(float offset); // offset 0 = droit, offset < 0 gauche, offset > 0 droit
void recule_temps(int ms);
void avance_temps(int ms);
void tourner180(void);
void scanCup(void);
bool scanCupStep(void);


#endif