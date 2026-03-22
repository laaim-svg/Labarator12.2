#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <cmath>

using namespace std;
using namespace chrono;

class KQueensSolver {
private:
    int k;
    int count_matrix;
    int count_optimized;


    // СПОСОБ 1: С использованием матрицы

    bool isSafeMatrix(const vector<vector<int>>& board, int row, int col) {
        for (int i = 0; i < row; i++) {
            if (board[i][col] == 1)
                return false;
        }

        for (int i = row, j = col; i >= 0 && j >= 0; i--, j--) {
            if (board[i][j] == 1)
                return false;
        }

        for (int i = row, j = col; i >= 0 && j < k; i--, j++) {
            if (board[i][j] == 1)
                return false;
        }

        return true;
    }

    void solveMatrixRecursive(vector<vector<int>>& board, int row) {
        if (row == k) {
            count_matrix++;
            return;
        }

        for (int col = 0; col < k; col++) {
            if (isSafeMatrix(board, row, col)) {
                board[row][col] = 1;
                solveMatrixRecursive(board, row + 1);
                board[row][col] = 0;
            }
        }
    }

   
    // СПОСОБ 2: Оптимизированный (одномерный массив)
    
    bool isSafeOptimized(const vector<int>& positions, int currentRow, int currentCol) {
        for (int prevRow = 0; prevRow < currentRow; prevRow++) {
            int prevCol = positions[prevRow];

            if (prevCol == currentCol)
                return false;

            if (abs(prevRow - currentRow) == abs(prevCol - currentCol))
                return false;
        }
        return true;
    }

    void solveOptimizedRecursive(vector<int>& positions, int row) {
        if (row == k) {
            count_optimized++;
            return;
        }

        for (int col = 0; col < k; col++) {
            if (isSafeOptimized(positions, row, col)) {
                positions[row] = col;
                solveOptimizedRecursive(positions, row + 1);
            }
        }
    }

public:
    KQueensSolver(int k) : k(k), count_matrix(0), count_optimized(0) {}

    int solveWithMatrix() {
        count_matrix = 0;
        vector<vector<int>> board(k, vector<int>(k, 0));
        solveMatrixRecursive(board, 0);
        return count_matrix;
    }

    int solveOptimized() {
        count_optimized = 0;
        vector<int> positions(k, -1);
        solveOptimizedRecursive(positions, 0);
        return count_optimized;
    }
};

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");

    int K;
    cout << "Введите количество ферзей (K): ";
    cin >> K;

    if (K < 1) {
        cout << "K должно быть больше 0" << endl;
        return 1;
    }

    if (K > 15) {
        cout << "Предупреждение: для K > 15 время выполнения может быть значительным" << endl;
    }

    KQueensSolver solver(K);

    // Решение методом с матрицей
    int countMatrix = solver.solveWithMatrix();
    cout << "Количество расстановок (метод с матрицей): " << countMatrix << endl;

    // Решение оптимизированным методом
    int countOptimized = solver.solveOptimized();
    cout << "Количество расстановок (оптимизированный метод): " << countOptimized << endl;

    return 0;
}