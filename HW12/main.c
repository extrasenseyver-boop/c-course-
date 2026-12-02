#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include "temp_api.h"

int main(int argc, char *argv[])
{
    uint8_t select_month = 0;
    int rez = 0;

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
            case 'f': printf("файл temperature.csv\n"); break;
            case 'm': 
            for (uint8_t i = 0; optarg[i] != '\0'; i++)
            {
                select_month = select_month * 10 + optarg[i] - '0';
            }; break;
            default : printf("нет такого аргумента или после -m не добавлен месяц\n"); return 0;
        }

    }
    
    struct myApp entry[SIZE] = 
    {
        {2026, 11, 20, 20, 51,  5},
        {2026, 11, 21, 12,  0,  3},
        {2026, 11, 21, 12,  0,  3},
        {2026, 11, 22,  9, 15, -4},
        {2026, 11, 23,  8, 30,  0},
        {2026, 10, 10, 14, 20, 12},
        {2026, 10, 10, 14, 21, 11},
        {2026, 10, 11, 16, 40,  8},
        {2026, 10, 12,  7,  5, 15},
        {2026, 12,  1,  6, 55, -6},
        {2026, 12,  2, 10, 10,  0},
        {2025,  9, 15, 11,  0, 17},
        {2026,  1, 15, 10, 30, -15},
        {2026,  2, 12,  8, 45, -10},
        {2026,  3, 18, 14, 20,  -3},
        {2026,  4, 10, 12, 15,   7},
        {2026,  5, 22, 16, 40,  18},
        {2026,  6, 14, 13, 25,  23},
        {2026,  7, 19, 15, 10,  29},
        {2026,  8, 25, 11, 50,  24},
    };

    int8_t month_temp;
    int8_t year_temp;
    uint8_t month_exist;
    uint8_t year_exist;
    int8_t min_temp;
    int8_t max_temp;
    int8_t min_year_temp;
    int8_t max_year_temp;
    uint16_t entry_count = 20;
    uint8_t entry_add;

    if (select_month)
    {
        month_exist = monthTemp(&entry_count, entry, select_month, &month_temp);
    
        if (month_exist == 1)
        {
            printf("no entry (month temp)\n");
        }
        else
        {
            printf("%d month temp %d°\n", select_month, month_temp);
        }

        month_exist = monthMinTemp(&entry_count, entry, select_month, &min_temp);

        if (month_exist == 1)
        {
            printf("no entry (month min temp)\n");
        }
        else
        {
            printf("%d month temp %d°\n",select_month, min_temp);
        }

        month_exist = monthMaxTemp(&entry_count, entry, select_month, &max_temp);

        if (month_exist == 1)
        {
            printf("no entry (month max temp)\n");
        }
        else
        {
            printf("%d month temp %d°\n",select_month, max_temp);
        }    
        
        return 0;
    }

    else
    {
        year_exist = yearTemp(&entry_count, entry, 2026, &year_temp);
        
        if (year_exist == 1)
        {
            printf("no entry (year temp)\n");
        }
        else
        {
            printf("%d year month temp\n", year_temp);
        }

        year_exist = yearMinTemp(&entry_count, entry, 2026, &min_year_temp);

        if (year_exist == 1)
        {
            printf("no entry (min year temp)\n");
        }
        else
        {
            printf("%d min year temp\n", min_year_temp);
        }

        year_exist = yearMaxTemp(&entry_count, entry, 2026, &max_year_temp);

        if (year_exist == 1)
        {
            printf("no entry (max year temp)\n");
        }
        else
        {
            printf("%d max year temp\n", max_year_temp);
        }

        entry_add = entryAdd(&entry_count, entry, 2027, 1, 1, 1, 11, -1);

        if (entry_add == 1)
        {
            printf("no empty\n");
        }
        else
        {
            printf("entry add\n");
        }

        qsort(entry, entry_count, sizeof(struct myApp), entrySort);

        entryPrint(entry_count, entry);
    }
    
    return 0;
}