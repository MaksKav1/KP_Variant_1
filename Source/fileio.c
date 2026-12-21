#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <string.h>
#include <math.h>
#include "fileio.h"

/**
 * @brief Считывает одно число из входного потока.
 * @param in Входной поток.
 * @param x Адрес переменной для хранения числа.
 * @return 1 - успех, 0 - конец потока,
 *         -1 - неверная запись, -2 - ошибка чтения.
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
 * @brief Выводит результаты одного измерения.
 * @param out Поток вывода.
 * @param record Номер записи.
 * @param x Температура.
 * @param q Текущее значение Q.
 * @param previousQ Предыдущее значение Q.
 * @param first Признак первого измерения.
 * @param state Состояние процесса.
 * @param q0 Базовое значение Q.
 * @return 1 - успешный вывод, 0 - ошибка.
 */
int printMeasurement(FILE *out, int record,
                     double x, double q,
                     double previousQ, int first,
                     ProcessState state, double q0)
{
    const char *name;

    switch (state)
    {
        case STATE_NORMAL:
            name = "НОРМА";
            break;

        case STATE_WARNING:
            name = "ПРЕДУПРЕЖДЕНИЕ";
            break;

        case STATE_ALARM:
            name = "ТРЕВОГА";
            break;

        default:
            return 0;
    }

    if (fprintf(out,
                "\nИзмерение №%d\nX = %.2f\nQ = %.2f\n",
                record, x, q) < 0)
    {
        return 0;
    }

    if (first)
    {
        if (fprintf(out,
                    "Изменение Q = нет предыдущего измерения\n") < 0)
        {
            return 0;
        }
    }
    else
    {
        if (fprintf(out, "Изменение Q = %.2f\n",
                    fabs(q - previousQ)) < 0)
        {
            return 0;
        }
    }

    return fprintf(out,
                   "|Q - Q0| = %.2f\nСостояние: %s\n",
                   fabs(q - q0), name) >= 0;
}

/**
 * @brief Выводит итоговую сводку.
 * @param out Поток вывода.
 * @param records Общее число записей.
 * @param processed Количество корректных измерений.
 * @param errors Количество ошибочных записей.
 * @return 1 - успешный вывод, 0 - ошибка.
 */
int printSummary(FILE *out, int records,
                 int processed, int errors)
{
    if (fprintf(out,
                "\n===== ИТОГ ОБРАБОТКИ =====\n"
                "Всего записей: %d\n"
                "Обработано измерений: %d\n"
                "Ошибочных записей: %d\n",
                records, processed, errors) < 0)
    {
        return 0;
    }

    if (processed == 0)
    {
        if (fprintf(out,
                    "Нет корректных измерений\n") < 0)
        {
            return 0;
        }
    }

    if (processed != MAX_MEASUREMENTS)
    {
        if (fprintf(out,
                    "Внимание: по заданию требуется %d измерений\n",
                    MAX_MEASUREMENTS) < 0)
        {
            return 0;
        }
    }

    return 1;
}

/**
 * @brief Последовательно обрабатывает измерения без массива.
 *        При ручном вводе число 0 завершает обработку.
 * @param in Входной поток.
 * @param out Дополнительный поток вывода или NULL.
 * @param settings Настройки контроля.
 * @return 1 - обработка завершена, 0 - ошибка.
 */
