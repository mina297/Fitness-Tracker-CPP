<div align="center">

<img src="assets/banner.svg" alt="Fitness Tracker: log workouts and set goals from the terminal" width="100%">

<br>

![C++11](https://img.shields.io/badge/C%2B%2B-11-A63D2B?style=for-the-badge&logo=cplusplus&logoColor=white)
![Dependencies: none](https://img.shields.io/badge/dependencies-none-3F6B4A?style=for-the-badge)
![Interface: console](https://img.shields.io/badge/interface-console-2C2926?style=for-the-badge)

**[Demo](#demo)** · **[Features](#features)** · **[Quick start](#quick-start)** · **[How it works](#how-it-works)** · **[Limitations](#limitations)**

</div>

Fitness Tracker is a menu-driven C++ console app. Create a profile, log your workouts, set a goal, and find everything still there the next time you open it. It is one source file with no libraries to install.

It was built as a project for a first-year Computer Programming & Problem Solving course.

## Demo

Logging a walk, then viewing all saved activities:

<div align="center">
<img src="assets/demo.svg" alt="Terminal session: the user logs a 45 minute Morning Walk, then lists two activities, Running and Morning Walk" width="820">
</div>

## Features

| Feature | What it does |
| --- | --- |
| **Multiple profiles** | Each user has a unique name, plus age, weight and height. Log in by name. |
| **Activity log** | Record the type, duration, distance, calories and intensity of each workout. |
| **Fitness goal** | Set a target weight, distance and duration, and view them at any time. |
| **Saved data** | Profiles, activities and goals are kept in a text file between runs. |
| **Safe number input** | Typing letters where a number is expected asks again instead of breaking the menu. |

## Quick start

You need a C++ compiler such as `g++`. In Windows PowerShell:

```powershell
git clone https://github.com/mina297/Fitness-Tracker-CPP.git
cd Fitness-Tracker-CPP
g++ -std=c++11 -Wall -Wextra "final project.cpp" -o fitness-tracker.exe
.\fitness-tracker.exe
```

Then choose `1` to create a profile and `2` to log in. Choose `0` in the main menu to save and exit.

Tested with MSYS2 g++ 16.2.0 on Windows 11.

## How it works

```mermaid
flowchart TD
    A([Start]) --> B[Load saved users from file]
    B --> C{Main menu}
    C -->|1| D[Create profile]
    C -->|2| E{User found?}
    C -->|0| F[Save all users]
    F --> G([Exit])
    D -->|save| C
    E -->|No| C
    E -->|Yes| H{User menu}
    H -->|1| I[Log activity]
    H -->|2| J[Set goal]
    H -->|3| K[View activities]
    H -->|4| L[View goal]
    I & J & K & L --> H
    H -->|0: log out and save| C
```

The planning stage started with a [hand-drawn flowchart](Flowchart.pdf). It is an early sketch: it connects the user actions to "User not found", while in the program they belong to the user menu, as shown above.

### Code design

```mermaid
classDiagram
    class User {
        string name
        int age
        float weight
        float height
        logActivity()
        setFitnessGoal()
        viewActivities()
        viewFitnessGoal()
        menuLoop()
    }
    class Activity {
        string type
        float duration
        float distance
        float caloriesBurned
        int intensity
    }
    class FitnessGoal {
        float targetWeight
        float targetDistance
        int targetDuration
    }
    User "1" *-- "0..100" Activity
    User "1" *-- "1" FitnessGoal
```

Two details worth a look in [the source](final%20project.cpp):

- **One input function for every number.** `readNumber` is a template, so the same retry logic handles both `int` and `float` values.
- **Activity names can contain spaces.** The four numbers on a saved line are found from the right, so everything before them is the name. That is how `Morning Walk 45 3.5 180 4` loads correctly.

### Data format

Data is saved to `Fitness Tracker.txt` in the folder you run the program from. The file is ignored by Git, so personal data stays out of the repository.

<details>
<summary><b>See an example file</b></summary>

<br>

```text
Sara
20 60 165
55 10 60
2
Running 30 5 300 7
Morning Walk 45 3.5 180 4
```

| Line | Meaning |
| --- | --- |
| `Sara` | Name |
| `20 60 165` | Age, weight (kg), height (cm) |
| `55 10 60` | Goal: weight (kg), distance (km), duration (min). `0 0 0` means no goal. |
| `2` | Number of activities |
| `Running 30 5 300 7` | Type, duration (min), distance (km), calories, intensity |

</details>

## Project structure

```text
final project.cpp    All source code
Flowchart.pdf        Hand-drawn flowchart from the planning stage
assets/              Images used in this README
```

## Limitations

- Number ranges are not checked, so negative values and an intensity above 10 are accepted.
- Changes made after login are saved at logout. Closing the window before that loses them.
- There is a limit of 100 users and 100 activities per user.
- Activities and profiles cannot be edited or deleted.
- There are no passwords, and data is stored as plain text.
- Activities have no date, and progress is not compared with the goal.
- There are no automated tests.

<!-- TODO (Mina): add "Team and my role" here once confirmed, or delete this comment. -->
