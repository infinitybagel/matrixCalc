//Aaron Arnold
//linear algebra calculator using C

/*this program defines the matrix struct and allows users
to do basic matrix manipulations like 
- matrix addition and subtraction
- scalar multiplication and matrix multiplication
- matrix exponentiation
and eventually:
- row echelon and reduced row echelon form
- solving systems of equations
- determinant and inverse
- negative powers, using the inverse
- reading matrices from the user, with a menu
*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int rows, cols;
    double **data;
} matrix;

int allocCount = 0;                        // count how many malloc() and free() used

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

int main(){

    runTests();

    /*
    int n, m;

    printf("Number of rows: ");
    n = readInt(1, 1000);
    printf("Number of columns: ");
    m = readInt(1, 1000);

    matrix A = createMatrix(n, m);
    if(A.data == NULL){
        return 1;
    }
    A.data[0][0] = 7;

    printf("A = \n");
    printMatrix(&A);

    matrix I = identity(3);
    if(I.data == NULL){
        freeMatrix(&A);
        return 1;
    }

    printf("I = \n");
    printMatrix(&I);

    int Square = isSquare(&A);
    if(Square == 1){
        printf("Matrix A is a square matrix.\n");
    }
    else{printf("Matrix A is not a square matrix.\n");}

    Square = isSquare(&I);
    if(Square == 1){
        printf("The identity matrix is always a square matrix.\n");
    }


    //matrix B = A; 
    // we cannot simply create a new matrix equal to A, 
    // this would make B and A share pointers to the same address
    // freeing A and B would cause undefined behavior 
    // because we're trying to free the same memory block twice
    matrix B = copyMatrix(&A);
    if(B.data == NULL){
        freeMatrix(&A);
        freeMatrix(&I);
        return 1;
    }

    B.data[0][0] = 2.5;

    printf("B = \n");
    printMatrix(&B);

    printf("A = \n");
    printMatrix(&A);

    freeMatrix(&A);
    freeMatrix(&B);
    freeMatrix(&I);
    */

    printf("mallocs still in use: %d", allocCount);

    return 0;
}

int readInt(int min, int max){
    int n = 0; //user input
    int ok = scanf("%d", &n); //1 if a number was read

    while(ok != 1 || n < min || n > max){
        while(getchar() != '\n'); //discard the rest of the line
        printf("Enter a whole number from %d to %d: ", min, max);
        ok = scanf("%d", &n);
    }

    return n;
}

matrix createMatrix(int rows, int cols){
    matrix A;
    A.rows = rows;
    A.cols = cols;
   
    A.data = malloc(A.rows * sizeof(double *));
    
    if(A.data == NULL){
        printf("Out of memory\n");
        A.rows = 0;                               // no memory, no entries
        A.cols = 0;
        return A;
    }
    allocCount += 1;
    
    for(int i = 0; i < A.rows; i++){
        A.data[i] = malloc(A.cols * sizeof(double));
        
        if(A.data[i] == NULL){
            for(int k = 0; k < i; k++){
                free(A.data[k]);
                allocCount -= 1;
            }
            free(A.data);
            allocCount -= 1;
            A.data = NULL;

            printf("Out of memory\n");
            A.rows = 0;
            A.cols = 0;
            return A;
        }
        allocCount += 1;
        
        for(int j = 0; j < A.cols; j++){
            A.data[i][j] = 0;                    // initialize each matrix with zeros
        }
    }

    return A;
}

void freeMatrix(matrix *A){
    if(A->data == NULL){
        return;
    }

    for(int i = 0; i < A->rows; i++){
        free(A->data[i]);
        allocCount -= 1;
    }
    free(A->data);
    allocCount -= 1;

    A->data = NULL;
    A->rows = 0;
    A->cols = 0;
}

void printMatrix(const matrix *A){
    for(int i = 0; i < A->rows; i++){
        for(int j = 0; j < A->cols; j++){
            printf("%10.2f", A->data[i][j]);
        }
        printf("\n");
    }
}

int isSquare(const matrix *A){
    return A->rows == A->cols;
}

matrix identity(int n){
    matrix I = createMatrix(n, n);

    if(I.data == NULL){
        return I;
    }

    for(int i = 0; i < I.rows; i++){
        I.data[i][i] = 1.0;
    }

    return I;
}

matrix copyMatrix(const matrix *A){
    matrix copy = createMatrix(A->rows, A->cols);

    for(int i = 0; i < copy.rows; i++){
        for(int j = 0; j < copy.cols; j++){
            copy.data[i][j] = A->data[i][j];
        }
    }

    return copy;
}

int mtrxEquals(const matrix *A, const matrix *B, double tol){
    if(A->rows != B->rows || A->cols != B->cols){
        return 0;
    }

    for(int i = 0; i < A->rows; i++){
        for(int j = 0; j < A->cols; j++){
            if(fabs(A->data[i][j] - B->data[i][j]) > tol){
                return 0;
            }
        }
    }
    return 1;
}

