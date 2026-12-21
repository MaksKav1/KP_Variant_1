#include <math.h>
#include "calculations.h"

/**
 * @brief Вычисляет показатель Q по температуре.
 * @param x Температура реактора, градусы Цельсия.
 * @return Значение Q по математической модели.
 */
double calculateQ(double x)
{
    if (x < T_LOW)
    {
        return LOW_FACTOR * (x - T_LOW) + Q_LOW_OFFSET;
    }
    else if (x <= T_HIGH)
    {
        return (x - T_CENTER) * (x - T_CENTER)
               / DIVISOR + Q_MIDDLE_OFFSET;
    }
    else
    {
        return HIGH_FACTOR * sqrt(x - T_HIGH + SQRT_OFFSET)
               + Q_HIGH_OFFSET;
    }
}

/**
 * @brief Определяет состояние процесса.
 * @param x Текущая температура.
 * @param q Текущее значение Q.
 * @param previousQ Предыдущее корректное значение Q.
 * @param first Признак первого корректного измерения.
 * @param settings Настройки оперативного контроля.
 * @return Состояние процесса.
 */
ProcessState determineState(double x, double q,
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
