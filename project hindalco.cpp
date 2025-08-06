#include <iostream>
#include <vector>
#include <memory>
#include <cstdlib>
#include <ctime>
#include <stdexcept>
#include <conio.h> // For _getch() on Windows

using namespace std;

// Cross-platform color handling
#ifdef _WIN32
#include <windows.h>
#define SET_COLOR(c) SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c)
#define RESET_COLOR() SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7)
#define COLOR_RED 12
#define COLOR_GREEN 10
#define COLOR_YELLOW 14
#define COLOR_GRAY 8
#else
#define SET_COLOR(c) cout << "\033[" << c << "m"
#define RESET_COLOR() cout << "\033[0m"
#define COLOR_RED 31
#define COLOR_GREEN 32
#define COLOR_YELLOW 33
#define COLOR_GRAY 37
#endif

// Base Entity
class Entity {
public:
    virtual ~Entity() {}
    virtual char getSymbol() const = 0;
    virtual int getColor() const = 0;
    virtual void interact(int& health, int& gold) = 0;
};

class Treasure : public Entity {
public:
    char getSymbol() const override { return '$'; }
    int getColor() const override { return COLOR_YELLOW; }
    void interact(int& health, int& gold) override {
        int found = rand() % 20 + 10;
        gold += found;
        SET_COLOR(COLOR_YELLOW);
        cout << "Found " << found << " gold!" << endl;
        RESET_COLOR();
    }
};

class Trap : public Entity {
public:
    char getSymbol() const override { return '!'; }
    int getColor() const override { return COLOR_RED; }
    void interact(int& health, int& gold) override {
        int damage = rand() % 15 + 5;
        health -= damage;
        SET_COLOR(COLOR_RED);
        cout << "Trap! -" << damage << " health!" << endl;
        RESET_COLOR();
    }
};

class Neutral : public Entity {
public:
    char getSymbol() const override { return '.'; }
    int getColor() const override { return COLOR_GRAY; }
    void interact(int&, int&) override {}
};

class Wall : public Entity {
public:
    char getSymbol() const override { return '#'; }
    int getColor() const override { return COLOR_GRAY; }
    void interact(int&, int&) override {
        cout << "Can't move through walls!" << endl;
    }
};

class Player {
private:
    int health = 100;
    int gold = 0;
    int x, y;

public:
    Player(int startX, int startY) : x(startX), y(startY) {}

    void move(int dx, int dy, const vector<vector<shared_ptr<Entity>>>& grid) {
        int newX = x + dx;
        int newY = y + dy;

        if (newX < 0 || newY < 0 || newX >= grid[0].size() || newY >= grid.size()) {
            throw out_of_range("Can't move outside the map!");
        }

        grid[newY][newX]->interact(health, gold);
        x = newX;
        y = newY;
    }

    int getX() const { return x; }
    int getY() const { return y; }
    int getHealth() const { return health; }
    int getGold() const { return gold; }
    bool isAlive() const { return health > 0; }
};

class Game {
private:
    vector<vector<shared_ptr<Entity>>> grid;
    Player player;

    void initGrid(int width, int height) {
        grid.resize(height);
        for (int i = 0; i < height; ++i) {
            grid[i].resize(width);
            for (int j = 0; j < width; ++j) {
                int r = rand() % 10;
                if (r < 3) grid[i][j] = make_shared<Treasure>();
                else if (r < 6) grid[i][j] = make_shared<Trap>();
                else grid[i][j] = make_shared<Neutral>();
            }
        }
        for (int i = 0; i < height; ++i) {
            grid[i][0] = make_shared<Wall>();
            grid[i][width - 1] = make_shared<Wall>();
        }
        for (int j = 0; j < width; ++j) {
            grid[0][j] = make_shared<Wall>();
            grid[height - 1][j] = make_shared<Wall>();
        }
    }

    void printGrid() {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
        for (int i = 0; i < grid.size(); ++i) {
            for (int j = 0; j < grid[i].size(); ++j) {
                if (i == player.getY() && j == player.getX()) {
                    SET_COLOR(COLOR_GREEN);
                    cout << 'P';
                } else {
                    SET_COLOR(grid[i][j]->getColor());
                    cout << grid[i][j]->getSymbol();
                }
                RESET_COLOR();
            }
            cout << endl;
        }
        cout << "Health: " << player.getHealth() << " | Gold: " << player.getGold() << endl;
        cout << "Move: WASD | Quit: Q" << endl;
    }

public:
    Game(int width, int height) : player(1, 1) {
        initGrid(width, height);
    }

    void run() {
        while (player.isAlive()) {
            printGrid();
            char input = _getch();
            try {
                switch (tolower(input)) {
                    case 'w': player.move(0, -1, grid); break;
                    case 's': player.move(0, 1, grid); break;
                    case 'a': player.move(-1, 0, grid); break;
                    case 'd': player.move(1, 0, grid); break;
                    case 'q': return;
                    default: cout << "Use W A S D keys to move." << endl;
                }
            } catch (const exception& e) {
                cout << "Error: " << e.what() << endl;
            }
        }
        cout << "Game Over! Final Gold: " << player.getGold() << endl;
    }
};

int main() {
    srand(time(0));
    Game game(10, 10);
    game.run();
    return 0;
}