int mtrxAdd(const matrix *A, const matrix *B, matrix *out){
    
    if(A->rows != B->rows || A->cols != B->cols){
        return 0;
    }

    *out = createMatrix(A->rows, A->cols);
    if(out->data == NULL){
        return 0;
    }

    for(int i = 0; i < A->rows; i++){
        for(int j = 0; j < A->cols; j++){
            out->data[i][j] = A->data[i][j] + B->data[i][j];
        }
    }
    return 1;
}

int mtrxSub(const matrix *A, const matrix *B, matrix *out){

    if(A->rows != B->rows || A->cols != B->cols){
        return 0;
    }

    *out = createMatrix(A->rows, A->cols);
    if(out->data == NULL){
        return 0;
    }

    for(int i = 0; i < out->rows; i++){
        for(int j = 0; j < out->cols; j++){
            out->data[i][j] = A->data[i][j] - B->data[i][j];
        }
    }
    return 1;
}

matrix scalarMult(const matrix *A, double scalar){
    matrix out = createMatrix(A->rows, A->cols);

    for(int i = 0; i < out.rows; i++){
        for(int j = 0; j < out.cols; j++){
            out.data[i][j] = scalar * A->data[i][j];
        }
    }
    return out;
}

matrix transpose(const matrix *A){
    matrix out = createMatrix(A->cols, A->rows); // sizes swapped

    for(int i = 0; i < out.rows; i++){
        for(int j = 0; j < out.cols; j++){
            out.data[i][j] = A->data[j][i];
        }
    }
    return out;
}

int mtrxMult(const matrix *A, const matrix *B, matrix *out){
    //rules for matrix multiplication:
    // 1. m x n size matrix can only be multiplied by n x p size matrix
    // 2. the result is m x p size matrix
    // 3. AB_ij is the dot product of the ith row of A and the jth column of B ("row by column")
    
    if(A->cols != B->rows){
        return 0;
    }
    
    *out = createMatrix(A->rows, B->cols);
    if(out->data == NULL){
        return 0;
    }
    
    for(int i = 0; i < out->rows; i++){
        for(int j = 0; j < out->cols; j++){
            double sum = 0;
            for(int k = 0; k < A->cols; k++){
                sum += A->data[i][k] * B->data[k][j];
            }
            out->data[i][j] = sum;
        }
    }

    return 1;
}

int mtrxPower(const matrix *A, int k, matrix *out){
    //rules for raising matrices to a power
    // 1. the matrix must be square
    // 2. for k = 0, the result is an identity matrix
    // 3. for k > 0, multiply A by itself k times
    // 4. for k < 0, A must be square and invertible (det(A) != 0)
    //      take inverse first, then raise it to the positive power (or vice versa)
    
    if(!isSquare(A)){
        return 0;
    }

    //TODO: for k < 0, find the inverse, then raise it to |k|
    if(k < 0){
        return 0;
    }

    // A^0 = I
    *out = identity(A->rows);
    if(out->data == NULL){
        return 0;
    }
    
    matrix next = {0, 0, NULL};

    for(int i = 0; i < k; i++){
        if(!mtrxMult(out, A, &next)){
            freeMatrix(out);
            return 0;
        }
        freeMatrix(out);
        *out = next;
    }
    return 1;
}

void fillMatrix(matrix *A, const double values[]){
    int k = 0;
    for(int i = 0; i < A->rows; i++){
        for(int j = 0; j < A->cols; j++){
            A->data[i][j] = values[k];
            k++;
        }
    }
}

void check(const char *name, int passed){
    printf("%s: %s\n", passed ? "PASS" : "FAIL", name);
}

void runTests(){
    testTranspose();
    testAdd();
    testSub();
    testMult();
    testEquals();
    testPower();
}

void testTranspose(void){
    double aVals[] = {2, 0, -1, 4, -3, 2};
    double expectedVals[] = {2, 4, 0, -3, -1, 2};

    matrix A = createMatrix(2, 3);
    matrix expected = createMatrix(3, 2);
    fillMatrix(&A, aVals);
    fillMatrix(&expected, expectedVals);

    matrix T = transpose(&A);
    check("transpose is correct", T.data != NULL && mtrxEquals(&T, &expected, 1e-9));

    freeMatrix(&A);
    freeMatrix(&expected);
    freeMatrix(&T);
}

void testAdd(){
    double aVals[] = {2, 0, -1, 4, -3, 2};
    double bVals[] = {7, -5, 1, 1, -4, -3};
    double cVals[] = {0, 4, -1, 2};
    double expectedSum[] = {9, -5, 0, 5, -7, -1}; // A + B

    matrix A = createMatrix(2, 3);
    fillMatrix(&A, aVals);
    matrix B = createMatrix(2, 3);
    fillMatrix(&B, bVals);
    matrix C = createMatrix(2, 2);
    fillMatrix(&C, cVals);
    matrix sum = createMatrix(2, 3);
    fillMatrix(&sum, expectedSum);

    matrix out = {0, 0, NULL};

    int ok = mtrxAdd(&A, &B, &out);
    check("A + B is correct", ok && mtrxEquals(&sum, &out, 1e-9));

    ok = mtrxAdd(&A, &C, &out);
    check("A + C returns 0", ok == 0);

    freeMatrix(&A);
    freeMatrix(&B);
    freeMatrix(&C);
    freeMatrix(&sum);
    freeMatrix(&out);
}

