#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

const int maxrows = 20;
const int maxcols = 20;

int readnumber(string message, int low, int high );
void printmaze(const int maze[][maxcols], int rows, int cols, int currrent_row , int current_col );
bool checkmoves(string moves );
void generatemaze(int maze[][maxcols] , int rows, int cols);
void showhistory(const vector<char> history);

void validation(const int maze[][maxcols] , int rows, int cols,
                  int& currrent_row , int& current_col, vector<char>& history );

int main()
{
    srand(time(NULL));

    int maze[maxrows][maxcols];
    int rows, cols;
    int currrent_row = 0, current_col = 0;   
    vector<char> history;         
    int choice;

    cout << "maze path validator: "  << endl;
    rows = readnumber("enter number of rows (2-20): ", 2, maxrows);
    cols = readnumber("enter number of columns (2-20): ", 2 , maxcols);
    generatemaze(maze, rows, cols);
    printmaze(maze, rows, cols, currrent_row, current_col);

    do {
        cout << "\n      MENU      \n";
        cout << "1. generate new maze; \n";
        cout << "2. change maze size; \n";
        cout << "3. input and validate path; \n";
        cout << "4. show current position; \n";
        cout << "5. show path history;  \n";
        cout << "6. quit. \n";
        choice = readnumber("your choice: ", 1, 6);

        switch (choice) {
        case 1:
        case 2:
            if (choice == 2) {
                rows = readnumber("enter the number of rows (2-20): ", 2, maxrows);
                cols = readnumber("enter the number of colums (2-20): ", 2, maxcols);
            }
            generatemaze(maze , rows, cols);
            currrent_row = 0;
            current_col = 0;
            history.clear();
            printmaze(maze , rows , cols , currrent_row , current_col);
            break;
        case 3:
            validation(maze, rows, cols, currrent_row, current_col, history);
            break;
        case 4:
            cout << " current position: row " << currrent_row + 1
                 << ", column " << current_col + 1 << endl;
            printmaze(maze, rows, cols, currrent_row, current_col);
            break;
        case 5:
            showhistory(history);
            break;
        case 6:
            cout << "BYE!" << endl;
            break;
        }
    } while (choice != 6);
}


int readnumber(string message, int low, int high)
{
    string text;
    int number {0};
    bool valid = false;

    do {
        cout << message;
        cin >> text;

        
        valid = text.size() <= 2 ;
        for (size_t i = 0; i < text.size(); i++)
            if (text[i] < '0' || text[i] > '9' )
                valid = false;

        if (valid) {
            number = 0;
            for (size_t i = 0; i < text.size(); i++)
                number = number * 10 + (text[i] - '0');
            if (number < low || number > high)
                valid = false;
        }

        if (!valid)
            cout << "invalid input, try again. " << endl;
    } while (!valid);

    return number;
}

void validation(const int maze[][maxcols], int rows, int cols,
                  int& currrent_row,  int& current_col, vector<char>& history )
{
    if (currrent_row == rows - 1 && current_col == cols - 1) {
        cout << "you've  reached the end! generate a new maze. " << endl;
        return;
    }

    string moves;
    cout << "enter moves (W, A, S, D) without spaces: ";
    cin >> moves;

    if (!checkmoves(moves)) {
        cout << " invalid input! use only W, A, S and D. " << endl;
        return;
    }

    for (size_t i = 0; i < moves.size(); i++) {
        char m = moves[i];
        if (m == 'w') m = 'W';
        if (m == 'a') m = 'A';
        if (m == 's') m = 'S';
        if (m == 'd') m = 'D';
        int newrow = currrent_row;
        int newcol = current_col;

        if (m == 'W')
            newrow--;
        else if (m == 'S')
            newrow++;
        else if (m == 'A')
            newcol--;
        else
            newcol++;

        if (newrow < 0 || newrow >= rows || newcol < 0 || newcol >= cols) {
            cout << "Move " << i + 1 << " (" << m << ") goes outside the maze." << endl;
            break;
        }
        if (maze[newrow][newcol] == 1) {
            cout << "Move " << i + 1 << " (" << m << ") hits a wall." << endl;
            break;
        }

        currrent_row = newrow;
        current_col = newcol;
        history.push_back(m);

        cout << "\n move: " << m << "   total moves: " << history.size();
        printmaze(maze, rows, cols, currrent_row, current_col);

        if (currrent_row == rows - 1 && current_col == cols - 1) {
            cout << "valid path! you've reached the end in "
                 << history.size() << " moves." << endl;
            return;
        }
    }

    cout << "you didnt reached the end. moves made: " << history.size() << endl;
}



void generatemaze(int maze[][maxcols], int rows, int cols)
{
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++ ) {
            if (rand() % 100 < 35)
                maze[i][j] = 1;
            else
                maze[i][j] = 0;
        }

    int r = 0, c = 0;
    maze[r][c] = 0;
    while (r < rows - 1 || c < cols - 1 ) {
        if (r == rows - 1)
            c++;                   
        else if (c == cols - 1)
            r++;                    
        else if (rand() % 2 == 0)
            r++;
        else
            c++;
        maze[r][c] = 0;
    }
}

void printmaze(const int maze[][maxcols], int rows , int cols, int currrent_row, int current_col)
{
    cout << endl;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++ ) {
            if (i == rows - 1 && j == cols - 1)
                cout << "E ";
            else if (i == currrent_row && j == current_col && (i != 0  || j != 0))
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
void showhistory(const vector<char> history)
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


bool checkmoves(string  moves)
{
    for (size_t i = 0; i < moves.size(); i++ ) {
        char m = moves[i];
        if (m != 'W' && m != 'A' &&  m != 'S' && m != 'D' &&
            m != 'w' && m != 'a' &&  m != 's' && m != 'd' )
            return false;
    }
    return true;
}