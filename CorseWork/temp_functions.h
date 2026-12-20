#include <stdint.h>
#include <stdlib.h>
#ifndef temp_functions_h
#define temp_functions_h

typedef struct myApp
    {
        uint16_t year;
        uint8_t month;
        uint8_t day;
        uint8_t hour;
        uint8_t minutes;
        int8_t temperature;
        struct myApp *next;
    }entry_t;

int8_t monthAverageTemp(entry_t *p, uint8_t month, float *avg_month_temp);
int8_t monthMinTemp(entry_t *p, uint8_t month, int8_t *min_temp);
int8_t monthMaxTemp(entry_t *p, uint8_t month, int8_t *max_temp);
int8_t yearAverageTemp(entry_t *p, float *avg_year_temp);
int8_t yearMinTemp(entry_t *p, int8_t *min_year_temp);
int8_t yearMaxTemp(entry_t *p, int8_t *max_year_temp);
void monthStatistics(entry_t *p, uint8_t month, unsigned int year, unsigned int errors);
void entryPrint(entry_t *p);
uint8_t entryPush(entry_t **p, entry_t entry);
void memoryFree(entry_t **p);

#endif