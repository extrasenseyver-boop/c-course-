#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include "temp_functions.h"

int main(int argc, char *argv[])
{
    uint8_t select_month = 0;
    int rez = 0;
    char *file_name = NULL;

    if (argc == 1)
    {
        printf("Не указаны аргументы, -h помощь\n");
        return 0;
    }
    while ((rez = getopt (argc, argv, "hf:m:")) != -1)
    {
        switch (rez)
        {
            case 'h': printf("Программа для расчёта статистики температуры\n-h помощь\n-f файл для обработки\n-m статистика за выбраный месяц\n"); return 0;
            case 'f': file_name = optarg; break;
            case 'm':
            select_month = 0;
            for (int i = 0; optarg[i] != '\0'; i++)
            {
                if (optarg[i] < '0' || optarg[i] > '9')
                {
                    printf("Не корректно введёт номер месяца\n");
                    return 1;
                }
                select_month = select_month * 10 + optarg[i] - '0';
                if (select_month > 12)
                {
                    printf("Не корректно введёт номер месяца\n");
                    return 1;
                }
                
            }
            if (select_month == 0)
            {
                printf("Не корректно введёт номер месяца\n");
                return 1;
            }; break;

            default : printf("нет такого аргумента или не указан файл или после -m не добавлен месяц\n"); return 0;
        }

    }
    if (file_name == NULL)
    {
        printf("Не указано имя файла\n");
        return 1;
    }
    
    float avg_year_temp;
    int8_t min_year_temp, max_year_temp;
    uint8_t entry_add;
    int line_number = 0;
    unsigned int loaded = 0, rejected = 0;
    unsigned int month_errors[12] = {0};
    unsigned int unknown_errors = 0;
    unsigned int report_year = 0;
    int c;
    entry_t *p = NULL;

    FILE *in;
    char str[100];
    in = fopen(file_name, "r");
    if (in == NULL)
    {
        perror("Ошибка загрузки файла\n");
        return 1;
    }
    
    while (fgets (str, 100, in) != NULL)
    {
        line_number++;
        if (strlen(str) == 99 && str[strlen(str) - 1] != '\n')
        {
            while((c = fgetc(in)) != '\n' && c != EOF)
            {
            }
            rejected++;
            int error_year, error_month;
            if (sscanf(str, "%4d;%2d", &error_year, &error_month) == 2 &&
                error_month >= 1 && error_month <= 12)
                month_errors[error_month - 1]++;
            else
                unknown_errors++;
            printf("%d - line with error: %s\n", line_number, str);
            continue;
        }
        
        while (strlen(str) > 0 && (str[strlen(str) - 1] == '\n' || str[strlen(str) - 1] == '\r'))
        {
            str[strlen(str) - 1] = '\0';
        }
        int year, month, day, hour, minutes, temp;
        int result;
        int day_in_month[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        int n;
        
        result = sscanf(str, "%4d;%2d;%2d;%2d;%2d;%3d%n", &year, &month, &day, &hour, &minutes, &temp, &n);
        
        if (result != 6 ||
            n != (int)strlen(str) ||
            year < 1000 || year > 9999 ||
            month < 1 || month > 12 ||
            day < 1 || day > 31 ||
            hour < 0 || hour > 23 ||
            minutes < 0 || minutes > 59 ||
            temp < -99 || temp > 99)
        {
            rejected++;
            int error_year, error_month;
            if (sscanf(str, "%4d;%2d", &error_year, &error_month) == 2 &&
                error_month >= 1 && error_month <= 12)
                month_errors[error_month - 1]++;
            else
                unknown_errors++;
            printf("%d - line with error: %s\n", line_number, str);
            continue;
        }
        else if ((year % 4 == 0 && year % 100 != 0) || (year % 4 == 0 && year % 100 == 0 && year % 400 == 0))
        {
            day_in_month[1] = 29;//високосный
        }
        if (day > day_in_month[month - 1])
        {
            rejected++;
            int error_year, error_month;
            if (sscanf(str, "%4d;%2d", &error_year, &error_month) == 2 &&
                error_month >= 1 && error_month <= 12)
                month_errors[error_month - 1]++;
            else
                unknown_errors++;
            printf("%d - line with error: %s\n", line_number, str);
            continue;
        }
        entry_t tmp_struct;
        tmp_struct.year = year;
        tmp_struct.month = month;
        tmp_struct.day = day;
        tmp_struct.hour = hour;
        tmp_struct.minutes = minutes;
        tmp_struct.temperature = temp;
        tmp_struct.next = NULL;

        entry_add = entryPush(&p, tmp_struct);
        if (entry_add == 1)
        {
            printf("%d no memory\n", line_number);
            memoryFree(&p);
            printf("memory is free\n");
            fclose(in);
            return 1;
        }

        loaded++;
        report_year = year;
    }
    fclose(in);
    printf("All entries processed\n");
    printf("Loaded: %u\nRejected: %u\n", loaded, rejected);
    if (unknown_errors)
        printf("Errors with unknown month: %u\n", unknown_errors);
    printf("\n");

    printf("%6s %5s %9s %9s %9s %9s %9s\n",
           "Year", "Month", "NuValue", "ErValue", "MonthAvg", "MonthMax", "MonthMin");
    if (select_month)
    {
        monthStatistics(p, select_month, report_year, month_errors[select_month - 1]);
    }
    else
    {
        for (uint8_t i = 1; i <= 12; i++)
        {
            monthStatistics(p, i, report_year, month_errors[i - 1]);
        }
        if (yearAverageTemp(p, &avg_year_temp) == 0 &&
            yearMinTemp(p, &min_year_temp) == 0 &&
            yearMaxTemp(p, &max_year_temp) == 0)
        {
            printf("\nYear statistic: average is %.2f, max is %d, min is %d\n",
                   avg_year_temp, max_year_temp, min_year_temp);
        }
        else
        {
            printf("\nYear statistic: no entry\n");
        }
    }
    memoryFree(&p);
    return 0;
}
