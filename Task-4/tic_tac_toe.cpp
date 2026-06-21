#include <iostream>

using namespace std;

char board[3][3];

void initializeBoard()
{
    char position = '1';

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = position++;
        }
    }
}

void displayBoard()
{
    cout << "\n";

    for (int i = 0; i < 3; i++) {
        cout << " ";

        for (int j = 0; j < 3; j++) {
            cout << board[i][j];

            if (j < 2)
                cout << " | ";
        }

        cout << "\n";

        if (i < 2)
            cout << "---|---|---\n";
    }

    cout << "\n";
}

bool checkWin(char player)
{

    // Check rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
            return true;
    }

    // Check columns
    for (int i = 0; i < 3; i++) {
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
            return true;
    }

    // Check diagonals
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
        return true;

    if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
        return true;

    return false;
}

bool isDraw()
{
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            if (board[i][j] != 'X' && board[i][j] != 'O')
                return false;
        }
    }

    return true;
}

bool makeMove(int choice, char player)
{

    if (choice < 1 || choice > 9)
        return false;

    int row = (choice - 1) / 3;
    int col = (choice - 1) % 3;

    if (board[row][col] == 'X' || board[row][col] == 'O')
        return false;

    board[row][col] = player;
    return true;
}

int main()
{

    char playAgain;

    do {
        initializeBoard();

        char currentPlayer = 'X';
        bool gameOver = false;

        cout << "\n===== TIC TAC TOE =====\n";

        while (!gameOver) {

            displayBoard();

            int choice;

            cout << "Player "
                 << currentPlayer
                 << ", enter position (1-9): ";

            cin >> choice;

            if (!makeMove(choice, currentPlayer)) {
                cout << "Invalid move. Try again.\n";
                continue;
            }

            if (checkWin(currentPlayer)) {
                displayBoard();

                cout << "Player "
                     << currentPlayer
                     << " wins!\n";

                gameOver = true;
            } else if (isDraw()) {
                displayBoard();

                cout << "Game Draw!\n";

                gameOver = true;
            } else {
                currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
            }
        }

        cout << "\nPlay Again? (Y/N): ";
        cin >> playAgain;

    } while (playAgain == 'Y' || playAgain == 'y');

    cout << "\nThanks for playing!\n";

    return 0;
}