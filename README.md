# Stater Scheduler

![C++](https://img.shields.io/badge/Language-C%2B%2B-00599C?logo=cplusplus)
![Qt](https://img.shields.io/badge/Framework-Qt-41CD52?logo=qt&logoColor=white)

## Overview

Stater Scheduler is a desktop scheduling application designed to simplify daily employee scheduling and task delegation in a grocery store environment.

Developed using C++ and the Qt framework, the application combines automated scheduling algorithms with a graphical user interface to reduce the time and effort required to organize employee shifts, breaks, and hourly responsibilities.

The project aims to provide managers and supervisors with a centralized tool for generating organized, readable, and printable daily schedules.

## Features

- **Employee Management:** Organize employees by position, including Checkers, GMCs, Courtesy Clerks, and Janitors.
- **Shift Scheduling:** Enter employee names, start times, and end times through dedicated employee tables.
- **Automated Break Scheduling:** Coordinate breaks and lunches to reduce scheduling conflicts among employees in the same position.
- **Checkstand Assignments:** Automatically assign checkstand numbers to Checkers.
- **Hourly Task Delegation:** Distribute carts, sweeps, go-backs, and bagging responsibilities based on employee availability.
- **Workload Balancing:** Prioritize employees who have received fewer assignments and avoid consecutive assignments when possible.
- **Janitor Prioritization:** Prioritize available Janitors for sweeping responsibilities.
- **Schedule Visualization:** Display generated schedules in formatted tables using standard 12-hour AM/PM time.
- **PDF Export:** Export generated schedules as PDF documents for printing and distribution.

## How It Works

1. Open the **Create Schedule** tab.
2. Add employees to their respective employee tables.
3. Enter each employee's name, shift start time, and shift end time.
4. Select **Submit Employees** to generate the schedule.
5. Open the **View Schedule** tab to review the generated schedule.
6. Select **Download PDF** to export the schedule.

## Scheduling Algorithm

The scheduling system uses employee shift information to determine availability and distribute responsibilities throughout the workday.

The hourly assignment algorithm considers the following rules:

- Employees must be scheduled for at least 30 minutes of an hourly interval to qualify for its assignments.
- Available Janitors are prioritized for sweeping responsibilities.
- When no Janitor is available, the employee assigned to sweeps also handles go-backs.
- Employees with fewer previous assignments are prioritized when possible.
- Consecutive assignments of the same task are avoided when alternative employees are available.
- Remaining available non-Janitor employees are assigned to bagging.

The application uses 24-hour time internally for scheduling calculations and converts times to 12-hour AM/PM format when displaying the final schedule.

## Technologies Used

| Technology | Purpose |
| --- | --- |
| C++ | Core application logic and scheduling algorithms |
| Qt Widgets | Graphical user interface |
| C++ Standard Library | Employee data storage and algorithm implementation |
| QTextDocument / QTextTable | Formatted schedule generation |
| QPdfWriter | PDF export |
| Git / GitHub | Version control and team collaboration |

## Project Architecture

The application separates employee data, scheduling logic, and graphical presentation into distinct components.

| Component | Responsibility |
| --- | --- |
| Employee Classes | Store employee information and shift data |
| Scheduling Logic | Calculate breaks and distribute hourly assignments |
| Helper Functions | Support time conversion and break coordination |
| MainWindow | Manage user input and the graphical interface |
| Schedule Formatting | Generate readable employee and assignment tables |
| PDF Export | Produce a printable version of the schedule |

This separation allows the scheduling algorithms and graphical interface to be developed and maintained independently.

## Getting Started

### Prerequisites

- A compatible C++ compiler
- Qt with the Qt Widgets module installed
- Git
- A compatible C++ development environment

### Installation and Build

1. Clone or download this repository.
2. Install Qt and configure your C++ development environment.
3. Open the project using its configured build system.
4. Build and run the application.

## Screenshots

### Input Interface
![Input Interface](Photos/EmployeeInput.png)

### Sample Output
![Sample Output](Photos/SampleOutput.png)
<!-- Add screenshots of the application here. -->

<!--
### Employee Input Interface

![Employee Input Interface](screenshots/input.png)

### Generated Schedule

![Generated Schedule](screenshots/schedule.png)
-->

## Future Improvements

Potential areas for future development include:

- [ ] Saving and loading previously generated schedules
- [ ] Maintaining a persistent employee database
- [ ] Customizable scheduling rules and task priorities
- [ ] Improved input validation
- [ ] Advanced scheduling conflict detection
- [ ] Customizable PDF layouts
- [ ] Weekly schedule generation
- [ ] Employee availability and preference management

## Contributors

Developed collaboratively as a team software development project.

| Contributor | GitHub |
| --- | --- |
| Evan Winkler | [EvanAWinkler](https://github.com/EvanAWinkler) |
| Steve Najjar | [SteveNajjar](https://github.com/SteveNajjar) |
| Ryland Williams | [rwilliams104](https://github.com/rwilliams104) |

## Documentation

- [Qt Documentation](https://doc.qt.io/)
- [C++ Reference](https://en.cppreference.com/)
- [Git Documentation](https://git-scm.com/doc)
