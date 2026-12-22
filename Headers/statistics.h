#ifndef STATISTICS_H
#define STATISTICS_H

#include <stdio.h>
#include "config.h"

typedef struct
{
    int count;
    double sum;
    double min;
    double max;
} Statistics;

/* Устанавливает начальные значения статистики. */
void initStatistics(Statistics *stats);

/* Накапливает статистику для заданного интервала. */
void updateStatistics(Statistics *stats,
                      double q,
                      int index);

/* Вычисляет среднее арифметическое. */
double calculateAverage(Statistics stats);

/* Вычисляет размах значений. */
double calculateRange(Statistics stats);

/* Выводит результаты статистического анализа. */
int printStatistics(FILE *out, Statistics stats);

#endif
