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

#include "matrix.h"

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