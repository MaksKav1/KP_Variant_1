#include <math.h>
#include "calculations.h"

/* Вычисляет показатель Q по математической модели. */
double calculateQ(double x)
{
    if (x < T_LOW)
    {
        return LOW_FACTOR * (x - T_LOW)
               + Q_LOW_OFFSET;
    }
    else if (x <= T_HIGH)
    {
        return (x - T_CENTER) * (x - T_CENTER)
               / DIVISOR + Q_MIDDLE_OFFSET;
    }
    else
    {
        return HIGH_FACTOR
               * sqrt(x - T_HIGH + SQRT_OFFSET)
               + Q_HIGH_OFFSET;
    }
}

/* Определяет состояние процесса с учетом приоритета тревоги. */
ProcessState determineState(double x,
                            double q,
                            double previousQ,
                            int first,
                            ControlSettings settings)
{
    if (!first && fabs(q - previousQ) > settings.dqMax)
    {
        return STATE_ALARM;
    }

    if (x < settings.low || x > settings.high)
    {
        return STATE_WARNING;
    }

    return STATE_NORMAL;
}
