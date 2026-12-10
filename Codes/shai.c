#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 300
#define MAX_LINE_LEN 256
#define DATASET_FILE "updetox_logs.txt"

// StudentLog Struct (8 dataset fields + computed AFI score)
typedef struct {
    char id[16];              // e.g., STU001
    char college[16];         // CSM, CHSS, SOM
    float daily_hours;        // Q2: Daily short-form video hours
    char video_format[32];    // Q3: Movie_Parts, Velocity_Edits, etc.
    int scroll_speed;         // Q4: Skips per 10-minute session
    float lecture_stamina;    // Q5: Continuous focus minutes (0-10)
    float playback_speed;     // Q6: 1.0, 1.25, 1.5, 2.0
    float study_goal;         // Field 8: Target daily study hours
    float afi_score;          // Computed by Pointer & Analytics module
} StudentLog;

// Function Prototypes
int loadData(const char *filename, StudentLog records[], int max_records);
void clearInputBuffer(void);

// Teammate Module Stubs (Replace with Khirst's and Ali's actual implementations)
void displayAnalytics(StudentLog records[], int count);
void displaySurvivalCurve(const StudentLog records[], int count);
void runPlanner(StudentLog records[], int *count, const char *filename);

int main(void) {
    StudentLog student_records[MAX_RECORDS];
    int record_count = 0;
    int choice = 0;
    char input_buf[64];

    // Load dataset on startup
    record_count = loadData(DATASET_FILE, student_records, MAX_RECORDS);

    // Crash-Proof Main Menu Loop
    while (choice != 5) {
        printf("\n============================================\n");
        printf("        UPDetox: Dopamine Planner\n");
        printf("============================================\n");
        printf("  Loaded Records: %d\n", record_count);
        printf("--------------------------------------------\n");
        printf("  1. View Cohort Analytics & AFI Rankings\n");
        printf("  2. View 10-Minute Lecture Survival Curve\n");
        printf("  3. Launch Interactive Dopamine Planner\n");
        printf("  4. Reload Dataset (%s)\n", DATASET_FILE);
        printf("  5. Exit\n");
        printf("============================================\n");
        printf("Enter choice (1-5): ");

        // Read entire line safely to prevent infinite loops on non-numeric input
        if (fgets(input_buf, sizeof(input_buf), stdin) == NULL) {
            printf("\nInput stream closed. Exiting...\n");
            break;
        }

        // Validate that input is strictly an integer
        char extra;
        if (sscanf(input_buf, " %d %c", &choice, &extra) != 1) {
            printf("\n[!] Invalid input. Please enter a number between 1 and 5.\n");
            choice = 0;
            continue;
        }

        switch (choice) {
            case 1:
                if (record_count == 0) {
                    printf("\n[!] No records loaded. Please check %s first.\n", DATASET_FILE);
                } else {
                    displayAnalytics(student_records, record_count);
                }
                break;

            case 2:
                if (record_count == 0) {
                    printf("\n[!] No records loaded. Please check %s first.\n", DATASET_FILE);
                } else {
                    displaySurvivalCurve(student_records, record_count);
                }
                break;

            case 3:
                runPlanner(student_records, &record_count, DATASET_FILE);
                break;

            case 4:
                record_count = loadData(DATASET_FILE, student_records, MAX_RECORDS);
                break;

            case 5:
                printf("\nExiting UPDetox: Dopamine Planner. Stay focused!\n");
                break;

            default:
                printf("\n[!] Invalid option (%d). Please choose between 1 and 5.\n", choice);
                break;
        }
    }

    return 0;
}

// Safe Pipe-Delimited File Reader
int loadData(const char *filename, StudentLog records[], int max_records) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("\n[Error] Could not open '%s'. Ensure the file exists in the project folder.\n", filename);
        return 0;
    }

    char line[MAX_LINE_LEN];
    int count = 0;
    int line_num = 0;

    while (fgets(line, sizeof(line), file) != NULL && count < max_records) {
        line_num++;

        // Strip trailing newline characters (\r or \n)
        line[strcspn(line, "\r\n")] = '\0';

        // Skip blank lines
        if (strlen(line) == 0) {
            continue;
        }

        // Parse 8 pipe-delimited fields safely with width limits
        int parsed = sscanf(
            line,
            "%15[^|]|%15[^|]|%f|%31[^|]|%d|%f|%f|%f",
            records[count].id,
            records[count].college,
            &records[count].daily_hours,
            records[count].video_format,
            &records[count].scroll_speed,
            &records[count].lecture_stamina,
            &records[count].playback_speed,
            &records[count].study_goal
        );

        if (parsed == 8) {
            records[count].afi_score = 0.0f; // Initialized before analytics calculation
            count++;
        } else {
            printf("[Warning] Skipping malformed entry on line %d.\n", line_num);
        }
    }

    fclose(file);
    printf("\n[System] Successfully loaded %d student records from '%s'.\n", count, filename);
    return count;
}

// Utility helper in case teammate modules use scanf()
void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// ============================================================================
// Teammate Stubs (Remove/replace once Khirst and Ali finish their modules)
// ============================================================================

void displayAnalytics(StudentLog records[], int count) {
    printf("\n[Module 1 Placeholder] Ready to analyze %d records (Khirst's Module).\n", count);
    // Quick preview of first record to verify parsing works:
    if (count > 0) {
        printf("Sample Record [0]: %s | %s | %.1f hrs | %s | %d skips | %.1f min | %.2fx | Goal: %.1f hrs\n",
            records[0].id, records[0].college, records[0].daily_hours,
            records[0].video_format, records[0].scroll_speed,
            records[0].lecture_stamina, records[0].playback_speed, records[0].study_goal);
    }
}

void displaySurvivalCurve(const StudentLog records[], int count) {
    printf("\n[Module 2 Placeholder] Ready to render survival curve for %d records (Ali's Module).\n", count);
}

void runPlanner(StudentLog records[], int *count, const char *filename) {
    printf("\n[Module 3 Placeholder] Ready to launch planner & append to %s (Ali's Module).\n", filename);
    (void)records;
    (void)count;
}