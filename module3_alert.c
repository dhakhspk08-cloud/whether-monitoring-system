/* module3_alert.c
 * MODULE 3 - Abnormal weather detection and alert history
 * Member   : Dhakshinesh Kumar
 * Functions: checkReading, generateAlert, viewAlertHistory, setThresholds
 */
#include "common.h"

static void makeAlert(WeatherAlert *a, const WeatherReading *r,
                      const char *type, const char *msg)
{
    a->stationId = r->stationId;
    a->day = r->day; a->month = r->month; a->year = r->year;
    strncpy(a->type, type, sizeof a->type - 1);       a->type[sizeof a->type - 1] = '\0';
    strncpy(a->message, msg, sizeof a->message - 1);  a->message[sizeof a->message - 1] = '\0';
}

/* Compare one reading with the extern thresholds.
 * Fills 'out' (room for 5 alerts) and returns how many were raised. */
int checkReading(const WeatherReading *r, WeatherAlert *out)
{
    int n = 0;
    if (r->temperature > TEMP_HIGH)     makeAlert(&out[n++], r, "HEATWAVE",  "Temperature above safe limit");
    if (r->temperature < TEMP_LOW)      makeAlert(&out[n++], r, "COLD",      "Temperature below safe limit");
    if (r->humidity    > HUMIDITY_HIGH) makeAlert(&out[n++], r, "HUMIDITY",  "Very high humidity");
    if (r->rainfall    > RAIN_HIGH)     makeAlert(&out[n++], r, "HEAVYRAIN", "Heavy rainfall - flood risk");
    if (r->windSpeed   > WIND_HIGH)     makeAlert(&out[n++], r, "STORM",     "High wind speed - storm risk");
    return n;
}

/* Scan every reading, print alerts and rewrite alerts.txt (alert history). */
void generateAlert(void)
{
    static int totalAlerts = 0;     /* static: remembers alerts across repeated runs */
    register int i, j;
    WeatherAlert list[5];
    int found = 0;

    if (readingCount == 0) { printf("No readings to check.\n"); return; }
    FILE *fp = fopen("alerts.txt", "w");
    if (!fp) { printf("Cannot write alerts.txt\n"); return; }

    printf("\n*** WEATHER ALERTS ***\n");
    for (i = 0; i < readingCount; i++) {
        int n = checkReading(&readings[i], list);
        for (j = 0; j < n; j++) {
            printf("[%-9s] Station %d on %02d-%02d-%04d : %s\n", list[j].type,
                   list[j].stationId, list[j].day, list[j].month, list[j].year, list[j].message);
            fprintf(fp, "%d %d %d %d %s|%s\n", list[j].stationId, list[j].day, list[j].month,
                    list[j].year, list[j].type, list[j].message);
            found++;
        }
    }
    fclose(fp);
    totalAlerts += found;
    if (found == 0) printf("All readings are within normal limits.\n");
    printf("Alerts this scan: %d | Alerts raised since program start: %d\n", found, totalAlerts);
}

void viewAlertHistory(void)
{
    char line[160];
    FILE *fp = fopen("alerts.txt", "r");
    if (!fp) { printf("No alert history yet. Run 'Generate alerts' first.\n"); return; }
    printf("\n--- Alert history (alerts.txt) ---\n");
    while (fgets(line, sizeof line, fp)) {
        int stn, d, m, y; char type[20], msg[80];
        if (sscanf(line, "%d %d %d %d %19[^|]|%79[^\n]", &stn, &d, &m, &y, type, msg) == 6)
            printf("Stn %d  %02d-%02d-%04d  %-9s %s\n", stn, d, m, y, type, msg);
    }
    fclose(fp);
}

void setThresholds(void)
{
    printf("\nCurrent limits: Temp high %.1f | Temp low %.1f | Humidity %.1f | Rain %.1f | Wind %.1f\n",
           TEMP_HIGH, TEMP_LOW, HUMIDITY_HIGH, RAIN_HIGH, WIND_HIGH);
    TEMP_HIGH     = readFloat("New high temperature (C)  : ", -50, 70);
    TEMP_LOW      = readFloat("New low temperature (C)   : ", -50, 70);
    HUMIDITY_HIGH = readFloat("New humidity limit (%)    : ", 0, 100);
    RAIN_HIGH     = readFloat("New rainfall limit (mm)   : ", 0, 1000);
    WIND_HIGH     = readFloat("New wind limit (km/h)     : ", 0, 400);
    printf("Thresholds updated.\n");
}
