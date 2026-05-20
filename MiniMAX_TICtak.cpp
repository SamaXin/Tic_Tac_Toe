#include <bits/stdc++.h>
using namespace std;

const char EMPTY = ' ';
const char player_x = 'X'; // negative values for evaluation
const char player_o = 'O'; // positive values for evaluation
vector<vector<char>> board(3, vector<char>(3, EMPTY));

// Struct to represent a move
struct Move {
    int row;
    int col;
};

// Function to print the board
void print() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << board[i][j] << '|';
        }
        cout << endl;
    }
}

// Function to check if a move is valid
bool isvalid(int move) {
    int row = (move - 1) / 3;
    int col = (move - 1) % 3;
    if (board[row][col] == EMPTY) return true;
    return false;
}

// Function to make a move
void makemove(int move, char player) {
    int row = (move - 1) / 3;
    int col = (move - 1) % 3;
    board[row][col] = player;
}

// Function to check if a player has won
bool checkwinner(char player) {
    // Check rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) return true;
    }
    // Check columns
    for (int i = 0; i < 3; i++) {
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) return true;
    }
    // Check diagonals
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) return true;
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) return true;

    return false;
}

// Function to evaluate the board
int evaluate() {
    if (checkwinner(player_o)) return 1; // AI wins
    if (checkwinner(player_x)) return -1; // Human wins
    return 0; // Game is not over yet or draw
}

// Minimax function
int minimax(int depth, bool aiTurn) {
    int score = evaluate();
    if (score != 0) return score; // Terminal node reached (win or loss)
    
    // Check for draw
    bool isDraw = true;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                isDraw = false;
                break;
            }
        }
    }
    if (isDraw) return 0;
    if (aiTurn) { // AI's turn (maximizing)
        int bestScore = INT_MIN;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = player_o;
                    bestScore = max(bestScore, minimax(depth - 1, false));
                    board[i][j] = EMPTY; // Undo move
                }
            }
        }
        return bestScore;
    } else { // Player's turn (minimizing)
        int bestScore = INT_MAX;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = player_x;
                    bestScore = min(bestScore, minimax(depth - 1, true));
                    board[i][j] = EMPTY; // Undo move
                }
            }
        }
        return bestScore;
    }
}

// Function to find the best move for AI
Move mm() {
    Move bestMove;
    int bestVal = INT_MIN;
    bestMove.row = -1;
    bestMove.col = -1;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = player_o;
                int moveVal = minimax(8, false);
                board[i][j] = EMPTY; // Undo move

                if (moveVal > bestVal) {
                    bestMove.row = i;
                    bestMove.col = j;
                    bestVal = moveVal;
                }
            }
        }
    }
    return bestMove;
}

int main() {
    while (true) {
        // Man's turn
        int move;
        cout << "Your move: ";
        cin >> move;
        cout << endl;
        while (!isvalid(move)) {
            cout << "Not a valid move. Try again: ";
            cin >> move;
            cout << endl;
        }
        makemove(move, player_x);
        print();
        cout << endl;
        if (checkwinner(player_x)) {
            cout << "Man wins!" << endl;
            break;
        }

        // Check if game is over or not
        bool moveleft = false;
        for (int i = 1; i <= 9; i++) {
            if (isvalid(i)) {
                moveleft = true;
                break;
            }
        }
        if (!moveleft) {
            cout << "Draw Game" << endl;
            break;
        }

        // Computer's turn
        Move m = mm();
        if (m.row == -1 || m.col == -1) {
            cout << "Draw Game" << endl;
            break;
        }
        board[m.row][m.col] = player_o;
        print();
        cout << endl;
        if (checkwinner(player_o)) {
            cout << "Computer wins!" << endl;
            break;
        }
    }
}

