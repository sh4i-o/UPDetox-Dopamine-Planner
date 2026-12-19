# UPDetox: Dopamine Planner

> **Student Project for CMSC 18: Computer Science I.** Developed by Group 2 under the Department of Mathematics, Physics, and Computer Science, College of Science and Mathematics, University of the Philippines Mindanao.

A menu-driven C console application that analyzes student short-form video consumption habits, quantifies attention fragmentation, forecasts semester study opportunity costs, and generates personalized daily app limits and Pomodoro study schedules.

## Why This Project

Short-form video platforms such as TikTok, Instagram Reels, and YouTube Shorts rely on continuous novelty and algorithmic feeds that can weaken sustained concentration during demanding college coursework. Existing screen-time tools typically enforce generic app limits without helping students understand how their specific viewing habits relate to their study stamina. UPDetox addresses this gap by processing student activity logs to calculate a personalized Attention Fragmentation Index (AFI), visualize group-wide lecture drop-off rates, filter cohort patterns, simulate exam-week readiness, and recommend habit-tailored schedules.

## Features

- **Crash-Proof 8-Option Menu (`main`):** A centralized CLI controller with line-buffered input validation (`fgets` and `sscanf`) that prevents infinite loops or crashes on non-numeric entries.
- **Pipe-Delimited Dataset Parser (`loadData`):** Reads and validates 8-field student activity logs (`updetox_logs.txt`, capacity up to `MAX_RECORDS = 300`), safely skipping blank and malformed lines while tracking valid record counts.
- **AFI Scoring & Cohort Analytics (`displayAnalytics`):** Uses pointer arithmetic (`calculateAllAFI`) to compute weighted 0–100 Attention Fragmentation Index (AFI) scores from daily short-form video hours, scroll speed, lecture stamina, and playback speed, sorts records in descending order (`sortByAFIDescending`), and summarizes averages across video formats (`Movie_Parts`, `Velocity_Edits`, `What_If`, `Memes_Skits`) and UP Mindanao colleges (`CSM`, `CHSS`, `SOM`).
- **10-Minute Lecture Survival Curve (`displaySurvivalCurve`):** Evaluates student attention retention across six milestones (Min 01 to Min 10) in a scaled ASCII bar chart and summarizes lecture playback speed habits (`1.0x`, `1.25x`, `1.5x/1.75x`, `2.0x`).
- **Interactive Dopamine Planner (`runPlanner`):** Collects a user's screen habits and study goals to compute a personal AFI score and ASCII "Focus Battery" gauge, prescribes a tailored daily app cap and adaptive Pomodoro cycle, and automatically appends the new profile to `updetox_logs.txt`.
- **Individual Student Profile Lookup (`searchStudentByID`):** Searches the dataset by exact Student ID (e.g., `STU001`) via pointer traversal and displays an individual Focus Battery diagnostic card.
- **Big Data Cohort Filter (`filterCohortProfiles`):** Filters and displays matching student records in a formatted table by college (`CSM`, `CHSS`, `SOM`) or short-form video format.
- **Hell Week & Semester Opportunity Cost Forecast (`simulateHellWeekForecast`):** Projects cumulative daily scroll minutes into lost 10-minute lectures and total hours across a 16-week (112-day) UP semester, classifies high cram-risk vs. "Flat-Uno Ready" cohorts, and simulates study time reclaimed from a 14-day pre-finals 40% detox.
- **Live Dataset Reloading:** Reloads `updetox_logs.txt` and recalculates all AFI scores directly from the main menu (Option 7).

## Technology Stack

| Category | Technologies |
|---|---|
| Core | C (C99/C11 standard), Standard C Libraries (`stdio.h`, `stdlib.h`, `string.h`) |
| Data & Storage | Plain-text pipe-delimited flat file (`updetox_logs.txt`), in-memory `StudentLog` struct arrays |
| Diagrams & Documentation | Mermaid.js (system flowcharts), Google Docs / PDF |
| AI-Assisted Development | Google Gemini (workflow planning, synthetic dataset augmentation, code scaffolding, and validation) |
| Tooling | GCC Compiler, Visual Studio Code, Git, GitHub |

## Project Structure

```text
.
├── updetox.c          # Core program: StudentLog struct, 8-option menu, file I/O, analytics, filter, & forecast
├── updetox_logs.txt   # 8-field pipe-delimited student screen-time dataset (100+ records)
└── README.md          # Project documentation
```

- `updetox.c` contains the `StudentLog` struct, `loadData()`, `calculateAllAFI()`, `sortByAFIDescending()`, and all menu modules (`displayAnalytics`, `displaySurvivalCurve`, `runPlanner`, `searchStudentByID`, `filterCohortProfiles`, and `simulateHellWeekForecast`).
- `updetox_logs.txt` stores student records formatted as `ID|College|Daily_Hours|Video_Format|Scroll_Speed|Lecture_Stamina|Playback_Speed|Study_Goal`.

## Run Locally

Ensure `updetox_logs.txt` is in the same directory as `updetox.c`, then compile and run using GCC:

```bash
gcc updetox.c -o updetox
./updetox
```

On Windows (Command Prompt or PowerShell):

```bash
gcc updetox.c -o updetox.exe
updetox.exe
```

## Privacy and Ethics Note

All student records in `updetox_logs.txt` are anonymized using sequential identifiers (`STU001`, etc.). No personally identifiable information such as names or student numbers was collected during the UP Mindanao survey.

## Limitations

- As a console-based C application, UPDetox functions as an analytical and planning tool rather than a background service capable of blocking mobile apps.
- Dataset capacity is bounded by a fixed in-memory array size (`MAX_RECORDS = 300`).
- `searchStudentByID` and `filterCohortProfiles` use case-sensitive string matching (`strcmp`).

## AI Disclosure

In accordance with academic integrity standards, Google Gemini was utilized across three areas during the development of UPDetox: Dopamine Planner: (1) during the initial planning phase to structure the development workflow, refine the modular architecture, and distribute tasks among group members; (2) to generate realistic synthetic respondent entries combined with real UP Mindanao survey data to scale `updetox_logs.txt` for stress-testing; and (3) to assist with initial C code scaffolding, selected module drafts, and code checking/validation for syntax, pointer logic, and input handling. All AI-assisted code was reviewed, adapted, integrated, and tested independently by Group 2.

## License

No open-source license has been applied to this repository yet. Developed strictly for academic submission in CMSC 18 at the University of the Philippines Mindanao.

## Developers

**Group 2 — CMSC 18**\
Abisha Ong and Khristen Tan\
1st Year, Bachelor of Science in Computer Science
