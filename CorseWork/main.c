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
            case 'h': printf("-f файл для обработки\n-m статистика за выбраный месяц\n"); return 0;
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
    
    float avg_month_temp;
    float avg_year_temp;
    uint8_t month_exist;
    uint8_t year_exist;
    int8_t min_temp;
    int8_t max_temp;
    int8_t min_year_temp;
    int8_t max_year_temp;
    uint8_t entry_add;
    int line_number = 0;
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
        
        int format_error = 0;

        for (int i = 0; i < 17 && i < strlen(str); i++)
        {
            if (str[i] == ';')
            {
                continue;
            }
        
            if (str[i] < '0' || str[i] > '9')
            {
                format_error = 1;
                break;
            }
        }
        
        if (strlen(str) < 18 ||
            format_error ||
            str[4] != ';' ||
            str[7] != ';' ||
            str[10] != ';' ||
            str[13] != ';' ||
            str[16] != ';' ||
            (str[17] != '-' && str[17] != '+' &&
            (str[17] < '0' || str[17] > '9')) ||
            result != 6 ||
            n != (int)strlen(str) ||
            year < 1000 || year > 9999 ||
            month < 1 || month > 12 ||
            day < 1 || day > 31 ||
            hour < 0 || hour > 23 ||
            minutes < 0 || minutes > 59 ||
            temp < -99 || temp > 99)
        {
            printf("%d - line with error: %s\n", line_number, str);
            continue;
        }
        else if ((year % 4 == 0 && year % 100 != 0) || (year % 4 == 0 && year % 100 == 0 && year % 400 == 0))
        {
            day_in_month[1] = 29;//високосный
        }
        if (day > day_in_month[month - 1])
        {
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

    }
    printf("All entries upload\n");
    printf("\n");
    entryPrint(p);
    fclose(in);

    if (select_month)
    {
        monthStatistics(p, select_month);
    }
    else
    {
        for (uint8_t i = 1; i <= 12; i++)
        {
            monthStatistics(p, i);
        }
        year_exist = yearAverageTemp(p, &avg_year_temp);
        if (year_exist == 1)
        {
            printf("no entry (year average temp)\n");
        }
        else
        {
            printf("%.2f˚ year average temp\n", avg_year_temp);
        }

        year_exist = yearMinTemp(p, &min_year_temp);
        if (year_exist == 1)
        {
            printf("no entry (min year temp)\n");
        }
        else
        {
            printf("%d˚ min year temp\n", min_year_temp);
        }

        year_exist = yearMaxTemp(p, &max_year_temp);
        if (year_exist == 1)
        {
            printf("no entry (max year temp)\n");
        }
        else
        {
            printf("%d˚ max year temp\n", max_year_temp);
        }
        
    }
    memoryFree(&p);
    return 0;
}