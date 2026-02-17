


#include <iostream>
using namespace std;

int board[10][10];
int n;
int starter;

void placeTowers(int row, int col) {
    if (row == n) return;
    
    if (col == n) {
        placeTowers(row + 1, 0);
        return;
    }
    
    board[row][col] = 0;
    
    if (row % 2 == 0) {
        if (col == (row / 2) % n)
            board[row][col] = starter;
    } else {
        if (col == n - 1 - ((row - 1) / 2) % n)
            board[row][col] = (starter == 1) ? 2 : 1;
    }
    
    placeTowers(row, col + 1);
}

void printBoard(int row, int col) {
    if (row == n) return;
    
    if (col == n) {
        cout << endl;
        printBoard(row + 1, 0);
        return;
    }
    
    cout << board[row][col] << " ";
    printBoard(row, col + 1);
}

int main() {
    cout << "Enter board size n: ";
    cin >> n;
    
    cout << "Enter starter tower type (1 for Queen, 2 for Knight): ";
    cin >> starter;
    
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            board[i][j] = 0;
    
    placeTowers(0, 0);
    
    printBoard(0, 0);
    
    return 0;
}
