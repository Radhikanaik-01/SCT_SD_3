#include <iostream>
using namespace std;

const int N = 9;

bool isValid(int grid[N][N], int row, int col, int num) {
    for (int x = 0; x < N; x++) 
        if (grid[row][x] == num || grid[x][col] == num) 
            return false;
    
    int startRow = row - row % 3, startCol = col - col % 3;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (grid[i + startRow][j + startCol] == num)
                return false;
    
    return true;
}

bool solve(int grid[N][N]) {
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            if (grid[row][col] == 0) {
                for (int num = 1; num <= 9; num++) {
                    if (isValid(grid, row, col, num)) {
                        grid[row][col] = num;
                        if (solve(grid)) return true;
                        grid[row][col] = 0;
                    }
                }
                return false;
            }
        }
    }
    return true;
}

void printGrid(int grid[N][N]) {
    for (int i = 0; i < N; i++) {
        if (i % 3 == 0 && i != 0) cout << "------+-------+------" << endl;
        for (int j = 0; j < N; j++) {
            if (j % 3 == 0 && j != 0) cout << "| ";
            cout << (grid[i][j] ? to_string(grid[i][j]) : ".") << " ";
        }
        cout << endl;
    }
}

int main() {
    int grid[N][N] = {0};
    
    cout << "Enter Sudoku (0 for empty):" << endl;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            cin >> grid[i][j];
    
    cout << "\nUnsolved:" << endl;
    printGrid(grid);
    
    if (solve(grid)) {
        cout << "\nSolved:" << endl;
        printGrid(grid);
    } else {
        cout << "No solution!" << endl;
    }
    
    return 0;
}