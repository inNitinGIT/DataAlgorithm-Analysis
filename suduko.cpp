#include <iostream>
using namespace std;

#define N 4

bool isValid(int grid[N][N], int row, int col, int num)
{
    for (int i = 0; i < N; i++)
    {
        if (grid[row][i] == num)
            return false;
        if (grid[i][col] == num)
            return false;
    }
    if (row == col)
    {
        for (int i = 0; i < N; i++)
        {
            if (grid[i][i] == num)
                return false;
        }
    }
    if (row + col == N - 1)
    {
        for (int i = 0; i < N; i++)
        {
            if (grid[i][N - 1 - i] == num)
                return false;
        }
    }
    return true;
}
int main()
{
    
    int grid[N][N] = {0};
    int row = 0, col = 0;
    int stack[N * N] = {0};
    int pos = 0;
    while (pos >= 0 && pos < N * N)
    {
        row = pos / N;
        col = pos % N;
        int num;
        bool placed = false;
        for (num = stack[pos] + 1; num <= N; num++)
        {
            if (isValid(grid, row, col, num))
            {
                grid[row][col] = num;
                stack[pos] = num;
                placed = true;
                break;
            }
        }

        if (placed)
        {pos++;}
        else
        {
            grid[row][col] = 0;
            stack[pos] = 0;
            pos--;
        }
    }
    if (pos == N * N)
    {
        cout << "Valid 4x4 Diagonal Sudoku:\n";
        for (int i = 0; i < N; i++)
        {
             for (int j = 0; j < N; j++)
            {
                cout << grid[i][j] << " ";
            }
            cout << endl;
        }
    }
    else
    {
        cout << "No solution found.\n";
    }

    return 0;
}