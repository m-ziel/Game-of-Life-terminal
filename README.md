# Game of Life

An implementation of Conway's Game of Life written in C++, running in a Windows console window.

### What is Game of Life?
From [Wikipedia](https://en.wikipedia.org/wiki/Conway%27s_Game_of_Life "Conway's Game of Life - Wikipedia"):
> The Game of Life, also known as Conway's Game of Life or simply Life, is a cellular automaton devised by the British mathematician John Horton Conway in 1970. It is a zero-player game, meaning that its evolution is determined by its initial state, requiring no further input. One interacts with the Game of Life by creating an initial configuration and observing how it evolves in discrete time steps called generations. There is no limit to the number of generations (computational resources permitting) or win condition.

---
![demo](demo.gif)

### Build
```cmd
> VsDevCmd.bat
> msbuild GameOfLife.sln /t:Build /p:Configuration=Release
```

### Run
```cmd
> GameOfLife.exe width height tickrate start_position
```
- *Width* and *height* control the size of the simulation
- *tickrate* specifies simulation update frequency (in milliseconds)
- *start_position* is the name of the input file

For example
```cmd
GameOfLife.exe 200 50 100 coords.txt
```

### *start_position* file
*start_position* is a text file containing positions of live cells at the beginning of the simulation. Each line consists of two numbers separated by whitespace.

`coords.txt` is a sample *start_position* file.
