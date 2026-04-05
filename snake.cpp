#include <iostream>
#include <vector>
#include <cstdlib>
#include <algorithm>
#include <ctime>
using namespace std;

// Point class
class Point {
    int x, y;
public:
    Point(int x = 0, int y = 0) : x(x), y(y) {}
    void setX(int xValue) { x = xValue; }
    void setY(int yValue) { y = yValue; }
    int getX() const { return x; }
    int getY() const { return y; }
    bool operator==(const Point& p) const {
        return x == p.x && y == p.y;
    }
};

// Snake class
class Snake {
    vector<Point> body;
    char direction;
public:
    Snake(int startx, int starty) {
        body.push_back(Point(startx, starty));
        direction = 'U';
    }
    void move() {
        int newX = body.front().getX();
        int newY = body.front().getY();
        if (direction == 'R') newX++;
        if (direction == 'L') newX--;
        if (direction == 'U') newY--;
        if (direction == 'D') newY++;
        body.insert(body.begin(), Point(newX, newY));
        body.pop_back();
    }
    void grow() {
        Point tail = body.back();
        body.push_back(tail);
    }
    void changeDirection(char c) {
        if ((direction == 'R' && c == 'L') ||
            (direction == 'L' && c == 'R') ||
            (direction == 'U' && c == 'D') ||
            (direction == 'D' && c == 'U'))
            return;
        direction = c;
    }
    bool isSelfCollision() {
        Point head = body.front();
        for (int i = 1; i < body.size(); i++) {
            if (body[i].getX() == head.getX() && body[i].getY() == head.getY())
                return true;
        }
        return false;
    }
    Point getHeadPosition() { return body.front(); }
    vector<Point> getBody() { return body; }
};

// Food class
class Food {
public:
    int x, y;
    int width, height;

    Food(int w, int h) : width(w), height(h) { spawn(); }

    void spawn() {
        x = rand() % width;
        y = rand() % height;
    }
    int getX() { return x; }
    int getY() { return y; }
};

// Wall class
class Wall {
    vector<Point> wallPositions;
    int width, height;
public:
    Wall(int w = 20, int h = 20) : width(w), height(h) {}
    void generateWalls() {
        for (int top = 0; top < width; top++)
            wallPositions.push_back(Point(top, 0));
        for (int x = 0; x < width; x++)
            wallPositions.push_back(Point(x, height - 1));
        for (int y = 0; y < height; y++)
            wallPositions.push_back(Point(0, y));
        for (int y = 0; y < height; y++)
            wallPositions.push_back(Point(width - 1, y));
    }
    bool isWall(Point head) {
        for (int i = 0; i < wallPositions.size(); i++) {
            if (head.getX() == wallPositions[i].getX() && head.getY() == wallPositions[i].getY())
                return true;
        }
        return false;
    }
};

// Game class
class Game {
    Snake snake;
    int width, height;
    Food food;
    Wall wall;
    int score;
    bool gameOver;
public:
    Game(int w = 20, int h = 20)
        : width(w), height(h), snake(w / 2, h / 2), food(w, h), wall(w, h), gameOver(false), score(0) {
        wall.generateWalls();
        food.spawn();
    }

    int getScore() { return score; }

    void run() {
        while (!gameOver) {
            processInput();
            update();
            render();
        }
        cout << "\nGame Over! Final Score: " << score << endl;
    }

private:
    void processInput() {
        char ch;
        cout << "Enter direction (W/A/S/D): ";
        cin >> ch;
        if (ch == 'W' || ch == 'w') snake.changeDirection('U');
        else if (ch == 'A' || ch == 'a') snake.changeDirection('L');
        else if (ch == 'S' || ch == 's') snake.changeDirection('D');
        else if (ch == 'D' || ch == 'd') snake.changeDirection('R');
    }

    void update() {
        snake.move();
        if (wall.isWall(snake.getHeadPosition())) gameOver = true;
        if (snake.isSelfCollision()) gameOver = true;
        if (snake.getHeadPosition() == Point(food.getX(), food.getY())) {
            snake.grow();
            score += 10;
            food.spawn();
        }
    }

    void render() {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
        for (int i = 0; i < width + 2; i++) cout << "#";
        cout << endl;

        for (int y = 0; y < height; y++) {
            cout << "#";
            for (int x = 0; x < width; x++) {
                if (x == snake.getHeadPosition().getX() && y == snake.getHeadPosition().getY())
                    cout << "O";
                else if (x == food.getX() && y == food.getY())
                    cout << "*";
                else
                    cout << " ";
            }
            cout << "#" << endl;
        }

        for (int i = 0; i < width + 2; i++) cout << "#";
        cout << endl << "Score: " << score << endl;
    }
};

void printMenu() {
    cout << "==============================\n";
    cout << "   WELCOME TO SNAKE GAME \n";
    cout << "==============================\n\n";
    cout << "1. Start Game\n";
    cout << "2. Instructions\n";
    cout << "3. Exit\n";
}

void printInstructions() {
    cout << "\n===== INSTRUCTIONS =====\n";
    cout << "Use W = Up\n";
    cout << "Use A = Left\n";
    cout << "Use S = Down\n";
    cout << "Use D = Right\n";
    cout << "Press Enter after each move.\n";
    cout << "Eat * to grow and earn points.\n";
    cout << "Avoid walls and your own body!\n";
}

int main() {
    srand(time(0));
    int choice;
    while (true) {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
        printMenu();
        cout << "\nEnter your choice: ";
        cin >> choice;

        if (choice == 1) {
            Game game(20, 10);
            game.run();
            cout << "Your Final Score: " << game.getScore() << endl;
            cout << "Press Enter to return to menu...";
            cin.ignore();
            cin.get();
        } else if (choice == 2) {
#ifdef _WIN32
            system("cls");
#else
            system("clear");
#endif
            printInstructions();
            cout << "Press Enter to return to menu...";
            cin.ignore();
            cin.get();
        } else if (choice == 3) {
            cout << "Exiting the game. Goodbye!\n";
            break;
        } else {
            cout << "Invalid choice! Try again.\n";
        }
    }
    return 0;
}