void testSub(){
    double aVals[] = {2, 0, -1, 4, -3, 2};
    double bVals[] = {7, -5, 1, 1, -4, -3};
    double cVals[] = {0, 4, -1, 2};
    double expected[] = {-5, 5, -2, 3, 1, 5}; // A - B
    double expected2[] = {3, -5, 3, -7, 2, -7}; // B - 2A

    matrix A = createMatrix(2, 3);
    fillMatrix(&A, aVals);
    matrix B = createMatrix(2, 3);
    fillMatrix(&B, bVals);
    matrix C = createMatrix(2, 2);
    fillMatrix(&C, cVals);
    matrix dif = createMatrix(2, 3);
    fillMatrix(&dif, expected);
    matrix dif2 = createMatrix(2, 3);
    fillMatrix(&dif2, expected2);

    matrix out = {0, 0, NULL};

    int ok = mtrxSub(&A, &B, &out); // A - B
    check("A - B is correct", ok && mtrxEquals(&out, &dif, 1e-9));
    freeMatrix(&out);

    ok = mtrxSub(&A, &C, &out); // A - C
    check("A - C returns 0", ok == 0);

    matrix twoA = scalarMult(&A, 2); // 2A
    ok = mtrxSub(&B, &twoA, &out); // B - 2A
    check("B - 2A is correct", ok && mtrxEquals(&out, &dif2, 1e-9));

    freeMatrix(&A);
    freeMatrix(&B);
    freeMatrix(&C);
    freeMatrix(&dif);
    freeMatrix(&dif2);
    freeMatrix(&twoA);
    freeMatrix(&out);
}

void testMult(){
    double aVals[] = {2, 0, -1, 4, -3, 2};
    double bVals[] = {7, -5, 1, 1, -4, -3};
    double cVals[] = {0, 4, -1, 2};
    double expected[] = {16, -12, 8, 6, -6, 5}; // CA

    matrix A = createMatrix(2, 3);
    fillMatrix(&A, aVals);
    matrix B = createMatrix(2, 3);
    fillMatrix(&B, bVals);
    matrix C = createMatrix(2, 2);
    fillMatrix(&C, cVals);
    matrix mult = createMatrix(2, 3);
    fillMatrix(&mult, expected);

    matrix out = {0, 0, NULL};

    int ok = mtrxMult(&C, &A, &out);
    check("CA is correct", ok && mtrxEquals(&out, &mult, 1e-9));

    ok = mtrxMult(&A, &B, &out);
    check("AB returns 0", ok == 0);

    freeMatrix(&A);
    freeMatrix(&B);
    freeMatrix(&C);
    freeMatrix(&mult);
    freeMatrix(&out);
}

void testEquals(){
    double aVals[] = {2, 0, -1, 4, -3, 2};

    matrix A = createMatrix(2, 3);
    fillMatrix(&A, aVals);
    
    matrix copy = copyMatrix(&A);
    check("A equals its copy", mtrxEquals(&A, &copy, 1e-9));

    if(A.data != NULL && copy.data != NULL){
        copy.data[1][2] = 99;
        check("last entry differs", !mtrxEquals(&A, &copy, 1e-9));
    }

    freeMatrix(&A);
    freeMatrix(&copy);
}

void testPower(){
    double aVals[] = {1, 2, -2, 1};
    double a2Vals[] = {-3, 4, -4, -3}; // A^2
    double bVals[] = {0, 0, 1, 1, 2, 3};

    int ok = 0;

    matrix I = identity(2);

    matrix A = createMatrix(2, 2);
    fillMatrix(&A, aVals);

    matrix Asquared = createMatrix(2, 2);
    fillMatrix(&Asquared, a2Vals);

    matrix B = createMatrix(3, 2);
    fillMatrix(&B, bVals);

    matrix out = {0, 0, NULL};

    ok = mtrxPower(&A, -1, &out);
    check("cannot calculate negative powers right now", ok == 0);
    freeMatrix(&out);

    ok = mtrxPower(&A, 0, &out);
    check("A^0 = I", ok && mtrxEquals(&out, &I, 1e-9));
    freeMatrix(&out);

    ok = mtrxPower(&A, 1, &out);
    check("A^1 = A", ok && mtrxEquals(&out, &A, 1e-9));
    freeMatrix(&out);

    ok = mtrxPower(&A, 2, &out);
    check("A^2 is correct", ok && mtrxEquals(&out, &Asquared, 1e-9));
    freeMatrix(&out);

    ok = mtrxPower(&B, 1, &out);
    check("B cannot be raised to any power", ok == 0);
    freeMatrix(&out);

    freeMatrix(&I);
    freeMatrix(&A);
    freeMatrix(&Asquared);
    freeMatrix(&B);
}