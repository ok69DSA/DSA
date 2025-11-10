#include <iostream>
using namespace std;

#define MAX 100   // maximum number of non-zero elements

struct Element {
    int row;
    int col;
    int value;
};

// Function to convert normal matrix to sparse matrix
int convertToSparse(int mat[10][10], int rows, int cols, Element sparse[MAX]) {
    int k = 1; // index starts from 1 for data
    int count = 0;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (mat[i][j] != 0) {
                sparse[k].row = i;
                sparse[k].col = j;
                sparse[k].value = mat[i][j];
                k++;
                count++;
            }
        }
    }
    sparse[0].row = rows;
    sparse[0].col = cols;
    sparse[0].value = count; // store count at 0th position
    return count;
}

// Function to display sparse matrix
void displaySparse(Element sparse[MAX]) {
    cout << "\nRow\tCol\tValue\n";
    int total = sparse[0].value;
    for (int i = 0; i <= total; i++) {
        cout << sparse[i].row << "\t" << sparse[i].col << "\t" << sparse[i].value << endl;
    }
}

// Function to add two sparse matrices
void addSparse(Element A[MAX], Element B[MAX], Element C[MAX]) {
    if (A[0].row != B[0].row || A[0].col != B[0].col) {
        cout << "\nAddition not possible! Matrix dimensions do not match.\n";
        C[0].value = 0;
        return;
    }

    int i = 1, j = 1, k = 1;
    int totalA = A[0].value;
    int totalB = B[0].value;

    while (i <= totalA && j <= totalB) {
        if (A[i].row == B[j].row && A[i].col == B[j].col) {
            int sum = A[i].value + B[j].value;
            if (sum != 0) {
                C[k].row = A[i].row;
                C[k].col = A[i].col;
                C[k].value = sum;
                k++;
            }
            i++;
            j++;
        } else if (A[i].row < B[j].row || (A[i].row == B[j].row && A[i].col < B[j].col)) {
            C[k++] = A[i++];
        } else {
            C[k++] = B[j++];
        }
    }

    while (i <= totalA) C[k++] = A[i++];
    while (j <= totalB) C[k++] = B[j++];

    C[0].row = A[0].row;
    C[0].col = A[0].col;
    C[0].value = k - 1;
}

// Function to find department (row) with maximum total equipment
void findMaxDepartment(Element C[MAX]) {
    int rows = C[0].row;
    int total = C[0].value;
    int sum[10] = {0};

    for (int i = 1; i <= total; i++) {
        sum[C[i].row] += C[i].value;
    }

    int maxDept = 0, maxSum = sum[0];
    for (int i = 1; i < rows; i++) {
        if (sum[i] > maxSum) {
            maxSum = sum[i];
            maxDept = i;
        }
    }

    cout << "\nDepartment with maximum total equipment: Department " << (maxDept + 1)
         << " (Total = " << maxSum << ")\n";
}

// Function to display normal matrix
void displayMatrix(int mat[10][10], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            cout << mat[i][j] << "\t";
        cout << endl;
    }
}

// ---------------- MAIN PROGRAM ----------------
int main() {
    int rows, cols;
    int mat1[10][10], mat2[10][10];
    Element sparse1[MAX], sparse2[MAX], sumSparse[MAX];

    cout << "Enter number of departments (rows): ";
    cin >> rows;
    cout << "Enter number of equipment types (columns): ";
    cin >> cols;

    cout << "\nEnter equipment data for Hospital 1:\n";
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            cin >> mat1[i][j];

    cout << "\nEnter equipment data for Hospital 2:\n";
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            cin >> mat2[i][j];

    cout << "\nHospital 1 Matrix:\n";
    displayMatrix(mat1, rows, cols);
    cout << "\nHospital 2 Matrix:\n";
    displayMatrix(mat2, rows, cols);

    convertToSparse(mat1, rows, cols, sparse1);
    convertToSparse(mat2, rows, cols, sparse2);

    cout << "\nSparse Matrix for Hospital 1:";
    displaySparse(sparse1);
    cout << "\nSparse Matrix for Hospital 2:";
    displaySparse(sparse2);

    addSparse(sparse1, sparse2, sumSparse);
    if (sumSparse[0].value > 0) {
        cout << "\nSparse Matrix after Addition:";
        displaySparse(sumSparse);
        findMaxDepartment(sumSparse);
    }

    return 0;
}

