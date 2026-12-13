/* main.c - main menu joining all four modules */
#include "common.h"

int main(void)
{
    int choice;
    printf("=====================================================\n");
    printf("   WEATHER MONITORING AND ALERT SYSTEM  (C Project)\n");
    printf("=====================================================\n");
    loadData();

    do {
        printf("\n---------------- MAIN MENU ----------------\n");
        printf(" [Data entry]  1. Add station      2. Record weather   3. View readings\n");
        printf(" [Statistics]  4. Averages         5. Max/Min temperature\n");
        printf(" [Alerts]      6. Generate alerts  7. Alert history    8. Set thresholds\n");
        printf(" [Smart]       9. Heat index & comfort  10. Predict next temperature\n");
        printf("              11. Summary report  12. Union demo\n");
        printf("  0. Save and exit\n");
        choice = readInt("Enter choice: ", 0, 12);

        switch (choice) {
            case 1:  addStation();              break;
            case 2:  recordWeather();           break;
            case 3:  viewReadings();            break;
            case 4:  displayStatistics();       break;
            case 5:  displayExtremes();         break;
            case 6:  generateAlert();           break;
            case 7:  viewAlertHistory();        break;
            case 8:  setThresholds();           break;
            case 9:  comfortReport();           break;
            case 10: predictNextTemperature();  break;
            case 11: generateSummaryReport();   break;
            case 12: unionDemo();               break;
            case 0:  saveData();                break;
        }
    } while (choice != 0);

    printf("Goodbye!\n");
    return 0;
}
