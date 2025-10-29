/*
Sydney Smith
3126906
Wednesday 9 am
*/

#include <iostream> //inputs
#include <vector>
#include <fstream>
#include <iomanip> //formatting
using namespace std;

using Matrix = vector<vector<int>>;

// Read values from a file into the matrix
// Function to print a matrix
void printMatrix(const Matrix &M) {
    for (auto &row : M) {
        for (auto val : row) 
            cout << setw(4) << val; //align the cols
        cout << "\n";
    }
}

// Loads matrices from file
bool loadMatrices(const string &filename, Matrix &A, Matrix &B, int &N) {
    ifstream infile(filename);
    if (!infile) {
        cout << "Unable to open file: " << filename << "\n"; //alternative if
        return false;
    }
    //just reads the file
    infile >> N;

    A.resize(N, vector<int>(N)); //matrix a, read in first for loop
    B.resize(N, vector<int>(N)); //matrix b, read in second for loop

    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            infile >> A[i][j];

    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            infile >> B[i][j];

    infile.close();
    return true;
}

// Function to add two matrices
Matrix addMatrices(const Matrix &A, const Matrix &B) {
    int N = A.size();
    Matrix C(N, vector<int>(N));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            C[i][j] = A[i][j] + B[i][j]; //adds the values each box in m1 and m2
    return C;
}

// Function to multiply two matrices
Matrix multiplyMatrices(const Matrix &A, const Matrix &B) {
    int N = A.size();
    Matrix C(N, vector<int>(N, 0));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            for (int k = 0; k < N; ++k)
                C[i][j] += A[i][k] * B[k][j]; //follows the formula of row in m1 by col in m2
    return C;
}

// Function to sum main and secondary diagonals
pair<int,int> sumDiagonals(const Matrix &M) {
    int N = M.size();
    int mainDiag = 0, secDiag = 0;
    for (int i = 0; i < N; ++i) {
        mainDiag += M[i][i];
        secDiag += M[i][N-1-i];
    }
    return {mainDiag, secDiag}; //both of the diagonals
}

// Swap columns
void swapCols(Matrix &M, int c1, int c2) {
    int N = M.size();
    if (c1 >= 0 && c1 < N && c2 >= 0 && c2 < N) { //swapping cols if then for loop
        for (int i = 0; i < N; ++i)
            swap(M[i][c1], M[i][c2]);
        printMatrix(M);
    } else {
        cout << "Invalid column indices.\n";
    }
}

// Swap da rows
void swapRows(Matrix &M, int r1, int r2) {
    int N = M.size();
    if (r1 >= 0 && r1 < N && r2 >= 0 && r2 < N) {
        swap(M[r1], M[r2]);
        printMatrix(M);
    } else {
        cout << "Invalid row indices.\n";
    }
}

// update an element
void updateMatrix(Matrix &M, int row, int col, int value) {
    int N = M.size();
    if (row >= 0 && row < N && col >= 0 && col < N) {
        M[row][col] = value;
        printMatrix(M);
    } else {
        cout << "Invalid row or column index.\n";
    }
}

// Menu interface

int main() {

    string filename;
    cout << "\nPlease enter the filename containing the matrices: ";
    cin >> filename;

    Matrix A, B;
    int N;
    if (!loadMatrices(filename, A, B, N)) return 1;

    cout << "\nMatrix A:\n"; printMatrix(A);
    cout << "\nMatrix B:\n"; printMatrix(B);

    // 1. Add matrices
    cout << "\nA + B\n";
    Matrix sum = addMatrices(A, B);
    printMatrix(sum);

    // 2. Multiply matrices
    cout << "\nA * B\n";
    Matrix product = multiplyMatrices(A, B);
    printMatrix(product);

    // 3. Sum diagonals of both matrices
    cout << "\nDiagonal Sums\n";
    pair<int,int> diagA = sumDiagonals(A);
    pair<int,int> diagB = sumDiagonals(B);
    cout << "Matrix A → Main: " << diagA.first << ", Secondary: " << diagA.second << "\n";
    cout << "Matrix B → Main: " << diagB.first << ", Secondary: " << diagB.second << "\n";

    // 4. Swap rows
    cout << "\n[4] Swap rows in Matrix A:\n";
    int r1, r2;
    cout << "Enter two row indices to swap (0 to " << N-1 << "): ";
    cin >> r1 >> r2;
    swapRows(A, r1, r2);

    // swaps cols w input
    cout << "\n[5] Swap columns in Matrix B:\n";
    int c1, c2;
    cout << "Enter two column indices to swap (0 to " << N-1 << "): ";
    cin >> c1 >> c2;
    swapCols(B, c1, c2);

    // update elements
    cout << "\n[6] Update an element in Matrix A:\n";
    int row, col, val;
    cout << "Enter row index, column index, and new value: ";
    cin >> row >> col >> val;
    updateMatrix(A, row, col, val);

    cout << "\nAll operations completed successfully.\n";
    cout << "Program finished.\n";

    return 0;
}

