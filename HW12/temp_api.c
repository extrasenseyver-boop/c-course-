#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "temp_api.h"

int8_t monthTemp(uint16_t *entry_count, struct myApp entry[], uint8_t month, int8_t *month_temp)
{
    int16_t sum_temp = 0;
    uint8_t count_month = 0;    
    
    for (uint8_t i = 0; i < *entry_count; i++)
    {
        if (entry[i].month == month)
        {
            sum_temp += entry[i].temperature;
            count_month++;
        }
        
    }
    if (count_month != 0)
    {
        *month_temp = sum_temp / count_month;
        return 0;
    }
    else
    {
        return 1;
    }
    
}

int8_t monthMinTemp(uint16_t *entry_count, struct myApp entry[], uint8_t month, int8_t *min_temp)
{
    uint8_t count_month = 0;

    for (uint8_t i = 0; i < *entry_count; i++)
    {
        if (entry[i].month == month)
        {
            if (count_month == 0)
            {
                *min_temp = entry[i].temperature;
            }
            else
            {
                *min_temp = *min_temp < entry[i].temperature ? *min_temp : entry[i].temperature;
            }
            count_month++;
        }

    }

    if (count_month == 0)
    {
        return 1;
    }
    
    return 0;
}

int8_t monthMaxTemp(uint16_t *entry_count, struct myApp entry[], uint8_t month, int8_t *max_temp)
{
    uint8_t count_month = 0;

    for (uint8_t i = 0; i < *entry_count; i++)
    {
        if (entry[i].month == month)
        {
            if (count_month == 0)
            {
                *max_temp = entry[i].temperature;
            }
            else 
            {
                *max_temp = *max_temp > entry[i].temperature ? *max_temp : entry[i].temperature;
            }
            count_month++;
        }
        
    }
        if (count_month == 0)
        {
            return 1;
        }

    return 0;
}

int8_t yearTemp(uint16_t *entry_count, struct myApp entry[], uint16_t year, int8_t *year_temp)
{
    int16_t sum_temp = 0;
    uint8_t count_year = 0;
    
    for (uint8_t i = 0; i < *entry_count; i++)
    {
        if (entry[i].year == year)
        {
            sum_temp += entry[i].temperature;
            count_year++;
        }

    }
    if (count_year != 0)
    {
        *year_temp = sum_temp / count_year;
        return 0;
    }
    else 
    {
        return 1;
    }

}

int8_t yearMinTemp(uint16_t *entry_count, struct myApp entry[], uint16_t year, int8_t *min_year_temp)
{
    uint8_t count_year = 0;

    for (uint8_t i = 0; i < *entry_count; i++)
    {
        if (entry[i].year == year)
        {
            if (count_year == 0)
            {
                *min_year_temp = entry[i].temperature;
            }
            else
            {
                *min_year_temp = *min_year_temp < entry[i].temperature ? *min_year_temp : entry[i].temperature;
            }
            count_year++;
        }

    }

    if (count_year == 0)
    {
        return 1;
    }
    return 0;
}

int8_t yearMaxTemp(uint16_t *entry_count, struct myApp entry[], uint16_t year, int8_t *max_year_temp)
{
    uint8_t count_year = 0;

    for (uint8_t i = 0; i < *entry_count; i++)
    {
        if (entry[i].year == year)
        {
            if (count_year == 0)
            {
                *max_year_temp = entry[i].temperature;
            }
            else
            {
                *max_year_temp = *max_year_temp > entry[i].temperature ? *max_year_temp : entry[i].temperature;
            }
            count_year++;
        }

    }

    if (count_year == 0)
    {
        return 1;
    }
    return 0;
}

uint8_t entryAdd(uint16_t *entry_count, struct myApp entry[], uint16_t year, uint8_t month, uint8_t day, uint8_t hour, uint8_t minutes, int8_t temp)
{
    if (*entry_count < SIZE)
    {
        entry[*entry_count] = (struct myApp) {year, month, day, hour, minutes, temp};
        (*entry_count)++;

        return 0;
    }
    else 
    {
        return 1;
    }

}

int entrySort(const void *elem1, const void *elem2)
{
    const struct myApp *p1 = elem1;
    const struct myApp *p2 = elem2;

    if (p1 -> year < p2 -> year)
    {
        return -1;
    }
    if (p1 -> year > p2 -> year)
    {
        return 1;
    }

    if (p1 -> month < p2 -> month)
    {
        return -1;
    }
    if (p1 -> month > p2 -> month)
    {
        return 1;
    }

    if (p1 -> day < p2 -> day)
    {
        return -1;
    }
    if (p1 -> day > p2 -> day)
    {
        return 1;
    }

    if (p1 -> hour < p2 -> hour)
    {
        return -1;
    }
    if (p1 -> hour > p2 -> hour)
    {
        return 1;
    }

    if (p1 -> minutes < p2 -> minutes)
    {
        return -1;
    }
    if (p1 -> minutes > p2 -> minutes)
    {
        return 1;
    }
    else 
    {
        return 0;
    }

}

void entryPrint(uint16_t entry_count, struct myApp entry[])
{
    printf("%-8s%-8s%-8s%-8s%-8s%-8s\n", "Year", "month", "day", "hour", "minutes", "temperature");

    for (uint8_t i = 0; i < entry_count; i++)
    {
        printf("%4d%8d%6d%8d%8d%8d\n", entry[i].year, entry[i].month, entry[i].day, entry[i].hour, entry[i].minutes, entry[i].temperature);
    }

}
