# Fitness Tracker

A C++ console app for logging workouts and setting fitness goals, with user data saved to a text file.

## Overview

Fitness Tracker is a small menu-driven program that runs in the terminal. Each user creates a profile, logs in by name, records activities and sets a fitness goal. The data is loaded when the program starts and saved each time the user returns to the main menu or exits.

It was written as a project for a first-year Computer Programming & Problem Solving course.

<!-- SCREENSHOT: main menu and user menu running in PowerShell -->

## Features

- Create a profile with name, age, weight (kg) and height (cm). Names must be unique.
- Log in by name (there is no password).
- Log an activity: type, duration, distance, calories burned and intensity.
- View all logged activities.
- Set and view one goal per user: target weight, distance and duration.
- Keep profiles, activities and goals between runs in a text file.
- Ask again when a number is expected and something else is typed.

## Tech stack

- C++11 or later
- Standard library only: `iostream`, `fstream`, `sstream`, `string`, `cctype`

## How it works

1. `main()` loads saved users from `Fitness Tracker.txt` into a fixed array.
2. The main menu offers sign up, log in or exit, and repeats until the user exits.
3. After login, the user menu repeats until the user logs out.
4. After each main menu choice, all users are written back to the file.

The code is built around three types:

| Type | Purpose |
| --- | --- |
| `User` (class) | Profile data, the user's activities and goal, and the user menu |
| `Activity` (struct) | One logged workout |
| `FitnessGoal` (struct) | Target weight, distance and duration |

`Fitness Tracker.txt` is created in the folder you run the program from. Each user is stored like this:

```text
Sara
20 60 165
55 10 60
1
Running 30 5 300 7
```

The lines are: name; age, weight and height; goal weight, distance and duration; number of activities; then one line per activity (type, duration, distance, calories, intensity). A goal line of `0 0 0` means no goal is set.

## Project structure

```text
final project.cpp    All source code
Flowchart.pdf        Hand-drawn flowchart from the planning stage
```

The flowchart is an early sketch. It connects the user actions to "User not found", but in the program they belong to the user menu.

## Setup and run (Windows PowerShell)

You need a C++ compiler. These commands use `g++` and were tested with MSYS2 g++ 16.2.0 on Windows 11. Run them from the project folder:

```powershell
g++ -std=c++11 -Wall -Wextra "final project.cpp" -o fitness-tracker.exe
.\fitness-tracker.exe
```

On first use, choose `1` to create a profile, then `2` to log in. Choose `0` in the main menu to save and exit.

## Limitations

- Number ranges are not checked. Negative numbers and an intensity above 10 are accepted.
- Changes made after login are saved at logout. Closing the window before that loses them.
- The program holds up to 100 users and 100 activities per user.
- Activities and profiles cannot be edited or deleted.
- There are no passwords, and data is stored as plain text.
- Activities have no date, and progress is not compared with the goal.
- There are no automated tests.

<!-- TODO (Mina): add "Team and my role" here once confirmed, or delete this comment. -->
