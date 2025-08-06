1. Introduction
This project is a text-based adventure game implemented in C++ using object-oriented programming principles. The game features a player navigating through a grid-based map, encountering various entities such as treasures, traps, and walls. The goal is to collect as much gold as possible while avoiding traps that reduce health.
2. Project Structure
The project is organized into several key components:
2.1 Entity System
•	Base Class (Entity)
o	Abstract base class defining the interface for all game entities.
o	Virtual methods: getSymbol(), getColor(), and interact().
•	Derived Classes
o	Treasure ($): Increases player's gold.
o	Trap (!): Decreases player's health.
o	Neutral (.): Does nothing.
o	Wall (#): Blocks movement.
2.2 Player Class
•	Tracks player position (x, y), health, and gold.
•	Provides movement logic (move()) with collision detection.
•	Checks if the player is alive (isAlive()).
2.3 Game Class
•	Manages the game grid (vector<vector<shared_ptr<Entity>>>).
•	Initializes the grid with random entities (initGrid()).
•	Handles game loop (run()) and rendering (printGrid()).
2.4 Cross-Platform Support
•	Uses preprocessor directives (#ifdef _WIN32) to handle:
o	Console colors (Windows vs. Unix-like systems).
o	Screen clearing (system("cls") or system("clear")).
o	Keyboard input (_getch() on Windows).
3. Key Features
•	Randomized Map Generation
o	The grid is populated with random entities (30% treasure, 30% traps, 40% neutral).
o	Walls surround the edges of the map.
•	Interactive Gameplay
o	Player moves with WASD keys.
o	Entities trigger interactions (gold gain, health loss, or blocking movement).
•	Visual Feedback
o	Colored output (treasure = yellow, traps = red, walls = gray, player = green).
o	Health and gold status displayed at each turn.
•	Error Handling
o	Prevents out-of-bound movement with exceptions.
4. Technical Challenges & Solutions
1.	Cross-Platform Compatibility
o	Used #ifdef to handle different console commands for Windows and Unix-like systems.
o	Implemented a unified color system (SET_COLOR, RESET_COLOR).
2.	Polymorphic Entity System
o	Used shared_ptr<Entity> to allow different derived classes in the grid.
o	Virtual functions ensure correct behavior for each entity type.
3.	Input Handling
o	Used _getch() (Windows) for real-time keyboard input without requiring Enter.
4.	Memory Management
o	Smart pointers (shared_ptr) prevent memory leaks.
5. Possible Improvements
•	More Entities
o	Add enemies, healing items, or keys to unlock doors.
•	Game Saving/Loading
o	Serialize game state to a file.
•	Difficulty Levels
o	Adjust trap frequency or damage based on difficulty.
•	Better UI
o	Add ASCII art, animations, or a proper menu system.
6. Conclusion
This project demonstrates core C++ concepts, including:
•	Object-oriented design (inheritance, polymorphism).
•	STL containers (vector, shared_ptr).
•	Cross-platform development.
•	Game loop and input handling.
The game is functional and extensible, providing a foundation for further enhancements. Future work could include more complex mechanics, procedural generation, or multiplayer support
