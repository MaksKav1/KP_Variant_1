#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <string.h>
#include <math.h>
#include "fileio.h"

/*
 * Читает одно измерение.
 *  1 - успешное чтение;
 *  0 - конец потока;
 * -1 - некорректная запись;
 * -2 - ошибка чтения.
 */
int readTemperature(FILE *in, double *x)
{
    char line[128];
    char tail;
    int c;

    if (fgets(line, sizeof(line), in) == NULL)
    {
        if (ferror(in))
        {
            return -2;
        }

        return 0;
    }

    /* Обработка слишком длинной строки. */
    if (strchr(line, '\n') == NULL && !feof(in))
    {
        c = fgetc(in);

        if (c != '\n' && c != EOF)
        {
            while (c != '\n' && c != EOF)
            {
                c = fgetc(in);
            }

            return ferror(in) ? -2 : -1;
        }

        if (ferror(in))
        {
            return -2;
        }
    }

    if (sscanf(line, "%lf %c", x, &tail) != 1)
    {
        return -1;
    }

    return 1;
}

/* Проверяет имя входного файла. */
int isValidFilename(const char *filename,
                    int saveToFile)
{
    if (filename[0] == '\0')
    {
        return 0;
    }

    if (saveToFile)
    {
        if (strcmp(filename, "output.txt") == 0 ||
            strcmp(filename, "./output.txt") == 0 ||
            strcmp(filename, ".\\output.txt") == 0)
        {
            return 0;
        }
    }

    return 1;
}

/* Выводит результаты одного измерения. */
int printMeasurement(FILE *out,
                     int record,
                     double x,
                     double q,
                     double previousQ,
                     int first,
                     ProcessState state,
                     double q0)
{
    const char *stateName;

    switch (state)
    {
        case STATE_NORMAL:
            stateName = "НОРМА";
            break;

        case STATE_WARNING:
            stateName = "ПРЕДУПРЕЖДЕНИЕ";
            break;

        case STATE_ALARM:
            stateName = "ТРЕВОГА";
            break;

        default:
            stateName = "НЕИЗВЕСТНО";
            break;
    }

    if (fprintf(out,
                "\nИзмерение №%d\n"
                "X = %.2f\n"
                "Q = %.2f\n",
                record, x, q) < 0)
    {
        return 0;
    }

    if (first)
    {
        if (fprintf(out,
                    "Нет предыдущего измерения\n") < 0)
        {
            return 0;
        }
    }
    else
    {
        if (fprintf(out,
                    "Изменение Q = %.2f\n",
                    fabs(q - previousQ)) < 0)
        {
            return 0;
        }
    }

    return fprintf(out,
                   "|Q - Q0| = %.2f\n"
                   "Состояние: %s\n",
                   fabs(q - q0),
                   stateName) >= 0;
}

/* Выводит общие результаты мониторинга. */
int printSummary(FILE *out, MonitoringData data)
{
    if (fprintf(out,
                "\n===== ИТОГИ МОНИТОРИНГА =====\n"
                "Всего записей: %d\n"
                "Обработано измерений: %d\n"
                "Ошибочных записей: %d\n",
                data.records,
                data.processed,
                data.errors) < 0)
    {
        return 0;
    }

    if (data.processed == 0)
    {
        if (fprintf(out,
                    "Нет корректных измерений\n") < 0)
        {
            return 0;
        }
    }

    if (data.processed != MAX_MEASUREMENTS)
    {
        if (fprintf(out,
                    "Внимание: ожидается %d измерений\n",
                    MAX_MEASUREMENTS) < 0)
        {
            return 0;
        }
    }

    return printStatistics(out, data.stats);
}

/* Обрабатывает одно корректное измерение. */
int handleRecord(FILE *out,
                 double x,
                 ControlSettings settings,
                 MonitoringData *data)
{
    double q;
    ProcessState state;

    q = calculateQ(x);

    state = determineState(x,
                           q,
                           data->previousQ,
                           data->first,
                           settings);

    if (!printMeasurement(stdout,
                          data->records,
                          x,
                          q,
                          data->previousQ,
                          data->first,
                          state,
                          settings.q0))
    {
        return 0;
    }

    if (out != NULL)
    {
        if (!printMeasurement(out,
                              data->records,
                              x,
                              q,
                              data->previousQ,
                              data->first,
                              state,
                              settings.q0))
        {
            return 0;
        }
    }

    /* Индексация корректных измерений начинается с 0. */
    updateStatistics(&data->stats,
                     q,
                     data->processed);

    data->previousQ = q;
    data->first = 0;
    data->processed++;

    return 1;
}

/* Последовательно обрабатывает входной поток. */
int processStream(FILE *in,
                  FILE *out,
                  int interactive,
                  ControlSettings settings)
{
    double x;
    int result;

    MonitoringData data;

    data.records = 0;
    data.processed = 0;
    data.errors = 0;
    data.first = 1;
    data.previousQ = settings.q0;

    initStatistics(&data.stats);

    while (1)
    {
        if (interactive)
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

        if (interactive && result == 1 && x == 0)
        {
            break;
        }

        data.records++;

        if (result == -1 || !(x >= T_MIN && x <= T_MAX))
        {
            data.errors++;

            if (result == -1)
            {
                printf("Запись №%d: некорректные данные\n",
                       data.records);

                if (out != NULL)
                {
                    if (fprintf(out,
                                "Запись №%d: некорректные данные\n",
                                data.records) < 0)
                    {
                        return 0;
                    }
                }
            }
            else
            {
                printf("Запись №%d: температура вне диапазона\n",
                       data.records);

                if (out != NULL)
                {
                    if (fprintf(out,
                                "Запись №%d: температура вне диапазона\n",
                                data.records) < 0)
                    {
                        return 0;
                    }
                }
            }

            continue;
        }

        if (!handleRecord(out, x, settings, &data))
        {
            printf("Ошибка вывода результатов\n");
            return 0;
        }
    }

    if (data.records == 0)
    {
        printf("Входной поток пуст\n");

        if (out != NULL)
        {
            if (fprintf(out, "Входной поток пуст\n") < 0)
            {
                return 0;
            }
        }
    }

    if (!printSummary(stdout, data))
    {
        return 0;
    }

    if (out != NULL)
    {
        if (!printSummary(out, data))
        {
            return 0;
        }
    }

    return data.processed > 0;
}

/* Открывает файлы, запускает мониторинг и закрывает файлы. */
int runMonitoring(const char filename[],
                  int useStdin,
                  int saveToFile,
                  ControlSettings settings)
{
    FILE *in = stdin;
    FILE *out = NULL;

    int result;

    if (!useStdin)
    {
        if (!isValidFilename(filename, saveToFile))
        {
            printf("Недопустимое имя файла\n");
            return 0;
        }

        in = fopen(filename, "r");

        if (in == NULL)
        {
            printf("Не удалось открыть файл %s\n", filename);
            return 0;
        }
    }

    if (saveToFile)
    {
        out = fopen("output.txt", "w");

        if (out == NULL)
        {
            printf("Не удалось создать выходной файл\n");

            if (!useStdin)
            {
                fclose(in);
            }

            return 0;
        }
    }

    result = processStream(in,
                           out,
                           useStdin,
                           settings);

    if (!useStdin)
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
            printf("Ошибка закрытия выходного файла\n");
            result = 0;
        }
        else
        {
            printf("Результаты записаны в output.txt\n");
        }
    }

    return result;
}
