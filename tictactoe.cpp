#include <iostream>
#include <limits>
#include <string>

using namespace std;

void printBoard(const char board[3][3]) {
    cout << "\n";
    cout << "  1   2   3\n";
    for (int row = 0; row < 3; ++row) {
        cout << row + 1 << ' ';
        for (int column = 0; column < 3; ++column) {
            cout << ' ' << board[row][column];
            if (column < 2) {
                cout << " |";
            }
        }
        cout << '\n';
        if (row < 2) {
            cout << "  ---+---+---\n";
        }
    }
    cout << "\n";
}

char winner(const char board[3][3]) {
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] != ' ' &&
            board[i][0] == board[i][1] &&
            board[i][1] == board[i][2]) {
            return board[i][0];
        }
        if (board[0][i] != ' ' &&
            board[0][i] == board[1][i] &&
            board[1][i] == board[2][i]) {
            return board[0][i];
        }
    }

    if (board[0][0] != ' ' &&
        board[0][0] == board[1][1] &&
        board[1][1] == board[2][2]) {
        return board[0][0];
    }
    if (board[0][2] != ' ' &&
        board[0][2] == board[1][1] &&
        board[1][1] == board[2][0]) {
        return board[0][2];
    }

    return ' ';
}

bool boardFull(const char board[3][3]) {
    for (int row = 0; row < 3; ++row) {
        for (int column = 0; column < 3; ++column) {
            if (board[row][column] == ' ') {
                return false;
            }
        }
    }
    return true;
}

int main() {
    char board[3][3] = {
        {' ', ' ', ' '},
        {' ', ' ', ' '},
        {' ', ' ', ' '}
    };
    char currentPlayer = 'X';

    cout << "Tic-Tac-Toe\n";
    cout << "Enter a row and column (for example: 1 3).\n";

    while (true) {
        printBoard(board);
        cout << "Player " << currentPlayer << ", choose a square: ";

        int row;
        int column;
        if (!(cin >> row >> column)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter two numbers.\n";
            continue;
        }

        if (row < 1 || row > 3 || column < 1 || column > 3) {
            cout << "Row and column must be from 1 to 3.\n";
            continue;
        }

        row -= 1;
        column -= 1;
        if (board[row][column] != ' ') {
            cout << "That square is already occupied.\n";
            continue;
        }

        board[row][column] = currentPlayer;

        char winningPlayer = winner(board);
        if (winningPlayer != ' ') {
            printBoard(board);
            cout << "Player " << winningPlayer << " wins!\n";
            break;
        }
        if (boardFull(board)) {
            printBoard(board);
            cout << "It's a draw!\n";
            break;
        }

        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }

    return 0;
}