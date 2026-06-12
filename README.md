# GU'KeepEM Poker

A multiplayer Poker game implemented in C with an interactive Graphical User Interface using OpenGL and GLUT.

## Overview
This project simulates a fully-featured poker game (supporting 2 to 8 players). It handles the complete game flow including pre-flop, flop, turn, and river stages, alongside a robust betting system, blind settings, and player balance tracking.

## Features
- **Multiplayer Support**: Play with 2 to 8 players.
- **Graphical Interface**: Built using OpenGL/GLUT, offering a visual representation of the game, including player states and card graphics.
- **Game Mechanics**: Complete poker rules implementation, handling decks, shuffling, and dealing.
- **Scoring System**: Hand evaluation logic to determine the winner of each round.
- **Betting System**: Handles player balances, small/big blinds, calling, raising, and folding.

## Project Structure
- `GU'KeepEM Project.xcodeproj`: Xcode project file for macOS development.
- **Source Files**:
  - `openGL.c` / `main.c`: Handles the main game loop, user inputs, and OpenGL rendering.
  - `cards2.c` & `cards2.h`: Defines the deck, cards, and deck management functions (e.g., shuffling, dealing).
  - `scoring.c` & `scoring.h`: Implements the hand evaluation and scoring logic to find the winning hand.
  - `poker.h`: Contains definitions for the `Player` struct, game states, and betting rounds.

## Getting Started

### Prerequisites
- macOS environment
- Xcode (for opening the `.xcodeproj` file)
- OpenGL and GLUT frameworks (included with macOS development tools)

### Building and Running
1. Open the `GU'KeepEM Project.xcodeproj` file in Xcode.
2. Select the target scheme.
3. Build and run the project (`Cmd + R`). 
4. The game will launch an OpenGL window where you can input the number of players, names, and starting credits to begin the game.

## Technologies Used
- **C Programming Language**
- **OpenGL & GLUT Frameworks**
