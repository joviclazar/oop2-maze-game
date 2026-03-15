## Maze Game in C++
This is a simple C++ maze game where players navigate through a maze to reach the exit. The game features a text-based interface and allows players to move in four directions: up, down, left, and right. This project was part of Object Oriented Programming 2 course at the Faculty of Tehnical Sciences, University of Novi Sad.

## Features
- Text-based maze representation
- Player movement in four directions
- Maze generation with random walls
- Exit point for players to reach
## How to Compile and Run
1. Make sure you have a C++ compiler installed (e.g., g++).
2. Clone the repository or download the source code.
3. Open a terminal and navigate to the project directory.
4. Compile the code using the following command:
   ```
   g++ -o maze_game main.cpp
   ```
5. Run the game with the command:
   ```
    ./maze_game
    ```
## Controls
- Use the following keys to move the player:
  - `W` or `w`: Move up
  - `S` or `s`: Move down
  - `A` or `a`: Move left
  - `D` or `d`: Move right
  - `Q` or `q`: Quit the game

## Documentation
Documentation in Serbian can be found in root folder in "Documentation.docx" file, which provides detailed information about the game's design, implementation, and usage.

## Maze Generation
This project uses Recursive Backtracking algorithm to generate the maze. The algorithm starts at a random cell and explores neighboring cells recursively, creating paths until it reaches a dead end. It then backtracks to the last cell with unvisited neighbors and continues the process until all cells have been visited.
Algorithm was found on [Weblog.JamisBuck.org](http://weblog.jamisbuck.org/2010/12/27/maze-generation-recursive-backtracking) and adapted to fit the needs of this project.

# Gameplay
Players start at the top row of the maze and must navigate to the exit located at the bottom row of the maze. The maze is represented as a grid, where walls are denoted by `#`, open paths by spaces, the player by `R`, and the exit by `I`. Players must avoid walls and find the correct path to reach the exit.
Game also contains a player enemy: Minotaur. The Minotaur moves randomly within the maze and can kill the player if they occupy the same cell. Players must strategize their movements to avoid the Minotaur while navigating through the maze.
Players can also collect items scattered throughout the maze, which can provide various benefits such as:
- Hammer - allows the player to break through one wall
- Shield - protects the player from one attack by the Minotaur
- Fog of War - limits the player's visibility to 3x3 area around them
- Sword - allows the player to defeat the Minotaur if they occupy the same cell
All the items last for 3 turns after being collected.

## License
This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.