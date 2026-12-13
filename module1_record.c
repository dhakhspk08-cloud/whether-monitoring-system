/* module1_record.c
 * MODULE 1 - Data entry, validation and file storage
 * Member   : Abhishek
 * Functions: addStation, showStations, recordWeather, viewReadings,
 *            saveData, loadData (+ input helpers)
 */
#include "common.h"

static int totalRecorded = 0;     /* static: keeps value for the whole run */

/* ---- input helpers (fgets based, safe against bad input) ---- */
int readInt(const char *prompt, int min, int max)
{
    int v;
    char line[64];
    for (;;) {
        printf("%s", prompt);
        if (!fgets(line, sizeof line, stdin)) exit(0);
        if (sscanf(line, "%d", &v) == 1 && v >= min && v <= max) return v;
        printf("  Invalid input. Enter a number from %d to %d.\n", min, max);
    }
}

float readFloat(const char *prompt, float min, float max)
{
    float v;
    char line[64];
    for (;;) {
        printf("%s", prompt);
        if (!fgets(line, sizeof line, stdin)) exit(0);
        if (sscanf(line, "%f", &v) == 1 && v >= min && v <= max) return v;
        printf("  Invalid input. Enter a value from %.1f to %.1f.\n", min, max);
    }
}

void readString(const char *prompt, char *dest, int size)
{
    printf("%s", prompt);
    if (!fgets(dest, size, stdin)) exit(0);
    dest[strcspn(dest, "\n")] = '\0';
}

/* ---- station handling ---- */
WeatherStation *findStation(int id)
{
    register int i;                       /* register: hot loop counter */
    for (i = 0; i < stationCount; i++)
        if (stations[i].id == id) return &stations[i];
    return NULL;
}

void addStation(void)
{
    if (stationCount >= MAX_STATIONS) {
        printf("Station limit (%d) reached.\n", MAX_STATIONS);
        return;
    }
    WeatherStation *s = &stations[stationCount];   /* pointer to array element */
    s->id = stationCount + 1;
    readString("Station name     : ", s->name, NAME_LEN);
    readString("Station location : ", s->location, NAME_LEN);
    stationCount++;
    printf("Station added with ID %d.\n", s->id);
}

void showStations(void)
{
    register int i;
    if (stationCount == 0) { printf("No stations yet.\n"); return; }
    printf("\n%-4s %-20s %-20s\n", "ID", "Name", "Location");
    for (i = 0; i < stationCount; i++)
        printf("%-4d %-20s %-20s\n", stations[i].id, stations[i].name, stations[i].location);
}

/* ---- recording ---- */
void recordWeather(void)
{
    auto int id;                           /* auto: ordinary local variable */
    if (stationCount == 0) { printf("Add a weather station first (option 1).\n"); return; }
    if (readingCount >= MAX_READINGS) { printf("Storage full.\n"); return; }

    showStations();
    id = readInt("Station ID: ", 1, stationCount);

    WeatherReading *r = &readings[readingCount];
    r->stationId   = id;
    r->day         = readInt("Day   (1-31)   : ", 1, 31);
    r->month       = readInt("Month (1-12)   : ", 1, 12);
    r->year        = readInt("Year           : ", 2000, 2100);
    r->temperature = readFloat("Temperature (C) : ", -50, 60);
    r->humidity    = readFloat("Humidity (%)    : ", 0, 100);
    r->rainfall    = readFloat("Rainfall (mm)   : ", 0, 1000);
    r->windSpeed   = readFloat("Wind speed(km/h): ", 0, 400);

    readingCount++;
    totalRecorded++;
    printf("Reading saved (total recorded this session: %d).\n", totalRecorded);
}

int getTotalRecorded(void) { return totalRecorded; }

void viewReadings(void)
{
    register int i;
    if (readingCount == 0) { printf("No readings recorded.\n"); return; }
    printf("\n%-3s %-10s %7s %6s %8s %7s\n", "Stn", "Date", "Temp", "Hum%", "Rain mm", "Wind");
    for (i = 0; i < readingCount; i++) {
        const WeatherReading *r = &readings[i];
        printf("%-3d %02d-%02d-%04d %7.1f %6.1f %8.1f %7.1f\n",
               r->stationId, r->day, r->month, r->year,
               r->temperature, r->humidity, r->rainfall, r->windSpeed);
    }
}

/* ---- file handling ---- */
void saveData(void)
{
    register int i;
    FILE *fp = fopen("stations.txt", "w");
    if (!fp) { printf("Cannot write stations.txt\n"); return; }
    fprintf(fp, "%d\n", stationCount);
    for (i = 0; i < stationCount; i++)
        fprintf(fp, "%d|%s|%s\n", stations[i].id, stations[i].name, stations[i].location);
    fclose(fp);

    fp = fopen("weather_data.txt", "w");
    if (!fp) { printf("Cannot write weather_data.txt\n"); return; }
    fprintf(fp, "%d\n", readingCount);
    for (i = 0; i < readingCount; i++) {
        const WeatherReading *r = &readings[i];
        fprintf(fp, "%d %d %d %d %.2f %.2f %.2f %.2f\n", r->stationId, r->day, r->month,
                r->year, r->temperature, r->humidity, r->rainfall, r->windSpeed);
    }
    fclose(fp);
    printf("Data saved.\n");
}

void loadData(void)
{
    register int i;
    char line[128];
    FILE *fp = fopen("stations.txt", "r");
    if (fp) {
        if (fgets(line, sizeof line, fp)) stationCount = atoi(line);
        if (stationCount > MAX_STATIONS) stationCount = MAX_STATIONS;
        for (i = 0; i < stationCount; i++) {
            if (!fgets(line, sizeof line, fp)) { stationCount = i; break; }
            line[strcspn(line, "\n")] = '\0';
            char *p1 = strtok(line, "|");
            char *p2 = strtok(NULL, "|");
            char *p3 = strtok(NULL, "|");
            stations[i].id = p1 ? atoi(p1) : i + 1;
            strncpy(stations[i].name, p2 ? p2 : "", NAME_LEN - 1);
            strncpy(stations[i].location, p3 ? p3 : "", NAME_LEN - 1);
        }
        fclose(fp);
    }

    fp = fopen("weather_data.txt", "r");
    if (fp) {
        if (fscanf(fp, "%d", &readingCount) != 1) readingCount = 0;
        if (readingCount > MAX_READINGS) readingCount = MAX_READINGS;
        for (i = 0; i < readingCount; i++) {
            WeatherReading *r = &readings[i];
            if (fscanf(fp, "%d %d %d %d %f %f %f %f", &r->stationId, &r->day, &r->month,
                       &r->year, &r->temperature, &r->humidity, &r->rainfall,
                       &r->windSpeed) != 8) { readingCount = i; break; }
        }
        fclose(fp);
    }
    if (stationCount || readingCount)
        printf("Loaded %d station(s) and %d reading(s) from file.\n", stationCount, readingCount);
}
