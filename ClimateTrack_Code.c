/* ============================================================
   HEADER FILES
   ============================================================ */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ============================================================
   PROGRAM CONFIGURATION AND DATA STRUCTURE
   ============================================================ */

/* Maximum number of weather records the program can store. */
#define MAX_RECORDS 500
#define CITY_LENGTH 40
#define DATE_LENGTH 15
#define DATA_FILE "weather.dat"
#define USERNAME "admin"
#define PASSWORD "climate123"

/* A simple structure stores one weather record. */
typedef struct {
    char date[DATE_LENGTH];
    char city[CITY_LENGTH];
    float temperature;
    float humidity;
    float rainfall;
    float windSpeed;
} Weather;

/* Global array keeps all records while the program is running. */
Weather records[MAX_RECORDS];
int recordCount = 0;

/* ============================================================
   FUNCTION DECLARATIONS
   ============================================================ */

/* Function declarations. */
void clearInput(void);
int readInt(const char *message, int min, int max);
float readFloat(const char *message, float min, float max);
void readText(const char *message, char *text, int size);
void heading(const char *title);
int login(void);
void loadData(void);
void saveData(void);
void addRecord(void);
void displayRecords(void);
void editRecord(void);
void deleteRecord(void);
void showStatistics(void);
void searchByCity(void);
void sortByTemperature(void);
void showAlerts(void);
void mainMenu(void);

/* ============================================================
   INPUT AND DISPLAY HELPER FUNCTIONS
   ============================================================ */

/* Discards extra characters left in the input line. */
void clearInput(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* Keep reading until the line ends. */
    }
}

/* Displays a heading to make each menu easier to read. */
void heading(const char *title) {
    printf("\n========================================\n");
    printf("%s\n", title);
    printf("========================================\n");
}

/* Reads an integer and checks that it is inside the allowed range. */
int readInt(const char *message, int min, int max) {
    char line[100];
    char *end;
    long value;

    while (1) {
        printf("%s", message);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("Input error. Try again.\n");
            clearerr(stdin);
            continue;
        }

        value = strtol(line, &end, 10);
        if (end == line || (*end != '\n' && *end != '\0')) {
            printf("Please enter a whole number.\n");
            continue;
        }
        if (value < min || value > max) {
            printf("Enter a number from %d to %d.\n", min, max);
            continue;
        }
        return (int)value;
    }
}

/* Reads a decimal number and checks its range. */
float readFloat(const char *message, float min, float max) {
    char line[100];
    char *end;
    float value;

    while (1) {
        printf("%s", message);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("Input error. Try again.\n");
            clearerr(stdin);
            continue;
        }

        value = strtof(line, &end);
        if (end == line || (*end != '\n' && *end != '\0')) {
            printf("Please enter a valid number.\n");
            continue;
        }
        if (value < min || value > max) {
            printf("Enter a value from %.1f to %.1f.\n", min, max);
            continue;
        }
        return value;
    }
}

/* Reads a non-empty line of text without the newline character. */
void readText(const char *message, char *text, int size) {
    size_t length;

    while (1) {
        printf("%s", message);
        if (fgets(text, size, stdin) == NULL) {
            printf("Input error. Try again.\n");
            clearerr(stdin);
            continue;
        }

        length = strlen(text);
        if (length > 0 && text[length - 1] == '\n') {
            text[length - 1] = '\0';
        } else {
            clearInput();
        }

        if (text[0] != '\0') {
            return;
        }
        printf("This field cannot be empty.\n");
    }
}

/* ============================================================
   MODULE 1: ADMIN LOGIN
   ============================================================ */

/* Checks the administrator username and password. */
int login(void) {
    char username[40];
    char password[40];
    int attempts;

    heading("ADMIN LOGIN");
    for (attempts = 1; attempts <= 3; attempts++) {
        readText("Username: ", username, sizeof(username));
        readText("Password: ", password, sizeof(password));

        if (strcmp(username, USERNAME) == 0 &&
            strcmp(password, PASSWORD) == 0) {
            printf("Login successful.\n");
            return 1;
        }
        printf("Incorrect login. Attempts left: %d\n", 3 - attempts);
    }
    printf("Too many failed attempts.\n");
    return 0;
}

/* ============================================================
   MODULE 2: WEATHER RECORD MANAGEMENT
   Add, display, edit and delete weather records.
   ============================================================ */

