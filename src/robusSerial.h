#ifndef ROBUS_SERIAL_H
#define ROBUS_SERIAL_H

int serialInit3_3V(unsigned long baud);

void Serial1RX(int &cup, int &station, int &grosseurCup, int &grosseurStation);

#endif
