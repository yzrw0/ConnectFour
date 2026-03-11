#include <iostream>
#include <windows.h>
using namespace std;

const int ROWS = 6;
const int COLS = 7;
char board[ROWS][COLS];
void setColor(int c) { SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c); }

void initBoard() {
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++) board[i][j] = ' ';
}

void drawBoard() {
    system("cls");
    setColor(11); cout << "  1   2   3   4   5   6   7\n";
    for (int i = 0; i < ROWS; i++) {
        setColor(11); cout << "| ";
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 'X') setColor(12); 
            else if (board[i][j] == 'O') setColor(14); 
            cout << board[i][j];
            setColor(11); cout << " | ";
        }
        cout << "\n-----------------------------\n";
    }
}

bool placeDisc(int col, char symbol) {
    if (col < 0 || col >= COLS || board[0][col] != ' ') return false;
    for (int i = ROWS - 1; i >= 0; i--) {
        if (board[i][col] == ' ') {
            board[i][col] = symbol;
            return true;
        }
    }
    return false;
}

bool checkWin(char s) {
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++) {
            if (j + 3 < COLS && board[i][j] == s && board[i][j + 1] == s && board[i][j + 2] == s && board[i][j + 3] == s) return true;
            if (i + 3 < ROWS && board[i][j] == s && board[i + 1][j] == s && board[i + 2][j] == s && board[i + 3][j] == s) return true;
            if (i + 3 < ROWS && j + 3 < COLS && board[i][j] == s && board[i + 1][j + 1] == s && board[i + 2][j + 2] == s && board[i + 3][j + 3] == s) return true;
            if (i + 3 < ROWS && j - 3 >= 0 && board[i][j] == s && board[i + 1][j - 1] == s && board[i + 2][j - 2] == s && board[i + 3][j - 3] == s) return true;
        }
    return false;
}

int main() {
    initBoard();
    string name;
    cout << "Enter player name: "; cin >> name;
    bool playerTurn = true;
    while (true) {
        drawBoard();
        if (playerTurn) {
            int col;
            cout << name << " (X), choose column (1-7): "; cin >> col;
            if (!placeDisc(col - 1, 'X')) continue;
            if (checkWin('X')) { drawBoard(); cout << name << " WINS!\n"; break; }
        }
        else {
            int col = rand() % 7;
            while (!placeDisc(col, 'O')) col = rand() % 7;
            if (checkWin('O')) { drawBoard(); cout << "Computer WINS!\n"; break; }
        }
        playerTurn = !playerTurn;
    }
    return 0;
}