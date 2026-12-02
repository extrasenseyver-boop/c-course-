#include <stdint.h>
#include <stdlib.h>
#ifndef temp_api_h
#define temp_api_h
#define SIZE 22

struct myApp
    {
        uint16_t year;
        uint8_t month;
        uint8_t day;
        uint8_t hour;
        uint8_t minutes;
        int8_t temperature;
    };

int8_t monthTemp(uint16_t *entry_count, struct myApp entry[], uint8_t month, int8_t *month_temp);
int8_t monthMinTemp(uint16_t *entry_count, struct myApp entry[], uint8_t month, int8_t *min_temp);
int8_t monthMaxTemp(uint16_t *entry_count, struct myApp entry[], uint8_t month, int8_t *max_temp);
int8_t yearTemp(uint16_t *entry_count, struct myApp entry[], uint16_t year, int8_t *year_temp);
int8_t yearMinTemp(uint16_t *entry_count, struct myApp entry[], uint16_t year, int8_t *min_year_temp);
int8_t yearMaxTemp(uint16_t *entry_count, struct myApp entry[], uint16_t year, int8_t *max_year_temp);
uint8_t entryAdd(uint16_t *entry_count, struct myApp entry[], uint16_t year, uint8_t month, uint8_t day, uint8_t hour, uint8_t minutes, int8_t temp);
int entrySort(const void *elem1, const void *elem2);
void entryPrint(uint16_t entry_count, struct myApp entry[]);

#endif