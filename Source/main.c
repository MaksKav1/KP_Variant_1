#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <float.h>
#include "config.h"
#include "fileio.h"

/* Управляет меню, настройками и запуском мониторинга. */
int main(void)
{
    char filename[256] = "input.txt";

    ControlSettings settings =
    {
        DQ_MAX,
        T_LOW,
        T_HIGH,
        Q0
    };

    int choice;
    int inputResult;
    int c;

    int useStdin = 0;
    int saveToFile = 0;

    double value;
    double low;
    double high;

    while (1)
    {
        printf("\n===== МОНИТОРИНГ ТЕМПЕРАТУРЫ РЕАКТОРА =====\n"
               "1. Указать имя входного файла\n"
               "2. Изменить порог сигнализации\n"
               "3. Изменить границы штатного режима\n"
               "4. Изменить базовое значение Q0\n"
               "5. Выбрать источник данных\n"
               "6. Запустить мониторинг\n"
               "7. Показать текущие настройки\n"
               "8. Изменить режим вывода\n"
               "0. Выход\n"
               "Ваш выбор: ");

        inputResult = scanf("%d", &choice);

        if (inputResult == EOF)
        {
            return 0;
        }

        while ((c = getchar()) != '\n' && c != EOF)
        {
        }

        if (inputResult != 1)
        {
            printf("Некорректный выбор пункта меню\n");
            continue;
        }

        switch (choice)
        {
            case 1:

                printf("Введите имя файла без пробелов: ");

                inputResult = scanf("%255s", filename);

                if (inputResult == EOF)
                {
                    return 0;
                }

                while ((c = getchar()) != '\n' && c != EOF)
                {
                }

                if (inputResult == 1)
                {
                    printf("Входной файл: %s\n", filename);
                }

                break;

            case 2:

                printf("Введите новый порог (больше 0): ");

                if (readTemperature(stdin, &value) == 1 &&
                    value > 0 &&
                    value <= DBL_MAX)
                {
                    settings.dqMax = value;
                    printf("Порог изменен\n");
                }
                else
                {
                    printf("Некорректный порог\n");
                }

                break;

            case 3:

                printf("Введите нижнюю границу: ");

                if (readTemperature(stdin, &low) != 1)
                {
                    printf("Некорректная граница\n");
                    break;
                }

                printf("Введите верхнюю границу: ");

                if (readTemperature(stdin, &high) == 1 &&
                    low >= T_MIN &&
                    high <= T_MAX &&
                    low < high)
                {
                    settings.low = low;
                    settings.high = high;

                    printf("Границы изменены\n");
                }
                else
                {
                    printf("Требуется 60 <= нижняя "
                           "< верхняя <= 100\n");
                }

                break;

            case 4:

                printf("Введите новое базовое значение Q0: ");

                if (readTemperature(stdin, &value) == 1 &&
                    value >= -DBL_MAX &&
                    value <= DBL_MAX)
                {
                    settings.q0 = value;

                    printf("Базовое значение изменено\n");
                }
                else
                {
                    printf("Некорректное значение Q0\n");
                }

                break;

            case 5:

                printf("0 - файл, 1 - клавиатура: ");

                if (readTemperature(stdin, &value) == 1 &&
                    (value == 0 || value == 1))
                {
                    useStdin = (int)value;
                }
                else
                {
                    printf("Некорректный источник данных\n");
                }

                break;

            case 6:

                if (useStdin)
                {
                    printf("Вводите по одному числу на строку.\n"
                           "Для завершения ввода введите 0.\n");
                }

                if (runMonitoring(filename,
                                  useStdin,
                                  saveToFile,
                                  settings))
                {
                    printf("Обработка завершена\n");
                }
                else
                {
                    printf("Обработка не завершена успешно\n");
                }

                break;

            case 7:

                printf("\n===== НАСТРОЙКИ =====\n"
                       "Файл: %s\n"
                       "Источник: %s\n"
                       "Порог изменения Q: %.2f\n"
                       "Штатный диапазон: %.2f - %.2f\n"
                       "Допустимый диапазон: %.2f - %.2f\n"
                       "Базовое значение Q0: %.2f\n"
                       "Количество измерений: %d\n"
                       "Интервал статистики: Q[%d..%d]\n"
                       "Вывод: %s\n",
                       filename,
                       useStdin ? "Клавиатура" : "Файл",
                       settings.dqMax,
                       settings.low,
                       settings.high,
                       T_MIN,
                       T_MAX,
                       settings.q0,
                       MAX_MEASUREMENTS,
                       STAT_START,
                       STAT_END,
                       saveToFile ?
                       "Экран и output.txt" : "Только экран");

                break;

            case 8:

                printf("0 - только экран, "
                       "1 - экран и output.txt: ");

                if (readTemperature(stdin, &value) == 1 &&
                    (value == 0 || value == 1))
                {
                    saveToFile = (int)value;
                }
                else
                {
                    printf("Некорректный режим вывода\n");
                }

                break;

            case 0:

                printf("Завершение программы\n");
                return 0;

            default:

                printf("Неверный номер пункта меню\n");
                break;
        }
    }
}
