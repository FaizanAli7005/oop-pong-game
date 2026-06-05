# OOP Pong Game

A C++ Pong game built as an Object-Oriented Programming course project. The game uses Raylib for graphics/audio and demonstrates class-based design for the ball, paddles, AI opponent, menu flow, score tracking, and game-over screen.

## Features

- Human vs AI mode
- Human vs Human mode
- Score persistence through `scores.txt`
- Main menu, score view, and game-over states
- Raylib-powered graphics and sound effects
- OOP structure with classes such as `GameBall`, `PaddleBase`, `LeftPaddle`, `AIPaddle`, `ScoreKeeper`, `MainMenu`, and `GameOverScreen`

## Project Structure

```text
.
├── assets/
│   ├── Ball_Miss_Sound.wav
│   └── Paddle_Sound.wav
├── docs/
│   └── PONG Game Project Report.pdf
├── src/
│   └── main.cpp
├── PongGame.sln
├── PongGame.vcxproj
├── PongGame.vcxproj.filters
└── scores.txt
```

## Requirements

- Visual Studio 2022
- C++17-compatible compiler
- Raylib installed and configured for Visual Studio

## How to Run

1. Open `PongGame.sln` in Visual Studio.
2. Make sure Raylib is available to the project include/library paths.
3. Build the solution in `Debug` or `Release` mode.
4. Run the project from Visual Studio.

## Controls

- Main menu: press `1`, `2`, or `3`
- Right paddle: arrow up/down
- Left paddle in two-player mode: `W` / `S`
- Score screen or game-over screen: `Enter`

## OOP Concepts Used

- Encapsulation through separate classes for gameplay objects and screens
- Inheritance through `PaddleBase` and specialized paddle classes
- Polymorphism through paddle update behavior
- File handling through `ScoreKeeper`
- State management through the `GameMode` enum
