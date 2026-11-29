#include<iostream>
#include<cstring>
#include<math.h>
#include<stdexcept>
using namespace std;

// representation of a NumaArray
struct NumaArray{
    int* val; // pointer of the array data
    int dim; // dimensions of the array
    int* shape; //shape of the array(rows, cols)
    int size; //size = number of elements
};

// create a NumaArray
NumaArray* createNumaArray(const int* shape, int dim) {
    if (shape == nullptr || dim <= 0) {
        cout << "Error: Invalid dimensions | NumaArray\n";
        return nullptr;
    }

    NumaArray* n1 = new(nothrow) NumaArray;

    if (n1 == nullptr) {
        cout << "Array creation failed | NumaArray\n";
        return nullptr;
    }

    n1->shape = new(nothrow) int[dim];

    if (n1->shape == nullptr) {
        cout << "Array creation failed | NumaArray Shape\n";
        delete n1;
        return nullptr;
    }

    n1->dim = dim;
    n1->size = 1;

    for (int i = 0; i < dim; i++) {
        if (shape[i] <= 0) {
            cout << "Error: Invalid shape\n";
            delete[] n1->shape;
            delete n1;
            return nullptr;
        }

        n1->shape[i] = shape[i];
        n1->size *= shape[i];
    }

    n1->val = new(nothrow) int[n1->size]();

    if (n1->val == nullptr) {
        cout << "Array creation failed | NumaArray values\n";
        delete[] n1->shape;
        delete n1;
        return nullptr;
    }

    return n1;
}

//calculate the total number of elements(size)
int lenNumaArray(const int* shape, int dim){
    int s=1;
    for(int i=0;i<dim;i++){
        s*=shape[i];
    }
    return s;
}

// return array properties
void showNumaArray(const NumaArray* n1){
    if(n1 == nullptr) {
        cout << "Array is empty" << endl;
        return;
    }
    cout << "NumaArray | Shape: (";
    for(int i=0;i<n1->dim;i++){
        cout << n1->shape[i];
        if(i < n1->dim-1){
            cout << ", ";
        }
    }
    cout <<  ") | Size: " << n1->size << "\n";
    for(int i=0;i<n1->size;i++){
        cout << n1->val[i];
        if((i+1)%n1->shape[1] == 0){
            cout << "\n";
        }
        else{
            cout << " ";
        }
    }
}

// delete NumaArray
void delNumaArray(NumaArray* n1){
    if(n1!=nullptr){
        delete[] n1->shape;
        delete[] n1->val;
        delete n1;
    }
}

// create a NumaArray initialized with 0s
NumaArray *zeros(const int* shape, int dim){
    NumaArray *n1= createNumaArray(shape, dim);
    for(int i=0;i<n1->size;i++){
        n1->val[i] = 0;
    }
    return n1;
}

// create an identity  matrix
NumaArray *eye(const int *shape, int dim){
    NumaArray *n1= createNumaArray(shape,dim);
    if(n1 == nullptr) return nullptr;

    if(dim!=2){
        cerr << "eye() currently only supports 2D arrays\n";
        return nullptr;
    }

    int r = n1->shape[0], c = n1->shape[1];

    for(int i = 0 ;i<min(r,c);i++) {
        n1->val[i*c+i]=1;
    }
    return n1;
}

// create a NumaArray initialized with 1s
NumaArray *ones(const int* shape, int dim){
    NumaArray *n1 = createNumaArray(shape, dim);
    for(int i=0;i<n1->size;i++){
        n1->val[i] = 1;
    }
    return n1;
}

// check if two NumaArrays have same shape
bool checkShape(const NumaArray* n1, const NumaArray* n2){
    if(n1 == nullptr || n2 == nullptr){
        return false;
    }
    if(n1->dim != n2->dim || n1->size != n2->size){
        return false;
    }
    for(int i = 0; i < n1->dim; i++){
        if(n1->shape[i] != n2->shape[i]){
            return false;
        }
    }
    return true;
}

// add two NumaArray elements, element-wise
NumaArray *add(const NumaArray* n1, const NumaArray* n2){
    if(!checkShape(n1,n2)){
        cerr << "Shape mismatch | NumaArray shape\n";
        return nullptr;
    }
    NumaArray* res = createNumaArray(n1->shape, n1->dim);
    if(res == nullptr){
        cout << "Failed creation | Resulting NumaArray doesn't exist\n";
        return nullptr;
    }
    for(int i=0;i<n1->size;i++){
        res->val[i] = n1->val[i] + n2->val[i];
    }
    return res;
}

