#include <iostream>
#include <iomanip>
#include <vector>

using namespace std;

int main() {
    int m, n;

    // 1. 詢問矩陣大小
    cout << "請輸入列數 (m): ";
    cin >> m;
    cout << "請輸入行數 (n): ";
    cin >> n;

    // 使用 vector 來動態建立 m x n 矩陣
    vector<vector<double>> matrix(m, vector<double>(n));

    // 2. 讓使用者輸入矩陣數值
    cout << "請輸入矩陣的數值 (按列輸入):" << endl;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> matrix[i][j];
        }
    }

    // 3. 高斯-喬登消去法
    int pivotRow = 0;
    for (int j = 0; j < n && pivotRow < m; j++) {
        // 尋找此行第一個非零項作為樞紐 (簡單防錯)
        int current = pivotRow;
        while (current < m && matrix[current][j] == 0) current++;

        if (current == m) continue; // 這行全是 0，跳過

        // 交換列 (如果需要)
        swap(matrix[pivotRow], matrix[current]);

        // 單位化樞紐
        double pivotVal = matrix[pivotRow][j];
        for (int k = 0; k < n; k++) {
            matrix[pivotRow][k] /= pivotVal;
        }

        // 消去其他列
        for (int i = 0; i < m; i++) {
            if (i != pivotRow) {
                double factor = matrix[i][j];
                for (int k = 0; k < n; k++) {
                    matrix[i][k] -= factor * matrix[pivotRow][k];
                }
            }
        }
        pivotRow++;
    }

    // 4. 輸出結果 (小數點後一位)
    cout << "\n--- 簡化列梯形 (RREF) ---" << endl;
    cout << fixed << setprecision(1);
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            // 修正小數誤差導致顯示 -0.0 的問題
            if (matrix[i][j] > -0.05 && matrix[i][j] < 0.05) matrix[i][j] = 0.0;
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }

    return 0;
}