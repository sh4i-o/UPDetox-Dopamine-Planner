# UPDetox: Dopamine Planner

> **Student Project for CMSC 18 (S.Y. 2026–2027), University of the Philippines Mindanao.** Developed by Group 2 under the Department of Mathematics, Physics, and Computer Science, College of Science and Mathematics.

A menu-driven C console application that analyzes student short-form video consumption habits, quantifies attention fragmentation, and generates personalized daily app limits and Pomodoro study schedules.

## Why This Project

Short-form video platforms such as TikTok, Instagram Reels, and YouTube Shorts rely on continuous novelty and algorithmic feeds that can weaken sustained concentration during demanding college coursework. Existing screen-time tools typically enforce generic app limits without helping students understand how their specific viewing habits relate to their study stamina. UPDetox addresses this gap by processing empirical student activity logs to calculate a personalized Attention Fragmentation Index (AFI), visualize group-wide lecture drop-off rates, and recommend realistic, habit-tailored schedules.

## Features

- **Crash-Proof Menu Navigation (`MAIN_MENU`):** A centralized, menu-driven CLI controller with line-buffered input validation (`fgets` and `sscanf`) that prevents infinite loops or crashes on non-numeric entries.
- **Pipe-Delimited Dataset Parser (`LOAD_DATA`):** Reads and validates 8-field student activity logs (`updetox_logs.txt`), safely skipping malformed lines while tracking valid record counts.
- **AFI Scoring & Cohort Analytics (`DISPLAY_ANALYTICS`):** Computes individual Attention Fragmentation Index (AFI) scores from daily short-form video hours, scrolling speed, playback speed, and inverse lecture stamina, then sorts rankings and summarizes cohort averages across UP Mindanao colleges (`CSM`, `CHSS`, `SOM`) and video formats.
- **10-Minute Lecture Survival Curve (`DISPLAY_SURVIVAL_CURVE`):** Evaluates student attention retention minute-by-minute across a 10-minute lecture window and renders a scaled ASCII bar chart of cohort drop-off rates.
- **Interactive Dopamine Planner (`RUN_PLANNER`):** Accepts a user's screen habits and study goals to compute a personal AFI score and ASCII "Focus Battery" gauge, recommending a tailored daily app cap and adaptive Pomodoro work-to-break schedule.
- **Live Data Persistence & Reloading:** Appends new planner entries directly to `updetox_logs.txt` in pipe-delimited format and supports live dataset reloading from the main menu.

## Technology Stack

| Category | Technologies |
|---|---|
| Core | C (C99/C11 standard), Standard C Libraries (`stdio.h`, `stdlib.h`, `string.h`) |
| Data & Storage | Plain-text pipe-delimited flat file (`updetox_logs.txt`), in-memory `StudentLog` struct arrays |
| Diagrams & Documentation | Mermaid.js (system flowcharts), Google Docs / PDF |
| AI-Assisted Development | Google Gemini (used during initial workflow planning, modular architecture design, and task distribution) |
| Tooling | GCC Compiler, Visual Studio Code, Git, GitHub |

## Project Structure

```text
.
├── main.c             # Core program: StudentLog struct, main menu loop, file I/O, and analytics modules
├── updetox_logs.txt   # 8-field pipe-delimited student screen-time dataset
└── README.md          # Project documentation
```

- `main.c` contains the `StudentLog` data structure, the crash-proof `main()` menu controller, `loadData()` file parser, and the three functional modules (`displayAnalytics`, `displaySurvivalCurve`, and `runPlanner`).
- `updetox_logs.txt` stores student records formatted as `ID|College|Daily_Hours|Video_Format|Scroll_Speed|Lecture_Stamina|Playback_Speed|Study_Goal`.

## Run Locally

Ensure `updetox_logs.txt` is in the same directory as `main.c`, then compile and run using GCC:

```bash
gcc main.c -o updetox
./updetox
```

On Windows (Command Prompt or PowerShell):

```bash
gcc main.c -o updetox.exe
updetox.exe
```

## Privacy and Ethics Note

All student records in `updetox_logs.txt` are anonymized using sequential identifiers (`STU001`, etc.). No personally identifiable information such as names or student numbers was collected during the UP Mindanao survey.

## Limitations

- As a console-based C application, UPDetox functions as an analytical and planning tool rather than a background service capable of blocking mobile apps.
- Dataset capacity is bounded by a fixed in-memory array size (`MAX_RECORDS`).

## AI Disclosure

In accordance with academic integrity standards, Google Gemini was utilized during the initial planning and conceptualization phase to help structure the software development workflow, refine the program's modular architecture, and distribute tasks among group members. All C source code, survey data collection, and empirical analyses were authored and validated independently by Group 2.

## License

No open-source license has been applied to this repository yet. Developed strictly for academic submission in CMSC 18 at the University of the Philippines Mindanao.

## Authors

**Group 2 — CMSC 18 (S.Y. 2026–2027), Inst. Zazheska D. Lorenzo**
- John Cedric M. Amodia
- Ali R. Goyena
- Justine Abisha B. Ong
- Jhouie J. Patron
- Ivan James R. Sargado
- Khristen Yllene B. Tan
