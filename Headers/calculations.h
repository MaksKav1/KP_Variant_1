#ifndef CALCULATIONS_H
#define CALCULATIONS_H

#include "config.h"

typedef enum
{
    STATE_NORMAL,
    STATE_WARNING,
    STATE_ALARM
} ProcessState;

/**
 * @brief Вычисляет показатель Q по температуре.
 * @param x Температура реактора, градусы Цельсия.
 * @return Значение Q по математической модели.
 */
double calculateQ(double x);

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
                            ControlSettings settings);

#endif
