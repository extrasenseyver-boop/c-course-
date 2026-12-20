#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "temp_functions.h"

uint8_t entryPush(entry_t **p, entry_t entry)
{
    entry_t *ptmp;
    ptmp = malloc(sizeof(entry));
    if (ptmp == NULL)
    {
        return 1;//освободить память
    }
    ptmp -> year = entry.year;
    ptmp -> month = entry.month;
    ptmp -> day = entry.day;
    ptmp -> hour = entry.hour;
    ptmp -> minutes = entry.minutes;
    ptmp -> temperature = entry.temperature;
    ptmp -> next = *p;
    *p = ptmp;

    return 0;
}

void memoryFree(entry_t **p)
{
    while(*p != NULL)
    {
        entry_t *ptmp;
        ptmp = (*p)->next;
        free(*p);
        *p = ptmp;
    }

}

int8_t monthAverageTemp(entry_t *p, uint8_t month, float *avg_month_temp)
{
    int32_t sum_temp = 0;
    uint32_t count_entry = 0;    
    
    for (; p != NULL; p = p->next)
    {
        if (p->month == month)
        {
            sum_temp += p->temperature;
            count_entry++;
        }
        
    }
    if (count_entry != 0)
    {
        *avg_month_temp = (float)sum_temp / count_entry;
        return 0;
    }
    else
    {
        return 1;
    }
    
}

int8_t monthMinTemp(entry_t *p, uint8_t month, int8_t *min_temp)
{
    uint8_t found_month = 0;

    for (; p != NULL; p = p->next)
    {
        if (p->month == month)
        {
            if (found_month == 0)
            {
                *min_temp = p->temperature;
            }
            else
            {
                *min_temp = *min_temp < p->temperature ? *min_temp : p->temperature;
            }
            found_month = 1;
        }

    }

    if (found_month == 0)
    {
        return 1;
    }
    
    return 0;
}

int8_t monthMaxTemp(entry_t *p, uint8_t month, int8_t *max_temp)
{
    uint8_t found_month = 0;
    
    for (; p != NULL; p = p->next)
    {
        if (p->month == month)
        {
            if (found_month == 0)
            {
                *max_temp = p->temperature;
            }
            else 
            {
                *max_temp = *max_temp > p->temperature ? *max_temp : p->temperature;
            }
            found_month = 1;
        }
        
    }
        if (found_month == 0)
        {
            return 1;
        }

    return 0;
}

int8_t yearAverageTemp(entry_t *p, float *avg_year_temp)
{
    int32_t sum_temp = 0;
    uint32_t count_entry = 0;
    
    for (; p != NULL; p = p->next)
    {
        sum_temp += p->temperature;
        count_entry++;
    }
    if (count_entry != 0)
    {
        *avg_year_temp = (float)sum_temp / count_entry;
        return 0;
    }
    else 
    {
        return 1;
    }

}

int8_t yearMinTemp(entry_t *p, int8_t *min_year_temp)
{
    uint8_t found_year = 0;

    for (; p != NULL; p = p->next)
    {
        if (found_year == 0)
        {
            *min_year_temp = p->temperature;
        }
        else
        {
            *min_year_temp = *min_year_temp < p->temperature ? *min_year_temp : p->temperature;
        }
        found_year = 1;
    }
    if (found_year == 0)
    {
        return 1;
    }
    return 0;
}

int8_t yearMaxTemp(entry_t *p, int8_t *max_year_temp)
{
    uint8_t found_year = 0;

    for (; p != NULL; p = p->next)
    {
        if (found_year == 0)
        {
            *max_year_temp = p->temperature;
        }
        else
        {
            *max_year_temp = *max_year_temp > p->temperature ? *max_year_temp : p->temperature;
        }
        found_year = 1;
    }
    if (found_year == 0)
    {
        return 1;
    }
    return 0;
}

void monthStatistics(entry_t *p, uint8_t month, unsigned int year, unsigned int errors)
{
    float avg_month_temp;
    int8_t min_temp, max_temp;
    unsigned int count = 0;

    for (entry_t *node = p; node != NULL; node = node->next)
    {
        if (node->month == month)
            count++;
    }

    if (year)
        printf("%6u ", year);
    else
        printf("%6s ", "-");
    printf("%5d %9u %9u", month, count, errors);
    if (monthAverageTemp(p, month, &avg_month_temp) == 0 &&
        monthMinTemp(p, month, &min_temp) == 0 &&
        monthMaxTemp(p, month, &max_temp) == 0)
    {
        printf(" %9.2f %9d %9d\n", avg_month_temp, max_temp, min_temp);
    }
    else
    {
        printf(" %9s %9s %9s\n", "-", "-", "-");
    }
}

void entryPrint(entry_t *p)
{
    printf("%-8s%-8s%-8s%-8s%-8s%-8s\n", "Year", "month", "day", "hour", "minutes", "temperature");

    while(p != NULL)
    {
        printf("%4d%8d%6d%8d%8d%12d\n", p->year, p->month, p->day, p->hour, p->minutes, p->temperature);
        p = p->next;
    }

}