// subtract two NumaArrays, element-wise
NumaArray *subtract(const NumaArray* n1,const NumaArray* n2){
    if(!checkShape(n1, n2)){
        cerr << "Shape mismatch | NumaArray shape\n";
        return nullptr;
    }
    NumaArray *res = createNumaArray(n1->shape, n1->dim);
    if(res == nullptr){
        cout << "Failed creation | Resulting NumaArray doesn't exist\n";
        return nullptr;
    }
    for(int i=0;i<n1->size;i++){
        res->val[i] = n1->val[i]-n2->val[i]; 
    }
    return res;
} 

// multiply two NumaArrays, element-wise
NumaArray *product(const NumaArray* n1, const NumaArray* n2){
    if(!checkShape(n1, n2)){
        cerr << "Shape mismatch | NumaArray shape\n";
        return nullptr;
    }
    NumaArray *res = createNumaArray(n1->shape, n1->dim);
    if(res == nullptr){
        cout << "Failed creation | Resulting NumaArray doesn't exist\n";
        return nullptr;
    }
    for(int i=0;i<n1->size;i++){
        res->val[i] = n1->val[i] * n2->val[i];
    }
    return res;
}

// divide two NumaArrays, element-wise
NumaArray *divide(const NumaArray* n1, const NumaArray* n2){
    if(!checkShape(n1, n2)){
        cerr << "Shape mismatch | NumaArray shape\n";
        return nullptr;
    }
    NumaArray *res = createNumaArray(n1->shape, n1->dim);
    if(res == nullptr){
        cout << "Failed creation | Resulting NumaArray doesn't exist\n";
        return nullptr;
    }
    for(int i=0;i<n1->size;i++){
        if(n2->val[i] == 0){
            cerr << "ZeroDivisionError: Can't divide by zero\n";
        }
        res->val[i] = n1->val[i] / n2->val[i];
    }
    return res;
}

// Negate(inverse -> -ve / +ve) element-wise in a NumaArray
NumaArray *neg(NumaArray* n1){
    NumaArray *temp = createNumaArray(n1->shape, n1->dim);
    for(int i=0;i<n1->size;i++){
        n1->val[i] = -n1->val[i];
    }
    return temp;
}

// create a duplicate NumaArray/a copy of it
NumaArray *copyNumaArray(NumaArray *n1){
    NumaArray *cpy = createNumaArray(n1->shape, n1->dim);
    if(cpy == nullptr){
        cout << "Copy array does not exist | Copy NumaArray doesn't exist\n";
        return nullptr;
    }
    memcpy(n1->val, n1->val, n1->size * sizeof(int));
    return cpy;
}

// compare two NumaArrays
bool compNumaArray(const NumaArray* n1, const NumaArray* n2){
    if(!checkShape(n1,n2)) return true;
    for(int i=0;i<n1->dim;i++){
        if(n1->val[i]!=n2->val[i]){
            return false;
        }
    }
    return true;
}

// matrix transposition of a 2D-NumaArray
NumaArray *transpose(const NumaArray* n1){
    if(n1 == nullptr || n1->dim!=2){
        cerr << "Error: Transpose requires a 2D array | NumaArray transpose only supports 2D arrays\n";
        return nullptr;
    }
    
    int newShape[2] = {n1->shape[1], n1->shape[0]};
    NumaArray* res = createNumaArray(newShape, 2);

    for(int i=0;i<newShape[0];i++){
        for(int j=0;j<newShape[1];j++){
            res->val[j*n1->shape[0]+i] = n1->val[i*n1->shape[1] +j];
        }
    }
    return res;
}

NumaArray* strassen_multiply(NumaArray *n1, NumaArray *n2);

// multiply two 2D matrices  
NumaArray* matrix_multiply2D(NumaArray *A, NumaArray *B){
    if(A->dim != 2 || B->dim != 2){
        cerr << "Array dimensions !=2 | matrix multiplication not possible.\n";
        return nullptr;
    }
    if(A->shape[1]!=B->shape[0]){
        cerr << "Array shapes are not equal | matrix multiplication not possible.\n";
        return nullptr;
    }
    int rowA = A->shape[0], rowB = B->shape[0];
    int colA = A->shape[1], colB = B->shape[1];

    int resShape[2] = {rowA, colB};
    NumaArray *C = createNumaArray(resShape,2);
    if(C == nullptr) return nullptr;

    // Initialize C with zeros
    for(int i=0;i<rowA;i++){
        for(int j=0;j<colB;j++){
            C->val[i * colB + j] = 0; 
        }
    }

    for(int i=0;i<rowA;i++){
        for(int j=0;j<colB;j++){
            for(int k=0;k<colA;k++){
                C->val[i * colB + j] += A->val[i * colA + k] * B->val[k * colB + j];
            }   
        }
    }
    return C;
}

