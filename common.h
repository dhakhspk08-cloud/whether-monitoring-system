/* common.h - shared declarations for the Weather Monitoring and Alert System */
#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_READINGS 500
#define MAX_STATIONS 5
#define NAME_LEN     30

/* ---------- Structures ---------- */
typedef struct {
    int  id;
    char name[NAME_LEN];
    char location[NAME_LEN];
} WeatherStation;

typedef struct {
    int   stationId;
    int   day, month, year;
    float temperature;   /* degree C */
    float humidity;      /* % */
    float rainfall;      /* mm */
    float windSpeed;     /* km/h */
} WeatherReading;

typedef struct {
    int  stationId;
    int  day, month, year;
    char type[20];
    char message[80];
} WeatherAlert;

/* ---------- Union with a type tag ---------- */
typedef enum { SENSOR_TEMP, SENSOR_HUMIDITY, SENSOR_RAIN } SensorType;

typedef struct {
    SensorType type;                 /* tag: which member is active */
    union {
        float temperature;
        float humidity;
        float rainfall;
    } value;                         /* all members share ONE memory block */
} SensorValue;

/* ---------- extern globals (defined in globals.c) ---------- */
extern WeatherReading  readings[MAX_READINGS];
extern int             readingCount;
extern WeatherStation  stations[MAX_STATIONS];
extern int             stationCount;
extern float TEMP_HIGH, TEMP_LOW, HUMIDITY_HIGH, RAIN_HIGH, WIND_HIGH;

/* ---------- Module 1 : Abhishek (data entry and storage) ---------- */
int   readInt(const char *prompt, int min, int max);
float readFloat(const char *prompt, float min, float max);
void  readString(const char *prompt, char *dest, int size);
WeatherStation *findStation(int id);
void  addStation(void);
void  showStations(void);
void  recordWeather(void);
void  viewReadings(void);
void  saveData(void);
void  loadData(void);
int   getTotalRecorded(void);

/* ---------- Module 2 : Akshara (statistics) ---------- */
int  calculateAverage(int stationId, int day, int month,
                      float *avgT, float *avgH, float *totRain, float *avgW);
const WeatherReading *findMaximumTemperature(int stationId);
const WeatherReading *findMinimumTemperature(int stationId);
void displayStatistics(void);
void displayExtremes(void);

/* ---------- Module 3 : Dhakshinesh Kumar (alerts) ---------- */
int  checkReading(const WeatherReading *r, WeatherAlert *out);
void generateAlert(void);
void viewAlertHistory(void);
void setThresholds(void);

/* ---------- Module 4 : Joshitha (unique feature + reports) ---------- */
float calculateHeatIndex(float tempC, float humidity);
const char *comfortLevel(float heatIndexC);
void  comfortReport(void);
void  predictNextTemperature(void);
void  generateSummaryReport(void);
void  unionDemo(void);

#endif
