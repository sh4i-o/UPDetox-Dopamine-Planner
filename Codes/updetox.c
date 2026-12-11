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

// Module Stubs
void displayAnalytics(StudentLog records[], int count);
void displaySurvivalCurve(const StudentLog records[], int count);
void runPlanner(StudentLog records[], int *count, const char *filename);
void swapStudentLogs(StudentLog *a, StudentLog *b);
void calculateAllAFI(StudentLog *records, int count);
void sortByAFIDescending(StudentLog *records, int count);
void searchStudentByID(const StudentLog records[], int count);
void filterCohortProfiles(const StudentLog records[], int count);
void simulateHellWeekForecast(const StudentLog records[], int count);


int main(void) {
    StudentLog student_records[MAX_RECORDS];
    int record_count = 0;
    int choice = 0;
    char input_buf[64];

    // Load dataset on startup
    record_count = loadData(DATASET_FILE, student_records, MAX_RECORDS);
    if (record_count > 0) calculateAllAFI(student_records, record_count);

    // Crash-Proof Main Menu Loop
        while (choice != 8) {
        printf("\n=============================================\n");
        printf("         UPDetox: Dopamine Planner\n");
        printf("=============================================\n");
        printf(" Loaded Records: %d\n", record_count);
        printf("---------------------------------------------\n");
        printf(" 1. View Cohort Analytics & AFI Rankings\n");
        printf(" 2. View 10-Minute Lecture Survival Curve\n");
        printf(" 3. Launch Interactive Dopamine Planner\n");
        printf(" 4. Search Specific Student Profile (by ID)\n");
        printf(" 5. Filter Cohort Profiles (by College / Format)\n");
        printf(" 6. Hell Week & Semester Opportunity Cost Forecast\n");
        printf(" 7. Reload Dataset (%s)\n", DATASET_FILE);
        printf(" 8. Exit\n");
        printf("=============================================\n");
        printf("Enter choice (1-8): ");


        // Read entire line safely to prevent infinite loops on non-numeric input
        if (fgets(input_buf, sizeof(input_buf), stdin) == NULL) {
            printf("\nInput stream closed. Exiting...\n");
            break;
        }

        // Validate that input is strictly an integer
        char extra;
        if (sscanf(input_buf, " %d %c", &choice, &extra) != 1) {
            printf("\n[!] Invalid input. Please enter a number between 1 and 8.\n");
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
                if (record_count == 0) {
                    printf("\n[!] No records loaded. Please check %s first.\n", DATASET_FILE);
                } else {
                    searchStudentByID(student_records, record_count);
                }
                break;
            case 5:
                if (record_count == 0) {
                    printf("\n[!] No records loaded. Please check %s first.\n", DATASET_FILE);
                } else {
                    filterCohortProfiles(student_records, record_count);
                }
                break;
            case 6:
                if (record_count == 0) {
                    printf("\n[!] No records loaded. Please check %s first.\n", DATASET_FILE);
                } else {
                    simulateHellWeekForecast(student_records, record_count);
                }
                break;
            case 7:
                record_count = loadData(DATASET_FILE, student_records, MAX_RECORDS);
                if (record_count > 0) calculateAllAFI(student_records, record_count);
                break;
            case 8:
                printf("\nExiting UPDetox: Dopamine Planner. Stay focused!\n");
                break;
            default:
                printf("\n[!] Invalid choice. Please enter a number between 1 and 8.\n");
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

/* Helper function using pointers to swap two StudentLog structs in memory */
void swapStudentLogs(StudentLog *a, StudentLog *b) {
    StudentLog temp = *a;
    *a = *b;
    *b = temp;
}

/* Computes the Attention Fragmentation Index (0 to 100) for all records
 * Demonstrates pointer arithmetic and weighted multi-variable scoring */
void calculateAllAFI(StudentLog *records, int count) {
    for (int i = 0; i < count; i++) {
        StudentLog *curr = (records + i); // Pointer arithmetic to access record

        // 1. Short-form hours weight (max 35 pts, capped at 6.0 hrs/day)
        float hours_pts = (curr->daily_hours / 6.0f) * 35.0f;
        if (hours_pts > 35.0f) hours_pts = 35.0f;

        // 2. Scroll velocity weight (max 25 pts, capped at 30 skips/10 mins)
        float scroll_pts = (curr->scroll_speed / 30.0f) * 25.0f;
        if (scroll_pts > 25.0f) scroll_pts = 25.0f;

        // 3. Lecture drop-off penalty (max 30 pts based on 10-min video stamina)
        float stamina_pts = ((10.0f - curr->lecture_stamina) / 10.0f) * 30.0f;
        if (stamina_pts < 0.0f) stamina_pts = 0.0f;

        // 4. Playback speed impatience penalty (max 10 pts for 2.0x speed)
        float speed_pts = ((curr->playback_speed - 1.0f) / 1.0f) * 10.0f;
        if (speed_pts < 0.0f) speed_pts = 0.0f;
        if (speed_pts > 10.0f) speed_pts = 10.0f;

        curr->afi_score = hours_pts + scroll_pts + stamina_pts + speed_pts;
    }
}

/* Ranks records from highest AFI ("Reels Brain") to lowest ("Deep Focus")
 * Uses pointer notation and swapStudentLogs() */
void sortByAFIDescending(StudentLog *records, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if ((records + j)->afi_score < (records + j + 1)->afi_score) {
                swapStudentLogs((records + j), (records + j + 1));
            }
        }
    }
}

/* Module 1: Pointer & Cohort Analytics (Called directly from main menu) */
void displayAnalytics(StudentLog records[], int count) {
    if (count <= 0) {
        printf("\n[!] No records loaded to analyze.\n");
        return;
    }

    // Compute AFI scores using pointer traversal
    calculateAllAFI(records, count);

    float total_afi = 0.0f, total_stamina = 0.0f, total_goal = 0.0f;
    int high_risk_count = 0;

    for (int i = 0; i < count; i++) {
        StudentLog *ptr = (records + i);
        total_afi += ptr->afi_score;
        total_stamina += ptr->lecture_stamina;
        total_goal += ptr->study_goal;
        if (ptr->afi_score >= 65.0f) {
            high_risk_count++;
        }
    }

    printf("\n====================================================================\n");
    printf("          UPDETOX: BIG DATA ATTENTION & COHORT ANALYTICS\n");
    printf("====================================================================\n");
    printf("Total Student Records Analyzed : %d\n", count);
    printf("Campus-Wide Average AFI Score  : %.2f / 100\n", total_afi / count);
    printf("Avg 10-Min Lecture Stamina     : %.2f mins (Target Study Goal: %.1f hrs)\n",
           total_stamina / count, total_goal / count);
    printf("Hyper-Fragmented Risk (>=65)   : %d students (%.1f%%)\n",
           high_risk_count, ((float)high_risk_count / count) * 100.0f);

    // 1. Breakdown by Short-Form Video Format
    const char *formats[] = {"Movie_Parts", "Velocity_Edits", "What_If", "Memes_Skits"};
    printf("\n--- BREAKDOWN BY SHORT-FORM VIDEO FORMAT ---\n");
    printf("%-16s | %-8s | %-11s | %-15s\n", "VIDEO FORMAT", "COUNT", "AVG AFI", "AVG STAMINA(m)");
    printf("--------------------------------------------------------------------\n");

    for (int f = 0; f < 4; f++) {
        int f_count = 0;
        float f_afi = 0.0f, f_stam = 0.0f;

        for (int i = 0; i < count; i++) {
            StudentLog *ptr = (records + i);
            if (strcmp(ptr->video_format, formats[f]) == 0) {
                f_afi += ptr->afi_score;
                f_stam += ptr->lecture_stamina;
                f_count++;
            }
        }
        if (f_count > 0) {
            printf("%-16s | %-8d | %-11.2f | %-15.2f\n",
                   formats[f], f_count, f_afi / f_count, f_stam / f_count);
        }
    }

    // 2. Breakdown by UPMin College
    const char *colleges[] = {"CSM", "CHSS", "SOM"};
    printf("\n--- BREAKDOWN BY UPMIN COLLEGE ---\n");
    printf("%-16s | %-8s | %-11s | %-15s\n", "COLLEGE", "COUNT", "AVG AFI", "AVG DAILY HRS");
    printf("--------------------------------------------------------------------\n");

    for (int c = 0; c < 3; c++) {
        int c_count = 0;
        float c_afi = 0.0f, c_hrs = 0.0f;

        for (int i = 0; i < count; i++) {
            StudentLog *ptr = (records + i);
            if (strcmp(ptr->college, colleges[c]) == 0) {
                c_afi += ptr->afi_score;
                c_hrs += ptr->daily_hours;
                c_count++;
            }
        }
        if (c_count > 0) {
            printf("%-16s | %-8d | %-11.2f | %-15.2f\n",
                   colleges[c], c_count, c_afi / c_count, c_hrs / c_count);
        }
    }

    // 3. Top 5 Most Fragmented Profiles (Using Pointer Sorting)
    sortByAFIDescending(records, count);
    int limit = (count < 5) ? count : 5;
    printf("\n--- TOP %d HIGHEST ATTENTION FRAGMENTATION PROFILES ---\n", limit);
    printf("%-8s | %-6s | %-15s | %-9s | %-10s\n", "ID", "COL", "TOP FORMAT", "AFI SCORE", "STAMINA");
    printf("--------------------------------------------------------------------\n");

    for (int i = 0; i < limit; i++) {
        StudentLog *ptr = (records + i);
        printf("%-8s | %-6s | %-15s | %6.1f/100 | %5.1f mins\n",
               ptr->id, ptr->college, ptr->video_format, ptr->afi_score, ptr->lecture_stamina);
    }
    printf("====================================================================\n");
}

/* Module 2: Visuals & ASCII Graph Engine (Called from main menu Option 2)
 * Renders the 10-Minute Lecture Survival Curve and Playback Speed distribution */
void displaySurvivalCurve(const StudentLog records[], int count) {
    if (count <= 0) {
        printf("\n[!] No records loaded. Please reload dataset first.\n");
        return;
    }

    int milestones[] = {1, 2, 4, 6, 8, 10};
    const char *labels[] = {
        "Min 01 (Intro & Definition)",
        "Min 02 (First Example)     ",
        "Min 04 (Checked Messenger) ",
        "Min 06 (Switched to 2.0x)  ",
        "Min 08 (Paused for TikTok) ",
        "Min 10 (Finished Full Proof)"
    };

    printf("\n====================================================================\n");
    printf("        10-MINUTE LINEAR ALGEBRA LECTURE SURVIVAL CURVE\n");
    printf("====================================================================\n");
    printf("Percentage of UPMin students still watching uninterrupted:\n\n");

    for (int m = 0; m < 6; m++) {
        int active_count = 0;
        for (int i = 0; i < count; i++) {
            const StudentLog *ptr = (records + i);
            if (ptr->lecture_stamina >= (float)milestones[m]) {
                active_count++;
            }
        }

        float pct = ((float)active_count / count) * 100.0f;
        int filled_bars = (int)(pct / 5.0f); // 20 blocks max (each block = 5%)

        printf("%s | ", labels[m]);
        for (int b = 0; b < 20; b++) {
            printf("%c", (b < filled_bars) ? '#' : '-');
        }
        printf(" %5.1f%% (%d/%d)\n", pct, active_count, count);
    }

    // Playback Speed Distribution Breakdown
    int speed_1x = 0, speed_125x = 0, speed_15x = 0, speed_2x = 0;
    for (int i = 0; i < count; i++) {
        float spd = (records + i)->playback_speed;
        if (spd <= 1.05f) speed_1x++;
        else if (spd <= 1.30f) speed_125x++;
        else if (spd <= 1.80f) speed_15x++;
        else speed_2x++;
    }

    printf("\n--- LECTURE PLAYBACK SPEED HABITS (IMPATIENCE INDICATOR) ---\n");
    printf("1.0x Normal Speed : %d students (%.1f%%)\n", speed_1x, ((float)speed_1x / count) * 100.0f);
    printf("1.25x Mild Rush   : %d students (%.1f%%)\n", speed_125x, ((float)speed_125x / count) * 100.0f);
    printf("1.5x/1.75x Fast   : %d students (%.1f%%)\n", speed_15x, ((float)speed_15x / count) * 100.0f);
    printf("2.0x Chipmunk Mode: %d students (%.1f%%)\n", speed_2x, ((float)speed_2x / count) * 100.0f);
    printf("====================================================================\n");
}

/* Module 3: Interactive Dopamine Planner & Persistent File Saver (Option 3)
 * Diagnoses user attention stamina, prescribes app caps & Pomodoro cycles,
 * and saves the new student log to updetox_logs.txt via pointers */
void runPlanner(StudentLog records[], int *count, const char *filename) {
    if (*count >= MAX_RECORDS) {
        printf("\n[!] Maximum dataset capacity (%d) reached.\n", MAX_RECORDS);
        return;
    }

    StudentLog *new_rec = (records + *count); // Pointer to next free slot
    char buf[100];

    sprintf(new_rec->id, "STU%03d", *count + 1);

    printf("\n====================================================================\n");
    printf("          UPDETOX: INTERACTIVE DOPAMINE & STUDY PLANNER\n");
    printf("====================================================================\n");
    printf("Creating diagnostic profile: %s\n\n", new_rec->id);

    printf("1. Enter College (CSM / CHSS / SOM): ");
    fgets(buf, sizeof(buf), stdin);
    if (sscanf(buf, "%9s", new_rec->college) != 1) strcpy(new_rec->college, "CSM");

    printf("2. Daily Short-Form Video Hours (e.g., 3.5): ");
    fgets(buf, sizeof(buf), stdin);
    if (sscanf(buf, "%f", &new_rec->daily_hours) != 1 || new_rec->daily_hours < 0)
        new_rec->daily_hours = 2.0f;

    printf("3. Top Video Format (Movie_Parts / Velocity_Edits / What_If / Memes_Skits): ");
    fgets(buf, sizeof(buf), stdin);
    if (sscanf(buf, "%24s", new_rec->video_format) != 1) strcpy(new_rec->video_format, "Memes_Skits");

    printf("4. Average Skips/Scrolls per 10 mins (e.g., 15): ");
    fgets(buf, sizeof(buf), stdin);
    if (sscanf(buf, "%d", &new_rec->scroll_speed) != 1 || new_rec->scroll_speed < 0)
        new_rec->scroll_speed = 10;

    printf("5. Uninterrupted 10-Min Lecture Stamina (0.0 to 10.0 mins): ");
    fgets(buf, sizeof(buf), stdin);
    if (sscanf(buf, "%f", &new_rec->lecture_stamina) != 1 || new_rec->lecture_stamina < 0 || new_rec->lecture_stamina > 10.0f)
        new_rec->lecture_stamina = 5.0f;

    printf("6. Usual Lecture Playback Speed (1.0 / 1.25 / 1.5 / 2.0): ");
    fgets(buf, sizeof(buf), stdin);
    if (sscanf(buf, "%f", &new_rec->playback_speed) != 1 || new_rec->playback_speed < 1.0f)
        new_rec->playback_speed = 1.0f;

    printf("7. Daily Academic Study Goal (in hours, e.g., 3.0): ");
    fgets(buf, sizeof(buf), stdin);
    if (sscanf(buf, "%f", &new_rec->study_goal) != 1 || new_rec->study_goal <= 0)
        new_rec->study_goal = 2.0f;

    // Calculate AFI score for this single record using pointer
    calculateAllAFI(new_rec, 1);

    // Visual Focus Battery Gauge (100 - AFI = Focus Battery %)
    float focus_battery = 100.0f - new_rec->afi_score;
    if (focus_battery < 0.0f) focus_battery = 0.0f;
    int battery_bars = (int)(focus_battery / 5.0f);

    printf("\n--------------------------------------------------------------------\n");
    printf("                  PERSONAL DOPAMINE DETOX PRESCRIPTION\n");
    printf("--------------------------------------------------------------------\n");
    printf("Attention Fragmentation Index : %.1f / 100\n", new_rec->afi_score);
    printf("Study Focus Battery Level     : [");
    for (int b = 0; b < 20; b++) {
        printf("%c", (b < battery_bars) ? '#' : '-');
    }
    printf("] %.1f%%\n", focus_battery);

    // Adaptive Prescription Logic (Selection)
    float recommended_cap;
    if (new_rec->afi_score >= 65.0f) {
        recommended_cap = new_rec->daily_hours * 0.50f; // Cut scrolling by 50%
        printf("Diagnosis Tier                : [HYPER-FRAGMENTED / 'REELS BRAIN']\n");
        printf("Prescribed Daily App Cap      : Max %.1f hrs/day (50%% reduction)\n", recommended_cap);
        printf("Adaptive Pomodoro Cycle       : 15-min Study / 3-min Break (4 cycles/hr)\n");
        printf("Actionable Tip                : Watch lectures at 1.25x max & lock phone in bag.\n");
    } else if (new_rec->afi_score >= 35.0f) {
        recommended_cap = new_rec->daily_hours * 0.70f; // Cut scrolling by 30%
        printf("Diagnosis Tier                : [MODERATE ATTENTION DRIFT]\n");
        printf("Prescribed Daily App Cap      : Max %.1f hrs/day (30%% reduction)\n", recommended_cap);
        printf("Adaptive Pomodoro Cycle       : 25-min Study / 5-min Break (Classic)\n");
        printf("Actionable Tip                : Avoid 'Part 1 of 47' clips before study blocks.\n");
    } else {
        recommended_cap = new_rec->daily_hours * 0.90f;
        printf("Diagnosis Tier                : [DEEP FOCUS / FLAT-UNO READY]\n");
        printf("Prescribed Daily App Cap      : Maintain under %.1f hrs/day\n", recommended_cap);
        printf("Adaptive Pomodoro Cycle       : 50-min Deep Work / 10-min Break\n");
        printf("Actionable Tip                : Great stamina! Keep lectures at 1.0x-1.25x.\n");
    }

    // Increment total record count via pointer & append to file
    (*count)++;

    FILE *fp = fopen(filename, "a");
    if (fp != NULL) {
        fprintf(fp, "\n%s|%s|%.1f|%s|%d|%.1f|%.2f|%.1f",
                new_rec->id, new_rec->college, new_rec->daily_hours,
                new_rec->video_format, new_rec->scroll_speed,
                new_rec->lecture_stamina, new_rec->playback_speed,
                new_rec->study_goal);
        fclose(fp);
        printf("\n[System] Profile %s permanently saved to '%s' (Total: %d).\n",
               new_rec->id, filename, *count);
    } else {
        printf("\n[Warning] Profile added to memory, but could not append to '%s'.\n", filename);
    }
    printf("====================================================================\n");
}

/* Module 4A: Exact Student Profile Lookup (Option 4)
 * Searches by Student ID via pointers and prints an individual Focus Battery Card */
void searchStudentByID(const StudentLog records[], int count) {
    if (count <= 0) {
        printf("\n[!] No records loaded to search.\n");
        return;
    }

    char target_id[20];
    printf("\n====================================================================\n");
    printf("               UPDETOX: INDIVIDUAL STUDENT PROFILE LOOKUP\n");
    printf("====================================================================\n");
    printf("Enter Student ID to inspect (e.g., STU001): ");

    if (fgets(target_id, sizeof(target_id), stdin) == NULL) return;
    target_id[strcspn(target_id, "\r\n")] = '\0';

    for (int i = 0; i < count; i++) {
        const StudentLog *ptr = (records + i);
        if (strcmp(ptr->id, target_id) == 0) {
            float battery = 100.0f - ptr->afi_score;
            if (battery < 0.0f) battery = 0.0f;
            int bars = (int)(battery / 5.0f);

            printf("\n--- PROFILE FOUND: %s (%s) ---\n", ptr->id, ptr->college);
            printf("Top Short-Form Format : %s\n", ptr->video_format);
            printf("Daily Scroll Volume   : %.1f hrs/day (%d skips per 10 mins)\n",
                   ptr->daily_hours, ptr->scroll_speed);
            printf("10-Min Lecture Stamina: %.1f mins (Playback Speed: %.2fx)\n",
                   ptr->lecture_stamina, ptr->playback_speed);
            printf("Daily Study Goal      : %.1f hrs/day\n", ptr->study_goal);
            printf("AFI Score             : %.1f / 100\n", ptr->afi_score);
            printf("Focus Battery         : [");
            for (int b = 0; b < 20; b++) printf("%c", (b < bars) ? '#' : '-');
            printf("] %.1f%%\n", battery);
            printf("====================================================================\n");
            return;
        }
    }

    printf("\n[!] Student ID '%s' not found in dataset.\n", target_id);
    printf("====================================================================\n");
}

/* Module 4B: Big Data Cohort Filter (Option 5)
 * Filters records by College or Video Format using pointer traversal */
void filterCohortProfiles(const StudentLog records[], int count) {
    if (count <= 0) {
        printf("\n[!] No records loaded to filter.\n");
        return;
    }

    char filter[30];
    int found = 0;

    printf("\n====================================================================\n");
    printf("               UPDETOX: BIG DATA COHORT FILTER\n");
    printf("====================================================================\n");
    printf("Filter by College (CSM / CHSS / SOM) or\n");
    printf("Video Format (Movie_Parts / Velocity_Edits / What_If / Memes_Skits): ");

    if (fgets(filter, sizeof(filter), stdin) == NULL) return;
    filter[strcspn(filter, "\r\n")] = '\0';

    printf("\n%-8s | %-6s | %-15s | %-7s | %-9s | %-9s\n",
           "ID", "COL", "TOP FORMAT", "HRS/DAY", "STAMINA", "AFI SCORE");
    printf("--------------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        const StudentLog *ptr = (records + i);
        if (strcmp(ptr->college, filter) == 0 || strcmp(ptr->video_format, filter) == 0) {
            printf("%-8s | %-6s | %-15s | %5.1fh  | %5.1fm   | %6.1f/100\n",
                   ptr->id, ptr->college, ptr->video_format,
                   ptr->daily_hours, ptr->lecture_stamina, ptr->afi_score);
            found++;
        }
    }

    if (found == 0) {
        printf("No profiles matched '%s'. Check exact spelling/capitalization.\n", filter);
    } else {
        printf("--------------------------------------------------------------------\n");
        printf("Total Matching Cohort Records: %d\n", found);
    }
    printf("====================================================================\n");
}
/* Module 5: Predictive "Hell Week" & Opportunity Cost Simulator (Option 6)
 * Forecasts cohort exam readiness and quantifies lost 10-min lecture equivalents */
void simulateHellWeekForecast(const StudentLog records[], int count) {
    if (count <= 0) {
        printf("\n[!] No records loaded to forecast.\n");
        return;
    }

    float total_daily_mins = 0.0f;
    int cram_risk_count = 0;
    int uno_ready_count = 0;

    for (int i = 0; i < count; i++) {
        const StudentLog *ptr = (records + i);
        float short_mins = ptr->daily_hours * 60.0f;

        total_daily_mins += short_mins;

        // "Hell Week Cram Risk": scrolls more than study goal AND stamina < 4 mins
        if (ptr->daily_hours > ptr->study_goal && ptr->lecture_stamina < 4.0f) {
            cram_risk_count++;
        }
        // "Flat Uno Ready": stamina >= 7 mins AND AFI < 40
        if (ptr->lecture_stamina >= 7.0f && ptr->afi_score < 40.0f) {
            uno_ready_count++;
        }
    }

    float avg_short_mins = total_daily_mins / count;
    float lost_lectures_per_day = avg_short_mins / 10.0f;
    float semester_lost_hours = (avg_short_mins * 112.0f) / 60.0f; // 16-week UP semester (112 days)

    printf("\n====================================================================\n");
    printf("        UPDETOX: HELL WEEK & SEMESTER OPPORTUNITY COST FORECAST\n");
    printf("====================================================================\n");
    printf("Cohort Opportunity Cost (16-Week UP Semester Projection):\n");
    printf("  - Avg Daily Short-Form Time   : %.1f mins/day\n", avg_short_mins);
    printf("  - Lost 10-Min Lectures / Day  : %.1f full Linear Algebra videos/day\n", lost_lectures_per_day);
    printf("  - Total Semester Scroll Time  : %.1f hours wasted per 16-week sem\n", semester_lost_hours);

    printf("\n--- EXAM WEEK READINESS FORECAST (N = %d STUDENTS) ---\n", count);
    printf("  [!] High Hell-Week Cram Risk  : %d students (%.1f%%)\n",
           cram_risk_count, ((float)cram_risk_count / count) * 100.0f);
    printf("  [+] Flat-Uno Focus Stamina    : %d students (%.1f%%)\n",
           uno_ready_count, ((float)uno_ready_count / count) * 100.0f);

    printf("\n--- 14-DAY PRE-FINALS DETOX IMPACT SIMULATION ---\n");
    printf("If the cohort cuts short-form scrolling by 40%% for 2 weeks before finals:\n");
    float recovered_hours = ((avg_short_mins * 0.40f) * 14.0f) / 60.0f;
    printf("  -> Reclaimed Deep-Study Time  : +%.1f hours per student\n", recovered_hours);
    printf("  -> Extra 10-Min Lectures Fit  : +%.0f complete lecture proofs watched!\n",
           (recovered_hours * 60.0f) / 10.0f);
    printf("====================================================================\n");
}

