#include <stdio.h>
#include <string.h>
#include <math.h>
#include "fileio.h"

/**
 * @brief Считывает одно число из потока (одно число на строку).
 * @param in Входной поток.
 * @param x Адрес переменной для хранения числа.
 * @return 1 - успех, 0 - конец потока, -1 - неверная запись,
 *         -2 - ошибка чтения.
 */
int readTemperature(FILE *in, double *x)
{
    double value;
    char ch;
    int result = fscanf(in, "%lf", &value);
    int tail;

    if (result == EOF)
    {
        return ferror(in) ? -2 : 0;
    }
    if (result != 1)
    {
        fscanf(in, "%*[^\n]");
        fscanf(in, "%*1[\n]");
        return ferror(in) ? -2 : -1;
    }

    /* После числа допустимы только пробельные символы до конца строки. */
    fscanf(in, "%*[ \t\r]");
    tail = fscanf(in, "%c", &ch);
    if (ferror(in))
    {
        return -2;
    }
    if (tail == 1 && ch != '\n')
    {
        fscanf(in, "%*[^\n]");
        fscanf(in, "%*1[\n]");
        return ferror(in) ? -2 : -1;
    }

    *x = value;
    return 1;
}

/**
 * @brief Выводит результаты одного измерения в указанный поток.
 * @param out Поток вывода.
 * @param record Номер записи.
 * @param x Температура.
 * @param q Текущее значение Q.
 * @param previousQ Предыдущее корректное значение Q.
 * @param first Признак первого корректного измерения.
 * @param state Состояние процесса.
 * @param q0 Базовое значение для справочного отклонения.
 * @return 1 - успешный вывод, 0 - ошибка.
 */
int printMeasurement(FILE *out, int record, double x, double q,
                     double previousQ, int first, ProcessState state,
                     double q0)
{
    const char *name;
    switch (state)
    {
        case STATE_NORMAL: name = "НОРМА"; break;
        case STATE_WARNING: name = "ПРЕДУПРЕЖДЕНИЕ"; break;
        case STATE_ALARM: name = "ТРЕВОГА"; break;
        default: return 0;
    }

    if (fprintf(out, "\nИзмерение №%d\nX = %.2f\nQ = %.2f\n",
                record, x, q) < 0)
    {
        return 0;
    }
    if (first)
    {
        if (fprintf(out, "Изменение Q = нет предыдущего измерения\n") < 0)
            return 0;
    }
    else if (fprintf(out, "Изменение Q = %.2f\n",
                     fabs(q - previousQ)) < 0)
    {
        return 0;
    }
    return fprintf(out, "|Q - Q0| = %.2f\nСостояние: %s\n",
                   fabs(q - q0), name) >= 0;
}

/**
 * @brief Выводит итоговую сводку в указанный поток.
 * @param out Поток вывода.
 * @param records Общее число записей
