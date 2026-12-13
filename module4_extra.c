/* module4_extra.c
 * MODULE 4 - UNIQUE FEATURES: Heat-index comfort analysis, next-day
 *            temperature prediction, summary report, union demo
 * Member   : Joshitha
 * Functions: calculateHeatIndex, comfortLevel, comfortReport,
 *            predictNextTemperature, generateSummaryReport, unionDemo
 */
#include "common.h"

/* Heat index ("feels like" temperature) using the Rothfusz regression. */
float calculateHeatIndex(float tempC, float humidity)
{
    auto float T = tempC * 9.0f / 5.0f + 32.0f;     /* convert to Fahrenheit */
    float R = humidity;
    if (T < 80.0f) return tempC;                    /* formula only valid for warm weather */
    float hi = -42.379f + 2.04901523f * T + 10.14333127f * R
             - 0.22475541f * T * R - 0.00683783f * T * T
             - 0.05481717f * R * R + 0.00122874f * T * T * R
             + 0.00085282f * T * R * R - 0.00000199f * T * T * R * R;
    return (hi - 32.0f) * 5.0f / 9.0f;              /* back to Celsius */
}

const char *comfortLevel(float hi)
{
    if (hi < 27) return "Comfortable";
    if (hi < 32) return "Caution - fatigue possible";
    if (hi < 41) return "Extreme caution - heat cramps likely";
    if (hi < 54) return "DANGER - heat stroke possible";
    return "EXTREME DANGER - heat stroke imminent";
}

/* Latest reading of every station with its heat index and comfort level. */
void comfortReport(void)
{
    register int s, i;
    int shown = 0;
    printf("\n--- Heat index and comfort report (latest reading per station) ---\n");
    for (s = 0; s < stationCount; s++) {
        const WeatherReading *last = NULL;
        for (i = 0; i < readingCount; i++)
            if (readings[i].stationId == stations[s].id) last = &readings[i];
        if (!last) continue;
        float hi = calculateHeatIndex(last->temperature, last->humidity);
        printf("%-15s Temp %.1f C, Humidity %.0f%% -> Feels like %.1f C : %s\n",
               stations[s].name, last->temperature, last->humidity, hi, comfortLevel(hi));
        shown++;
    }
    if (!shown) printf("No readings available.\n");
}

/* Predict next reading's temperature with a least-squares trend line
 * over the last (up to) 7 readings of a station. */
void predictNextTemperature(void)
{
    float y[7];
    int n = 0;
    register int i;
    int stn = readInt("Station ID: ", 1, MAX_STATIONS);

    for (i = readingCount - 1; i >= 0 && n < 7; i--)
        if (readings[i].stationId == stn) y[n++] = readings[i].temperature;   /* newest first */
    if (n < 3) { printf("Need at least 3 readings for this station to predict.\n"); return; }

    /* reverse to oldest -> newest, x = 0..n-1 */
    float sx = 0, sy = 0, sxy = 0, sxx = 0;
    for (i = 0; i < n; i++) {
        float x = (float)i, v = y[n - 1 - i];
        sx += x; sy += v; sxy += x * v; sxx += x * x;
    }
    float slope = (n * sxy - sx * sy) / (n * sxx - sx * sx);
    float intercept = (sy - slope * sx) / n;
    float next = intercept + slope * n;

    printf("Using last %d readings. Trend: %s (%.2f C per reading)\n", n,
           slope > 0.05f ? "WARMING" : (slope < -0.05f ? "COOLING" : "STABLE"), slope);
    printf("Predicted next temperature: %.1f C\n", next);
    if (next > TEMP_HIGH) printf("WARNING: predicted value exceeds the heatwave limit!\n");
}

/* Full report written to report.txt (uses Modules 2 and 3 functions). */
void generateSummaryReport(void)
{
    register int s, i;
    FILE *fp = fopen("report.txt", "w");
    if (!fp) { printf("Cannot write report.txt\n"); return; }
    fprintf(fp, "WEATHER SUMMARY REPORT\n======================\n");
    fprintf(fp, "Stations: %d | Readings: %d\n\n", stationCount, readingCount);

    for (s = 0; s < stationCount; s++) {
        float t, h, rain, w;
        int sid = stations[s].id;
        int n = calculateAverage(sid, 0, 0, &t, &h, &rain, &w);
        fprintf(fp, "Station %d - %s (%s)\n", sid, stations[s].name, stations[s].location);
        if (n == 0) { fprintf(fp, "  No data.\n\n"); continue; }
        const WeatherReading *mx = findMaximumTemperature(sid);
        const WeatherReading *mn = findMinimumTemperature(sid);
        int alerts = 0;
        WeatherAlert tmp[5];
        for (i = 0; i < readingCount; i++)
            if (readings[i].stationId == sid) alerts += checkReading(&readings[i], tmp);
        fprintf(fp, "  Readings : %d\n  Avg temp : %.2f C (max %.1f, min %.1f)\n", n, t, mx->temperature, mn->temperature);
        fprintf(fp, "  Avg humidity: %.1f %% | Total rain: %.1f mm | Avg wind: %.1f km/h\n", h, rain, w);
        fprintf(fp, "  Alerts raised: %d\n\n", alerts);
    }
    fclose(fp);
    printf("Report written to report.txt (%d readings recorded this session).\n", getTotalRecorded());
}

/* Demonstrates that union members share the same memory. */
void unionDemo(void)
{
    SensorValue sv;
    printf("\n--- Union demo ---\n");
    printf("sizeof(float)=%zu, sizeof(union)=%zu  (one shared block, not three)\n",
           sizeof(float), sizeof(sv.value));

    sv.type = SENSOR_TEMP;
    sv.value.temperature = 32.5f;
    printf("Active member: TEMPERATURE = %.1f C\n", sv.value.temperature);
    printf("Reading the SAME memory through 'humidity' also gives: %.1f (shared memory)\n", sv.value.humidity);

    sv.type = SENSOR_RAIN;
    sv.value.rainfall = 12.0f;                       /* overwrites temperature */
    printf("After writing rainfall = %.1f mm, temperature now reads %.1f -> value was overwritten\n",
           sv.value.rainfall, sv.value.temperature);
    printf("The 'type' tag (%d) tells us which member is valid.\n", sv.type);
}
