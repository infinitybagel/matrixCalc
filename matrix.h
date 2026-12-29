#ifndef MATRIX_H
#define MATRIX_H

typedef struct {
    int rows, cols;
    double **data;
} matrix;

extern int allocCount;                     // count how many malloc() and free() used

matrix createMatrix(int rows, int cols);   // every entry starts at 0

void freeMatrix(matrix *A);                // also sets data to NULL

matrix copyMatrix(const matrix *A);        // a deep copy

matrix identity(int n);                    // create an identity matrix of size n x n

void printMatrix(const matrix *A);         // print the matrix MATLAB style

int isSquare(const matrix *A);             // return 1 if matrix is square, 0 if not

int readInt(int min, int max);             // ensure that we get a valid integer input

int mtrxEquals(const matrix *A, const matrix *B, double tol); // compare matrices: return 1 if they are the exact same, 0 if not

int mtrxAdd(const matrix *A, const matrix *B, matrix *out); // try to add two matrices; return 1 and the sum if the matrices have equal sizes, 0 and no output if not

int mtrxSub(const matrix *A, const matrix *B, matrix *out); // try to subtract two matrices; return 1 and the difference if the matrices have equal sizes, 0 and no output if not

matrix scalarMult(const matrix *A, double scalar); // multiply the given matrix by a given scalar number and return the new matrix

matrix transpose(const matrix *A);         // transpose a matrix

int mtrxMult(const matrix *A, const matrix *B, matrix *out); // try to multiply two matrices; return 1 and the product if the matrices satisfy the rules for matrix multiplication, return 0 if the two matrices cannot be multiplied

int mtrxPower(const matrix *A, int k, matrix *out); // try to multiply a matrix by itself k times; return 1 and the result if the matrix is square, return 0 if the matrix is rectangular and therefore cannot be raised to a power

void fillMatrix(matrix *A, const double values[]); // fills a matrix from a normal array

void check(const char *name, int passed);  // quickly test a function/operation

void runTests();                           // test new functions directly, no input from user needed

void testTranspose();

void testAdd();

void testSub();

void testMult();

void testEquals();

void testPower();

#endif