int processStream(FILE *in, FILE *out,
                  ControlSettings settings)
{
    double x;
    double q;
    double previousQ = settings.q0;

    int first = 1;
    int records = 0;
    int processed = 0;
    int errors = 0;
    int result;

    ProcessState state;
    const char *errorMessage;

    printf("\n===== ПОТОКОВАЯ ОБРАБОТКА =====\n");

    while (1)
    {
        if (in == stdin)
        {
            printf("Введите X (0 - завершение ввода): ");
        }

        result = readTemperature(in, &x);

        if (result == 0)
        {
            break;
        }

        if (result == -2)
        {
            printf("Ошибка чтения потока\n");
            return 0;
        }

        if (in == stdin && result == 1 && x == 0)
        {
            break;
        }

        records++;

        errorMessage = NULL;

        if (result == -1)
        {
            errorMessage = "Некорректная запись";
        }
        else if (!(x >= T_MIN && x <= T_MAX))
        {
            errorMessage =
                "Температура вне допустимого диапазона";
        }

        if (errorMessage != NULL)
        {
            errors++;

            printf("Запись №%d: %s\n",
                   records, errorMessage);

            if (out != NULL &&
                fprintf(out, "Запись №%d: %s\n",
                        records, errorMessage) < 0)
            {
                return 0;
            }

            continue;
        }

        q = calculateQ(x);

        state = determineState(x, q, previousQ,
                               first, settings);

        if (!printMeasurement(stdout, records, x, q,
                              previousQ, first,
                              state, settings.q0))
        {
            printf("Ошибка вывода результатов\n");
            return 0;
        }

        if (out != NULL &&
            !printMeasurement(out, records, x, q,
                              previousQ, first,
                              state, settings.q0))
        {
            printf("Ошибка записи результатов\n");
            return 0;
        }

        previousQ = q;
        first = 0;
        processed++;
    }

    if (records == 0)
    {
        printf("Входной поток пуст\n");

        if (out != NULL &&
            fprintf(out, "Входной поток пуст\n") < 0)
        {
            return 0;
        }
    }

    if (!printSummary(stdout, records,
                      processed, errors))
    {
        printf("Ошибка вывода итоговой сводки\n");
        return 0;
    }

    if (out != NULL &&
        !printSummary(out, records, processed, errors))
    {
        printf("Ошибка записи итоговой сводки\n");
        return 0;
    }

    return processed > 0;
}

/**
 * @brief Открывает потоки, запускает обработку
 *        и закрывает файлы.
 * @param filename Имя входного файла.
 * @param useStdin 1 - клавиатура, 0 - файл.
 * @param saveToFile 1 - запись в output.txt,
 *                   0 - только экран.
 * @param settings Настройки контроля.
 * @return 1 - обработка завершена, 0 - ошибка.
 */
int runMonitoring(const char filename[],
                  int useStdin,
                  int saveToFile,
                  ControlSettings settings)
{
    FILE *in = stdin;
    FILE *out = NULL;

    int result;
    int i;

    if (!useStdin)
    {
        if (saveToFile)
        {
            for (i = 0; filename[i] != '\0'; i++)
            {
                char c = filename[i];

                if (!((c >= 'a' && c <= 'z') ||
                      (c >= '0' && c <= '9') ||
                      c == '_' || c == '-' || c == '.'))
                {
                    printf("Укажите простое имя файла "
                           "строчными латинскими буквами, "
                           "без пути\n");

                    return 0;
                }
            }

            if (i == 0 ||
                filename[i - 1] == '.' ||
                strcmp(filename, "output.txt") == 0)
            {
                printf("Недопустимое имя входного файла\n");
                return 0;
            }
        }

        in = fopen(filename, "r");

        if (in == NULL)
        {
            printf("Не удалось открыть файл %s\n",
                   filename);

            return 0;
        }
    }

    if (saveToFile)
    {
        out = fopen("output.txt", "w");

        if (out == NULL)
        {
            printf("Не удалось создать output.txt\n");

            if (in != stdin)
            {
                fclose(in);
            }

            return 0;
        }
    }

    result = processStream(in, out, settings);

    if (in != stdin)
    {
        if (fclose(in) != 0)
        {
            printf("Ошибка закрытия входного файла\n");
            result = 0;
        }
    }
    else
    {
        clearerr(stdin);
    }

    if (out != NULL)
    {
        if (fclose(out) != 0)
        {
            printf("Ошибка записи output.txt\n");
            result = 0;
        }
        else
        {
            printf("Результаты записаны в output.txt\n");
        }
    }
    return result;
}
