// Assignment #2: Maze Path Validator
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

// maximum size of the maze
const int MAX_ROWS = 20;
const int MAX_COLS = 20;

int readNumber(string message, int low, int high);
void generateMaze(int maze[][MAX_COLS], int rows, int cols);
void printMaze(const int maze[][MAX_COLS], int rows, int cols, int curRow, int curCol);
bool checkMoves(string moves);
void validatePath(const int maze[][MAX_COLS], int rows, int cols,
                  int& curRow, int& curCol, vector<char>& history);
void showHistory(const vector<char> history);

int main()
{
    srand(time(NULL));

    int maze[MAX_ROWS][MAX_COLS];
    int rows, cols;
    int curRow = 0, curCol = 0;   // the start point is the top left cell
    vector<char> history;         // all valid moves
    int choice;

    cout << "Maze Path Validator" << endl;
    rows = readNumber("Enter number of rows (2-20): ", 2, MAX_ROWS);
    cols = readNumber("Enter number of columns (2-20): ", 2, MAX_COLS);
    generateMaze(maze, rows, cols);
    printMaze(maze, rows, cols, curRow, curCol);

    do {
        cout << "\n--- MENU ---" << endl;
        cout << "1. generate new maze" << endl;
        cout << "2. change maze size" << endl;
        cout << "3. input and validate path" << endl;
        cout << "4. show current position" << endl;
        cout << "5. show path history" << endl;
        cout << "6. quit" << endl;
        choice = readNumber("ypur choice: ", 1, 6);

        switch (choice) {
        case 1:
        case 2:
            // only option 2 asks for the new size
            if (choice == 2) {
                rows = readNumber("enter number of rows (2-20): ", 2, MAX_ROWS);
                cols = readNumber("enter number of columns (2-20): ", 2, MAX_COLS);
            }
            generateMaze(maze, rows, cols);
            curRow = 0;
            curCol = 0;
            history.clear();
            printMaze(maze, rows, cols, curRow, curCol);
            break;
        case 3:
            validatePath(maze, rows, cols, curRow, curCol, history);
            break;
        case 4:
            cout << "Current position: row " << curRow + 1
                 << ", column " << curCol + 1 << endl;
            printMaze(maze, rows, cols, curRow, curCol);
            break;
        case 5:
            showHistory(history);
            break;
        case 6:
            cout << "Goodbye!" << endl;
            break;
        }
    } while (choice != 6);
}

// asks until the user enters a whole number between low and high
int readNumber(string message, int low, int high)
{
    string text;
    int number {0};
    bool valid = false;

    do {
        cout << message;
        cin >> text;

        // the text must contain only 1 or 2 digits
        valid = text.size() <= 2;
        for (size_t i = 0; i < text.size(); i++)
            if (text[i] < '0' || text[i] > '9')
                valid = false;

        if (valid) {
            stringstream s(text);
            s >> number;
            if (number < low || number > high)
                valid = false;
        }

        if (!valid)
            cout << "invalid input, try again." << endl;
    } while (!valid);

    return number;
}

// 1 is a wall and 0 is a path
void generateMaze(int maze[][MAX_COLS], int rows, int cols)
{
    // about 35% of the cells become walls
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++) {
            if (rand() % 100 < 35)
                maze[i][j] = 1;
            else
                maze[i][j] = 0;
        }

    // open one random way from start to end, so the maze can be solved
    int r = 0, c = 0;
    maze[r][c] = 0;
    while (r < rows - 1 || c < cols - 1) {
        if (r == rows - 1)
            c++;                    // bottom row: can only go right
        else if (c == cols - 1)
            r++;                    // last column: can only go down
        else if (rand() % 2 == 0)
            r++;
        else
            c++;
        maze[r][c] = 0;
    }
}

// # wall, . path, S start, E end, P current position
void printMaze(const int maze[][MAX_COLS], int rows, int cols, int curRow, int curCol)
{
    cout << endl;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (i == rows - 1 && j == cols - 1)
                cout << "E ";
            else if (i == curRow && j == curCol && (i != 0 || j != 0))
                cout << "P ";
            else if (i == 0 && j == 0)
                cout << "S ";
            else if (maze[i][j] == 1)
                cout << "# ";
            else
                cout << ". ";
        }
        cout << endl;
    }
}

// returns true if every letter is W, A, S or D
bool checkMoves(string moves)
{
    for (size_t i = 0; i < moves.size(); i++) {
        char m = toupper(moves[i]);
        if (m != 'W' && m != 'A' && m != 'S' && m != 'D')
            return false;
    }
    return true;
}

// makes the moves one by one, starting from the current position
void validatePath(const int maze[][MAX_COLS], int rows, int cols,
                  int& curRow, int& curCol, vector<char>& history)
{
    if (curRow == rows - 1 && curCol == cols - 1) {
        cout << "You already reached the end. Generate a new maze." << endl;
        return;
    }

    string moves;
    cout << "enter moves (W, A, S, D) without spaces: ";
    cin >> moves;

    if (!checkMoves(moves)) {
        cout << "invalid input. Use only W, A, S and D." << endl;
        return;
    }

    for (size_t i = 0; i < moves.size(); i++) {
        char m = toupper(moves[i]);
        int newRow = curRow;
        int newCol = curCol;

        if (m == 'W')
            newRow--;
        else if (m == 'S')
            newRow++;
        else if (m == 'A')
            newCol--;
        else
            newCol++;

        // check the borders first, then the wall
        if (newRow < 0 || newRow >= rows || newCol < 0 || newCol >= cols) {
            cout << "Move " << i + 1 << " (" << m << ") goes outside the maze." << endl;
            break;
        }
        if (maze[newRow][newCol] == 1) {
            cout << "Move " << i + 1 << " (" << m << ") hits a wall." << endl;
            break;
        }

        curRow = newRow;
        curCol = newCol;
        history.push_back(m);

        cout << "\nMove: " << m << "   Total moves: " << history.size();
        printMaze(maze, rows, cols, curRow, curCol);

        if (curRow == rows - 1 && curCol == cols - 1) {
            cout << "Valid path! You reached the end in "
                 << history.size() << " moves." << endl;
            return;
        }
    }

    cout << "The end is not reached yet. Moves made: " << history.size() << endl;
}

void showHistory(const vector<char> history)
{
    if (history.empty()) {
        cout << "no moves yet." << endl;
        return;
    }
    cout << "path history: ";
    for (char m : history)
        cout << m << ' ';
    cout << "\number of moves: " << history.size() << endl;
}