/* Adds a new weather record after checking the input values. */
void addRecord(void) {
    Weather *w;

    if (recordCount >= MAX_RECORDS) {
        printf("The record list is full.\n");
        return;
    }

    w = &records[recordCount];
    heading("ADD WEATHER RECORD");
    readText("Date (DD-MM-YYYY): ", w->date, DATE_LENGTH);
    readText("City: ", w->city, CITY_LENGTH);
    w->temperature = readFloat("Temperature (C): ", -90, 60);
    w->humidity = readFloat("Humidity (0-100%%): ", 0, 100);
    w->rainfall = readFloat("Rainfall (mm): ", 0, 1000);
    w->windSpeed = readFloat("Wind speed (km/h): ", 0, 400);

    recordCount++;
    printf("Weather record added.\n");
}

/* Prints one record in a consistent table-like format. */
void displayRecords(void) {
    int i;

    heading("WEATHER RECORDS");
    if (recordCount == 0) {
        printf("No records available.\n");
        return;
    }

    printf("%-4s %-12s %-18s %10s %10s %10s %10s\n",
           "No.", "Date", "City", "Temp(C)", "Humidity", "Rain(mm)", "Wind(km/h)");
    for (i = 0; i < recordCount; i++) {
        printf("%-4d %-12s %-18s %10.1f %9.1f%% %10.1f %10.1f\n",
               i + 1, records[i].date, records[i].city,
               records[i].temperature, records[i].humidity,
               records[i].rainfall, records[i].windSpeed);
    }
}

/* Changes the details of a record selected by its number. */
void editRecord(void) {
    int number;
    Weather *w;

    if (recordCount == 0) {
        printf("There are no records to edit.\n");
        return;
    }

    displayRecords();
    number = readInt("Enter record number to edit: ", 1, recordCount);
    w = &records[number - 1];

    printf("Enter the updated details.\n");
    readText("Date (DD-MM-YYYY): ", w->date, DATE_LENGTH);
    readText("City: ", w->city, CITY_LENGTH);
    w->temperature = readFloat("Temperature (C): ", -90, 60);
    w->humidity = readFloat("Humidity (0-100%%): ", 0, 100);
    w->rainfall = readFloat("Rainfall (mm): ", 0, 1000);
    w->windSpeed = readFloat("Wind speed (km/h): ", 0, 400);

    printf("Record updated.\n");
}

/* Removes a record and shifts the remaining records one position left. */
void deleteRecord(void) {
    int number;
    int i;

    if (recordCount == 0) {
        printf("There are no records to delete.\n");
        return;
    }

    displayRecords();
    number = readInt("Enter record number to delete: ", 1, recordCount);

    for (i = number - 1; i < recordCount - 1; i++) {
        records[i] = records[i + 1];
    }
    recordCount--;
    printf("Record deleted.\n");
}

/* ============================================================
   MODULE 3: WEATHER ANALYSIS AND STATISTICS
   ============================================================ */

/* Calculates average temperature, humidity, rainfall and wind speed. */
void showStatistics(void) {
    int i;
    float temperature = 0;
    float humidity = 0;
    float rainfall = 0;
    float wind = 0;

    if (recordCount == 0) {
        printf("No records available for analysis.\n");
        return;
    }

    for (i = 0; i < recordCount; i++) {
        temperature += records[i].temperature;
        humidity += records[i].humidity;
        rainfall += records[i].rainfall;
        wind += records[i].windSpeed;
    }

    heading("WEATHER STATISTICS");
    printf("Number of records: %d\n", recordCount);
    printf("Average temperature: %.2f C\n", temperature / recordCount);
    printf("Average humidity: %.2f%%\n", humidity / recordCount);
    printf("Total rainfall: %.2f mm\n", rainfall);
    printf("Average wind speed: %.2f km/h\n", wind / recordCount);
}

/* ============================================================
   MODULE 4: SEARCH AND SORTING
   ============================================================ */

/* Finds and displays every record whose city matches the entered city. */
void searchByCity(void) {
    char city[CITY_LENGTH];
    int i;
    int found = 0;

    if (recordCount == 0) {
        printf("No records available to search.\n");
        return;
    }

    readText("Enter city name: ", city, sizeof(city));
    heading("CITY SEARCH RESULTS");

    for (i = 0; i < recordCount; i++) {
        if (strcmp(records[i].city, city) == 0) {
            printf("%s | %s | %.1f C | Rain: %.1f mm\n",
                   records[i].date, records[i].city,
                   records[i].temperature, records[i].rainfall);
            found = 1;
        }
    }

    if (!found) {
        printf("No records found for %s.\n", city);
    }
}

