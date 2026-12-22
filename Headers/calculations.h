#ifndef CALCULATIONS_H
#define CALCULATIONS_H

#include "config.h"

typedef enum
{
    STATE_NORMAL,
    STATE_WARNING,
    STATE_ALARM
} ProcessState;

/* Вычисляет показатель Q по температуре x. */
double calculateQ(double x);

/* Определяет состояние технологического процесса. */
ProcessState determineState(double x,
                            double q,
                            double previousQ,
                            int first,
                            ControlSettings settings);

#endif
