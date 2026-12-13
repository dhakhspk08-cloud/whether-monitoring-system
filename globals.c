/* globals.c - shared (extern) variables used by every module */
#include <common.h>

WeatherReading readings[MAX_READINGS];
int            readingCount = 0;
WeatherStation stations[MAX_STATIONS];
int            stationCount = 0;

/* Alert thresholds (shared settings - can be changed in Module 3) */
float TEMP_HIGH     = 40.0f;
float TEMP_LOW      = 5.0f;
float HUMIDITY_HIGH = 85.0f;
float RAIN_HIGH     = 100.0f;
float WIND_HIGH     = 50.0f;
