#include <LibRobus.h>
#include "robusSerial.h"
#include "../config.h"

int serialInit3_3V(unsigned long baud)
{
    Serial1.begin(baud);
    return 0;
    
}

void Serial1RX(int &cup, int &station, int &grosseurCup, int &grosseurStation)
{
    // A line can arrive across several calls to Serial1RX().
    static int data = 0;
    static bool reception = false;
    static bool estNegatif = false;
    static char objet;
    while(Serial1.available() > 0)
    {
        char c = Serial1.read();
        if(c == CUP || c == STATION || c == GROSSEUR_CUP || c == GROSSEUR_STATION )
        {
            objet = c;
        }
        else if(c == '-')
        {
            estNegatif = true;
        }
        else if(c >= '0' && c <= '9')
        {
            data = data * 10 + (c - '0');
            reception = true;
        }
        else if(reception && (c == '\n' || c == '\r'))
        {
            int completedData = data;
            data = 0;
            reception = false;
            if(estNegatif)
            {
                completedData = completedData * -1;
                estNegatif = false;
            }
            if(objet == CUP)
            {
                cup = completedData;
                //station = -3;
                //grosseur = -3;
                return;
            }
            else if(objet == STATION)
            {
                //cup = cup;
                station = completedData;
                //grosseur = -3;
                return;
            }
            else if(objet == GROSSEUR_CUP)
            {
                //cup = -3;
                //station = -3;
                grosseurCup = completedData;
                return;
            }
            else if(objet == GROSSEUR_STATION)
            {
                grosseurStation = completedData;
                return;
            }
        }
    }

    //cup = -3;
    //station = -3;
}