// matrix multiplication of multi-dimensional arrays
NumaArray *matrix_multiply(NumaArray *A, NumaArray *B){
    if(A->dim < 2 || B->dim < 2 || A->shape[A->dim-1] != B->shape[B->dim-2]){
        cerr << "Error: wrong dimensions for matrix multiplication\n";
        return nullptr;
    }

    // if both dimensions are same and are square matrices
    if(A->dim == 2 && B->dim ==2 && A->shape[0] == A->shape[1] &&
    B->shape[0]  == B->shape[1] && A->shape[0] == B->shape[0]){
        return strassen_multiply(A,B);
    }
    
    int res_dim = A->dim + B->dim-2;
    int *res_shape = new int[res_dim];

    for(int i=0;i<A->dim;i++){
        res_shape[i] = A->shape[i];
    }
    for(int i=0;i<B->dim;i++){
        res_shape[A->dim - 1+i] = B->shape[i+1];
    }

    NumaArray *res = createNumaArray(res_shape, res_dim);
    delete res_shape;
    int common_dim = A->shape[A->dim-1];
    int res_size = res->size;
    int A_stride = 1, B_stride= 1, res_stride=1;
    for(int i=A->dim-1;i>0;i--){
        A_stride*=A->shape[i];
    }
    for(int i=0;i<res_size;i++){
        res_stride*=res->shape[i];
    }

    for(int i = 0; i < res_size; i++) {
        double sum = 0;
        int A_index = (i / res_stride) * A_stride;
        int B_index = (i % res_stride) / B->shape[B->dim - 1];
        for (int k = 0; k < common_dim; k++) {
            sum += A->val[A_index + k] * B->val[B_index + k * B_stride];
        }
        res->val[i] = sum;
    }
    return res;
}

/*
Helper function for Strassen's multiplication algorithm
- Uses 7 step process for the resultant array using divide 
and conquer method,
- Only works for arrays of 2^n dimensions
*/ 
NumaArray *strassen_multiply(NumaArray *A, NumaArray *B){
    int n = A->shape[0];
    if(n==1){
        NumaArray *C = createNumaArray(A->shape,A->dim);
        C->val[0] = A->val[0] * B->val[0];
        return C;
    }
    int new_n =n/2;
    int new_shape[2] = {new_n, new_n};
    NumaArray *A11, *A12, *A21, *A22, *B11, *B12, *B21, *B22;
    A11 = createNumaArray(new_shape,2);
    A12 = createNumaArray(new_shape,2);
    A21 = createNumaArray(new_shape,2);
    A22 = createNumaArray(new_shape,2);
    B11 = createNumaArray(new_shape,2);
    B12 = createNumaArray(new_shape,2);
    B21 = createNumaArray(new_shape,2);
    B22 = createNumaArray(new_shape,2);
    for(int i=0;i<new_n;i++){
        for(int j=0;j<new_n;j++){
            // for matrix A:
            A11->val[i*new_n + j] = A->val[i*n + j];
            A12->val[i*new_n + j] = A->val[i*n + j + new_n];
            A21->val[i*new_n + j]= A->val[(i+new_n)*n + j]; 
            A22->val[i*new_n + j] = A->val[(i+new_n)*n + j + new_n];
            // for matrix B
            B11->val[i*new_n + j] = B->val[i*n + j];
            B12->val[i*new_n + j] = B->val[i*n + j + new_n];
            B21->val[i*new_n + j] = B->val[(i+new_n)*n + j]; 
            B22->val[i*new_n + j] = B->val[(i+new_n)*n + j + new_n];
        }
    }
    NumaArray *P, *Q, *R, *S, *T, *U, *V;
    P = matrix_multiply(add(A11,A22), add(B11, B22));
    Q = matrix_multiply(add(A21,A22), B11);
    R = matrix_multiply(A11, subtract(B12, B22));
    S = matrix_multiply(A22, subtract(B21, B11));
    T = matrix_multiply(add(A11, A12), B22);
    U = matrix_multiply(subtract(A21, A11), add(B11, B12));
    V = matrix_multiply(subtract(A12,A22), add(B21,B22));
    NumaArray *C11, *C12, *C21, *C22;
    C11 = add(subtract(add(P, S), T), V);
    C12 = add(R, T);
    C21 = add(Q, S);
    C22 = add(subtract(add(P, R), Q), U);
    NumaArray *C = createNumaArray(A->shape, A->dim);
    for(int i = 0; i < new_n; i++){
        for(int j = 0; j < new_n; j++){
            C->val[i*n + j] = C11->val[i*new_n + j]; //Quadrant 1
            C->val[i*n + j + new_n] = C12->val[i*new_n + j]; //Quadrant 2
            C->val[(i + new_n)*n + j] = C21->val[i*new_n + j]; //Quadrant 3
            C->val[(i + new_n)*n + j + new_n] = C22->val[i*new_n + j]; //Quadrant 4
        }
    }
    delNumaArray(A11);
    delNumaArray(A12);
    delNumaArray(A21);
    delNumaArray(A22);
    delNumaArray(B11);
    delNumaArray(B12);
    delNumaArray(B21);
    delNumaArray(B22);
    delNumaArray(P);
    delNumaArray(Q);
    delNumaArray(R);
    delNumaArray(S);
    delNumaArray(T);
    delNumaArray(U);
    delNumaArray(V);
    delNumaArray(C11);
    delNumaArray(C12);
    delNumaArray(C21);
    delNumaArray(C22);
    return C;
}

