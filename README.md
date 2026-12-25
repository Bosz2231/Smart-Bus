## Smart-Bus Program (Year 1 Course Project)
Final Project for EGCO111 Computer Programming Course

A CLI-based bus ticket booking and dispatch system written in C, supporting three main roles (**User**, **Driver**, and **Staff**). It uses mock text-file persistence and assigns drivers based on bus line, direction, station distance, and seat availability.

## Features

- **User**
  - Registration and sign-in (with OS-specific password masking for Windows and POSIX).
  - Bus line selection (`Red`, `Blue`, `Green`, `Yellow`), station listing, and ticket booking (subject to limits defined in the code).
  - View personal bookings and cancel tickets.
- **Driver**
  - Sign in using a registered driver account.
  - Update the current station, switch travel direction (Outbound / Inbound), and view passengers as well as boarding/stopping points along the line.
  - Update or remove related tickets when changing direction or removing passengers at a station.
- **Staff**
  - Sign in using the staff credentials defined in the code.
  - View all bookings, and add, remove, or list drivers.
- **CLI & Utilities**
  - Text menus, ANSI colors, loading status bar, and basic input validation helpers.

## Project Structure

- `Project.c` — Program entry point (`main`) and top-level role navigation menus.
- `All_Function.h` — Constants, cross-platform macros, and function prototypes.
- `All_Function.c` — Core implementations for authentication, file I/O, booking/cancellation, driver management, and submenus.
- `Makefile` — Build script using separate object compilation (`gcc -c -Wall`) and a `clean` target.
- `Project_old.c` — Early draft/single-file prototype kept for reference.

## Build & Run

Requires `gcc` and `make`:

```bash
make
./run
```

- **Windows (MinGW):** Compile according to the rules in `Makefile` and run the generated executable.

Remove build artifacts:

```bash
make clean
```

## Mock Data Files

This project uses mock data stored in `.txt` files in the working directory (some files are created automatically at runtime):

- `BusLine.txt` — Bus lines and ordered station lists (example format: `Red:Station1,Station2,Station3`).
- `User.txt` — Mock user account records.
- `Drivers.txt` — Driver records including bus line, current station, and direction.
- `Bookings.txt` — Ticket booking records.
- `Temp.txt` — Temporary file used during file-update operations.

## Authors

Collaboratively developed by all team members (no fixed role split):

- `6713229` — Nutthapat Techapornhiran
- `6713230` — Natwarit Chuboonsub
- `6713235` — Teetath Prapasanon
- `6713243` — Puttipong Chutipongwanit

## Notes (Course Project Context)

- Uploaded as a Year 1 course project to practice modular C programming, pointer/string handling, and file I/O using mock data only.
- On Windows (MinGW), the output binary may be generated as `run.exe` depending on the toolchain.
- Known limitations include reliance on global state and strict text-file formatting assumptions typical of an introductory C project.
- Build artifacts (such as `.o` files or binaries) and sample/mock `.txt` files are kept as-is for reference.
- Staff credentials and system limits are defined as macros in `All_Function.h`, and passwords/file parsing remain simplified for coursework scope.
````
