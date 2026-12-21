#ifndef FILEIO_H
#define FILEIO_H

#include <stdio.h>
#include "calculations.h"

/**
 * @brief Считывает одно число из входного потока (одно число на строку).
 * @param in Входной поток.
 * @param x Адрес переменной для хранения числа.
 * @return 1 - успех, 0 - конец потока, -1 - неверная запись,
 *         -2 - ошибка чтения.
 */
int readTemperature(FILE *in, double *x);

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
                     double q0);

/**
 * @brief Выводит итоговую сводку в указанный поток.
 * @param out Поток вывода.
 * @param records Общее число записей.
 * @param processed Количество корректных измерений.
 * @param errors Количество ошибочных записей.
 * @return 1 - успешный вывод, 0 - ошибка.
 */
int printSummary(FILE *out, int records, int processed, int errors);

/**
 * @brief Последовательно обрабатывает измерения без массива.
 * @param in Входной поток.
 * @param out Дополнительный поток вывода или NULL.
 * @param settings Настройки оперативного контроля.
 * @return 1 - обработка завершена, 0 - нет корректных данных или ошибка.
 */
int processStream(FILE *in, FILE *out, ControlSettings settings);

/**
 * @brief Открывает потоки, запускает обработку и закрывает файлы.
 * @param filename Имя входного файла.
 * @param useStdin 1 - клавиатура, 0 - файл.
 * @param saveToFile 1 - также сохранять в output.txt, 0 - только экран.
 * @param settings Настройки оперативного контроля.
 * @return 1 - обработка завершена, 0 - ошибка или нет корректных данных.
 */
int runMonitoring(const char filename[], int useStdin, int saveToFile,
                  ControlSettings settings);

#endif
