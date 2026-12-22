#ifndef FILEIO_H
#define FILEIO_H

#include <stdio.h>
#include "config.h"
#include "calculations.h"
#include "statistics.h"

typedef struct
{
    int records;
    int processed;
    int errors;
    int first;
    double previousQ;
    Statistics stats;
} MonitoringData;

/* Читает очередное измерение из входного потока. */
int readTemperature(FILE *in, double *x);

/* Проверяет допустимость имени входного файла. */
int isValidFilename(const char *filename,
                    int saveToFile);

/* Выводит результаты одного измерения. */
int printMeasurement(FILE *out,
                     int record,
                     double x,
                     double q,
                     double previousQ,
                     int first,
                     ProcessState state,
                     double q0);

/* Выводит итоговую сводку. */
int printSummary(FILE *out,
                 MonitoringData data);

/* Обрабатывает одно корректное измерение. */
int handleRecord(FILE *out,
                 double x,
                 ControlSettings settings,
                 MonitoringData *data);

/* Выполняет потоковую обработку измерений. */
int processStream(FILE *in,
                  FILE *out,
                  int interactive,
                  ControlSettings settings);

/* Организует открытие и закрытие файлов. */
int runMonitoring(const char filename[],
                  int useStdin,
                  int saveToFile,
                  ControlSettings settings);

#endif
