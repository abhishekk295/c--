#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

// Function to print the Tic Tac Toe board
void printBoard(const vector<char>& board) {
    cout << " " << board[0] << " | " << board[1] << " | " << board[2] << endl;
    cout << "---+---+---" << endl;
    cout << " " << board[3] << " | " << board[4] << " | " << board[5] << endl;
    cout << "---+---+---" << endl;
    cout << " " << board[6] << " | " << board[7] << " | " << board[8] << endl;
}

// Function to check if a player has won
bool checkWin(const vector<char>& board, char symbol) {
    // Check row
    for (int i = 0; i < 9; i += 3) {
        if (board[i] == symbol && board[i+1] == symbol && board[i+2] == symbol)
            return true;
    }
    // Check columns
    for (int i = 0; i < 3; ++i) {
        if (board[i] == symbol && board[i+3] == symbol && board[i+6] == symbol)
            return true;
    }
    // Check diagonals
    if ((board[0] == symbol && board[4] == symbol && board[8] == symbol) ||
        (board[2] == symbol && board[4] == symbol && board[6] == symbol))
        return true;
    
    return false;
}

// Function to check if the board is full (tie)
bool boardFull(const vector<char>& board) {
    for (char cell : board) {
        if (cell == ' ')
            return false;
    }
    return true;
}

// Function for the computer's move (random)
int computerMove(const vector<char>& board) {
    vector<int> availableMoves;
    for (int i = 0; i < 9; ++i) {
        if (board[i] == ' ')
            availableMoves.push_back(i);
    }
    // Generate a random move from available moves
    int randomIndex = rand() % availableMoves.size();
    return availableMoves[randomIndex];
}

int main() {
    vector<char> board(9, ' '); // Initialize board with empty spaces
    srand(time(0)); // Seed for random number generator
    
    bool playerTurn = true; // Player's turn is true, computer's turn is false
    
    cout << "Welcome to Tic Tac Toe!" << endl;
    cout << "You are X, and the computer is O." << endl;
    cout << "Use the numpad to make your move." << endl;
    cout << " 7 | 8 | 9 " << endl;
    cout << "---+---+---" << endl;
    cout << " 4 | 5 | 6 " << endl;
    cout << "---+---+---" << endl;
    cout << " 1 | 2 | 3 " << endl;
    
    while (true) {
        printBoard(board);
        int move;
        if (playerTurn) {
            cout << "Your move (1-9): ";
            cin >> move;
            move--; // Convert move to 0-based index
            while (move < 0 || move > 8 || board[move] != ' ') {
                cout << "Invalid move. Please choose an empty cell (1-9): ";
                cin >> move;
                move--;
            }
        } else {
            cout << "Computer's move:" << endl;
            move = computerMove(board);
        }
        
        board[move] = playerTurn ? 'X' : 'O'; // Place X or O on the board
        
        // Check if the current player wins
        if (checkWin(board, playerTurn ? 'X' : 'O')) {
            printBoard(board);
            if (playerTurn)
                cout << "Congratulations! You win!" << endl;
            else
                cout << "Computer wins!" << endl;
            break;
        }
        
        // Check if the board is full (tie)
        if (boardFull(board)) {
            printBoard(board);
            cout << "It's a tie!" << endl;
            break;
        }
        
        playerTurn = !playerTurn; // Switch turns
    }
    
    cout << "Thanks for playing!" << endl;
    
    return 0;
}