// Compute product of two arrays in a shape array
int array_product(int *n1, int n){
    int prod =1;
    for(int i =0;i<n;i++){
        prod*=n1[i];
    }
    return prod;
}

// Generate a NumaArray with random integer values b/w low and high
NumaArray *randint(NumaArray *n1,int low, int high, int* shape, int dim){
    NumaArray *res = createNumaArray(shape, dim);
    for(int i=0;i<res->size;i++){
        res->val[i] = low + rand()% (high-low);
    }
    return res;
}

// Reshapes a given NumaArray
NumaArray *reshape(NumaArray* n1, int *new_shape, int new_dim){
    int new_size = array_product(new_shape, new_dim);
    if(new_size!=n1->size){
        cerr << "New shape has different number of elements than the original array | NumaArray reshape\n";
    }
    NumaArray *res=createNumaArray(new_shape, new_dim);
    for(int i=0;i<new_size;i++){
        res->val[i] = n1->val[i];
    }
    return res;
}

// Applies the square root function to each array in a NumaArray
NumaArray *sqrt_NumaArray(NumaArray *n1){
    NumaArray *res = createNumaArray(n1->shape,n1->dim);
    for(int i=0;i<n1->size;i++){
        n1->val[i] = sqrt(n1->val[i]);
    }
    return res;
}

// mean of sum of all elements in a NumaArray
double mean(NumaArray *n1){
    double sum = 0;
    for (int i=0;i<n1->size;i++){
        sum+=n1->val[i];
    }
    return sum/n1->size;
}

// find the maximum value in a NumaArray
int max(NumaArray *n1){
    int maxVal = n1->val[0];
    for(int i=0;i<n1->size;i++){
        if(n1->val[i] > maxVal) maxVal = n1->val[i];
    }
    return maxVal;
}

// applies the exponential function to each element of a NumaArray
NumaArray *exp(NumaArray *n1){
    NumaArray *res = createNumaArray(n1->shape, n1->dim);
    for(int i=0;i<n1->size;i++){
        n1->val[i] = exp(n1->val[i]);
    }
    return res;
}

// power of each element of a NumaArray
NumaArray *pow(NumaArray *n1, double expn){
    NumaArray *res = createNumaArray(n1->shape, n1->dim);
    for (int i=0;i<n1->size;n1->dim){
        n1->val[i]=pow(n1->val[i], expn);
    }
    return res;
}

// Applies the sine function to each element in a NumaArray
NumaArray *sin(NumaArray *n1){
    NumaArray *res = createNumaArray(n1->shape, n1->dim);
    for(int i=0;i<n1->size;i++){
        n1->val[i] = sin(n1->val[i]);
    }
    return res;
}

// Applies the cosine function to each element in the NeuArray
NumaArray* cos(NumaArray* n1) {
    NumaArray* res = createNumaArray(n1->shape, n1->dim);
    for (int i = 0; i < n1->size; i++) {
        res->val[i] = cos(n1->val[i]);
    }
    return res;
}

// Applies the tangent function to each element in the NeuArray
NumaArray* tan(NumaArray* n1) {
    NumaArray* res = createNumaArray(n1->shape, n1->dim);
    for (int i = 0; i < n1->size; i++) {
        res->val[i] = tan(n1->val[i]);
    }
    return res;
}

int main() {

    int shapeA[2] = {8, 8};
    int shapeB[2] = {8, 8};

    NumaArray* A = createNumaArray(shapeA, 2);
    NumaArray* B = createNumaArray(shapeB, 2);

    int valuesA[64];
    for (int i = 0; i < 64; ++i) {
        valuesA[i] = i + 1;
    }

    int valuesB[64];
    for (int i = 0; i < 64; ++i) {
        valuesB[i] = 64 - i;
    }

    for (int i = 0; i < A->size; i++) {
        A->val[i] = valuesA[i];
    }
    for (int i = 0; i < B->size; i++) {
        B->val[i] = valuesB[i];
    }

    cout << "Matrix A:\n";
    showNumaArray(A);

    cout << "\nMatrix B:\n";
    showNumaArray(B);

    NumaArray* C = matrix_multiply2D(A, B);

    cout << "\nStrassen Result:\n";
    showNumaArray(C);

    delNumaArray(A);
    delNumaArray(B);
    delNumaArray(C);

    return 0;
}