/* Sorts records from lowest to highest temperature using bubble sort. */
void sortByTemperature(void) {
    int i, j;
    Weather temp;

    for (i = 0; i < recordCount - 1; i++) {
        for (j = 0; j < recordCount - i - 1; j++) {
            if (records[j].temperature > records[j + 1].temperature) {
                temp = records[j];
                records[j] = records[j + 1];
                records[j + 1] = temp;
            }
        }
    }

    printf("Records sorted by temperature (lowest to highest).\n");
    displayRecords();
}

/* ============================================================
   MODULE 5: WEATHER ALERTS
   ============================================================ */

/* Shows alerts when temperature, rainfall or wind speed reaches a threshold. */
void showAlerts(void) {
    int i;
    int found = 0;

    heading("WEATHER ALERTS");
    for (i = 0; i < recordCount; i++) {
        if (records[i].temperature >= 40 ||
            records[i].rainfall >= 50 || records[i].windSpeed >= 60) {
            printf("%s - %s: ", records[i].date, records[i].city);
            if (records[i].temperature >= 40) printf("HIGH TEMPERATURE ");
            if (records[i].rainfall >= 50) printf("HEAVY RAINFALL ");
            if (records[i].windSpeed >= 60) printf("HIGH WIND ");
            printf("\n");
            found = 1;
        }
    }

    if (!found) {
        printf("No weather alerts at the moment.\n");
    }
    printf("Note: These are sample project thresholds, not official warnings.\n");
}

/* ============================================================
   MODULE 6: WEATHER DATA FILE MANAGEMENT
   Save and load weather data.
   ============================================================ */

/* Saves all records to a binary file so they can be loaded next time. */
void saveData(void) {
    FILE *file = fopen(DATA_FILE, "wb");

    if (file == NULL) {
        perror("Could not save data");
        return;
    }

    fwrite(&recordCount, sizeof(int), 1, file);
    fwrite(records, sizeof(Weather), recordCount, file);
    fclose(file);
    printf("Data saved to %s.\n", DATA_FILE);
}

/* Loads previously saved records from the binary file, if it exists. */
void loadData(void) {
    FILE *file = fopen(DATA_FILE, "rb");
    int count;

    if (file == NULL) {
        return; /* First run: there may not be a saved file yet. */
    }

    if (fread(&count, sizeof(int), 1, file) != 1 ||
        count < 0 || count > MAX_RECORDS) {
        printf("Saved data file is invalid. Starting with no records.\n");
        fclose(file);
        return;
    }

    if (fread(records, sizeof(Weather), count, file) != (size_t)count) {
        printf("Could not read all saved records.\n");
        fclose(file);
        return;
    }

    recordCount = count;
    fclose(file);
    printf("Loaded %d saved record(s).\n", recordCount);
}

/* ============================================================
   MODULE 7: MAIN MENU AND EXIT
   ============================================================ */

/* Displays the main menu. Option 9 saves the records and exits the program. */
void mainMenu(void) {
    int choice;

    do {
        heading("CLIMATETRACK - MAIN MENU");
        printf("1. Add weather record\n");
        printf("2. Display all records\n");
        printf("3. Edit a record\n");
        printf("4. Delete a record\n");
        printf("5. Weather statistics\n");
        printf("6. Search by city\n");
        printf("7. Sort by temperature\n");
        printf("8. Show weather alerts\n");
        printf("9. Save and Exit\n");

        choice = readInt("Choose an option: ", 1, 9);
        switch (choice) {
            case 1: addRecord(); break;
            case 2: displayRecords(); break;
            case 3: editRecord(); break;
            case 4: deleteRecord(); break;
            case 5: showStatistics(); break;
            case 6: searchByCity(); break;
            case 7: sortByTemperature(); break;
            case 8: showAlerts(); break;
            case 9:
                /* Save the records before closing the program. */
                saveData();
                printf("Thank you for using ClimateTrack.\n");
                break;
        }
    } while (choice != 9);
}

/* ============================================================
   MODULE 8: PROGRAM START
   ============================================================ */

/* Program starts here. It loads saved data, checks the admin login and opens the menu. */
int main(void) {
    printf("\nWELCOME TO CLIMATETRACK\nWEATHER DATA ANALYZER\n");
    loadData();

    if (login()) {
        mainMenu();
    }

    return 0;
}
