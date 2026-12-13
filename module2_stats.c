/* module2_stats.c
 * MODULE 2 - Statistics (daily / monthly averages, max / min temperature)
 * Member   : Akshara
 * Functions: calculateAverage, findMaximumTemperature, findMinimumTemperature,
 *            displayStatistics, displayExtremes
 */
#include "common.h"

/* Averages over matching readings.
 * stationId = 0 -> all stations, day = 0 -> any day, month = 0 -> any month.
 * Results are returned through pointers. Return value = readings matched. */
int calculateAverage(int stationId, int day, int month,
                     float *avgT, float *avgH, float *totRain, float *avgW)
{
    register int i;
    auto float sumT = 0, sumH = 0, sumR = 0, sumW = 0;
    int n = 0;

    for (i = 0; i < readingCount; i++) {
        const WeatherReading *r = &readings[i];
        if (stationId && r->stationId != stationId) continue;
        if (day   && r->day   != day)   continue;
        if (month && r->month != month) continue;
        sumT += r->temperature;
        sumH += r->humidity;
        sumR += r->rainfall;
        sumW += r->windSpeed;
        n++;
    }
    *avgT = *avgH = *totRain = *avgW = 0;
    if (n > 0) {
        *avgT    = sumT / n;
        *avgH    = sumH / n;
        *totRain = sumR;          /* total rainfall is more useful than average */
        *avgW    = sumW / n;
    }
    return n;
}

const WeatherReading *findMaximumTemperature(int stationId)
{
    register int i;
    const WeatherReading *best = NULL;
    for (i = 0; i < readingCount; i++) {
        if (stationId && readings[i].stationId != stationId) continue;
        if (!best || readings[i].temperature > best->temperature) best = &readings[i];
    }
    return best;
}

const WeatherReading *findMinimumTemperature(int stationId)
{
    register int i;
    const WeatherReading *best = NULL;
    for (i = 0; i < readingCount; i++) {
        if (stationId && readings[i].stationId != stationId) continue;
        if (!best || readings[i].temperature < best->temperature) best = &readings[i];
    }
    return best;
}

void displayStatistics(void)
{
    float t, h, rain, w;
    if (readingCount == 0) { printf("No readings available.\n"); return; }

    printf("1. Daily average   2. Monthly average   3. Overall average\n");
    int choice = readInt("Choice: ", 1, 3);
    int stn = readInt("Station ID (0 = all stations): ", 0, MAX_STATIONS);
    int day = 0, month = 0;
    if (choice == 1) day   = readInt("Day   (1-31): ", 1, 31);
    if (choice <= 2) month = readInt("Month (1-12): ", 1, 12);

    int n = calculateAverage(stn, day, month, &t, &h, &rain, &w);
    if (n == 0) { printf("No matching readings.\n"); return; }
    printf("\nBased on %d reading(s):\n", n);
    printf("  Average temperature : %.2f C\n", t);
    printf("  Average humidity    : %.2f %%\n", h);
    printf("  Total rainfall      : %.2f mm\n", rain);
    printf("  Average wind speed  : %.2f km/h\n", w);
}

void displayExtremes(void)
{
    int stn = readInt("Station ID (0 = all stations): ", 0, MAX_STATIONS);
    const WeatherReading *mx = findMaximumTemperature(stn);
    const WeatherReading *mn = findMinimumTemperature(stn);
    if (!mx) { printf("No readings available.\n"); return; }
    printf("Highest temperature: %.1f C on %02d-%02d-%04d (station %d)\n",
           mx->temperature, mx->day, mx->month, mx->year, mx->stationId);
    printf("Lowest  temperature: %.1f C on %02d-%02d-%04d (station %d)\n",
           mn->temperature, mn->day, mn->month, mn->year, mn->stationId);
}
