

# Pac-Man Project on LandTiger LPC1768

## Assignment (Extra Point #1 - Computer Systems Architectures)

**Purpose:** To acquire full confidence in using the Keil debug environment (Target SW_Debug) to emulate the behavior of the LPC1768 and the LandTiger Board.

## Required Implementation Specifications
1. Maze displayed on the LandTiger display, with 240 standard pills.
2. 6 Power Pills generated at random positions and times (replacing standard pills).
3. Pac-Man moves via joystick: continues in the chosen direction until a new direction is selected or a wall is encountered.
4. Central teleport: Pac-Man exits from one side and re-enters from the other, maintaining direction.
5. Each pill eaten increases the score: +10 (standard), +50 (power).
6. Every 1000 points, Pac-Man earns a new life (starting from 1).
7. INT0 pauses/resumes the game (starts in pause mode).
8. 60-second countdown timer.
9. "Victory!" screen if all pills are eaten; "Game Over!" if time runs out.

## Project Description
This project implements the Pac-Man game for the LandTiger LPC1768 board, following all the above specifications. The code is organized into modules for:
- Joystick and button input handling
- GLCD display management
- Timer, RIT, ADC, TouchPanel
- Game logic (movement, score, lives, pills, pause, teleport, victory/game over)

## Folder Structure
- **labyrinth.c / labyrinth.h**: Main logic for the maze/Pac-Man
- **Source/**: Main source code
  - **adc/**: ADC management
  - **button_EXINT/**: Button and interrupt management
  - **CMSIS_core/**: CMSIS core files
  - **GLCD/**: Display management
  - **joystick/**: Joystick management
  - **music/**: Sound/music management
  - **RIT/**: RIT timer
  - **timer/**: Timer management
  - **TouchPanel/**: Touch panel management
- **DebugConfig/**: Debug configurations
- **RTE/**: Runtime environment components
- **sample.uvprojx / sample.uvoptx**: Keil uVision project files

## Compilation
The project is designed to be compiled with Keil uVision for the LandTiger LPC1768 platform. Open `sample.uvprojx` in Keil and build (target: SW_Debug).

## Execution
1. Load the firmware onto the LandTiger LPC1768 board via Keil or use the emulator.
2. Start debugging (target: SW_Debug) and open all significant peripheral windows.
3. Follow the on-screen instructions on the GLCD.
4. Use the joystick, buttons, and touch panel to interact with Pac-Man.

## Backup
A backup archive of the project has been created: `progetto-backup.tar.gz`

## Compliance with Requirements
All specifications required by the assignment have been implemented:
- Maze with 240 pills and 6 random power pills
- Continuous movement and teleport management
- Score, lives, timer, pause, victory/game over screens
- Project ready for debug session in Keil
