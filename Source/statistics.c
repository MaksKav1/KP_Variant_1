#include "statistics.h"

/* Инициализирует структуру статистических данных. */
void initStatistics(Statistics *stats)
{
    stats->count = 0;
    stats->sum = 0;
    stats->min = 0;
    stats->max = 0;
}

/* Накапливает значения Q из заданного интервала. */
void updateStatistics(Statistics *stats,
                      double q,
                      int index)
{
    if (index < STAT_START || index > STAT_END)
    {
        return;
    }

    if (stats->count == 0)
    {
        stats->min = q;
        stats->max = q;
    }
    else
    {
        if (q < stats->min)
        {
            stats->min = q;
        }

        if (q > stats->max)
        {
            stats->max = q;
        }
    }

    stats->sum += q;
    stats->count++;
}

/* Возвращает среднее арифметическое. */
double calculateAverage(Statistics stats)
{
    if (stats.count == 0)
    {
        return 0;
    }

    return stats.sum / stats.count;
}

/* Возвращает размах значений. */
double calculateRange(Statistics stats)
{
    return stats.max - stats.min;
}

/* Выводит статистическую сводку в заданный поток. */
int printStatistics(FILE *out, Statistics stats)
{
    int required = STAT_END - STAT_START + 1;

    if (fprintf(out,
                "\n===== СТАТИСТИЧЕСКИЙ АНАЛИЗ =====\n"
                "Интервал: Q[%d..%d]\n",
                STAT_START, STAT_END) < 0)
    {
        return 0;
    }

    if (stats.count != required)
    {
        return fprintf(out,
                       "Недостаточно данных для анализа\n"
                       "Получено значений: %d из %d\n",
                       stats.count, required) >= 0;
    }

    return fprintf(out,
                   "Количество значений: %d\n"
                   "Среднее арифметическое: %.4f\n"
                   "Минимум: %.4f\n"
                   "Максимум: %.4f\n"
                   "Размах: %.4f\n",
                   stats.count,
                   calculateAverage(stats),
                   stats.min,
                   stats.max,
                   calculateRange(stats)) >= 0;
}
