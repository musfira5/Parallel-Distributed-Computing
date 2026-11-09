/* #include <iostream>
#include <chrono>

using namespace std;
using namespace chrono;

int main()
{
    const int SIZE = 100000000;

    long long sum = 0;

    // Start timer
    auto start = high_resolution_clock::now();

    // Sequential loop
    for (int i = 0; i < SIZE; i++)
    {
        sum += i;
    }

    // Stop timer
    auto end = high_resolution_clock::now();

    // Calculate execution time
    auto duration = duration_cast<milliseconds>(end - start);

    cout << "Sequential Version" << endl;
    cout << "Sum = " << sum << endl;
    cout << "Execution Time = " << duration.count() << " ms" << endl;

    return 0;
}
*/

/* 
#include <iostream>
#include <chrono>
#include <omp.h>

using namespace std;
using namespace chrono;

int main()
{
    const int SIZE = 100000000;

    long long sum = 0;

    // Ask user for number of threads
    int numberOfThreads;

    cout << "Enter number of threads: ";
    cin >> numberOfThreads;

    // Start timer
    auto start = high_resolution_clock::now();

    // Parallel loop
    #pragma omp parallel for num_threads(numberOfThreads) reduction(+:sum)
    for (int i = 0; i < SIZE; i++)
    {
        sum += i;
    }

    // Stop timer
    auto end = high_resolution_clock::now();

    // Calculate execution time
    auto duration = duration_cast<milliseconds>(end - start);

    cout << endl;
    cout << "OpenMP Parallel Version" << endl;
    cout << "Number of Threads = " << numberOfThreads << endl;
    cout << "Sum = " << sum << endl;
    cout << "Execution Time = " << duration.count() << " ms" << endl;

    return 0;
}
*/
/*
#include <iostream>
#include <omp.h>

using namespace std;

int main()
{
    const int SIZE = 10;

    int A[SIZE];
    int B[SIZE];
    int C[SIZE];

    // Initialize arrays
    for (int i = 0; i < SIZE; i++)
    {
        A[i] = i + 1;
        B[i] = (i + 1) * 10;
    }

    // Parallel vector addition
    #pragma omp parallel for
    for (int i = 0; i < SIZE; i++)
    {
        C[i] = A[i] + B[i];
    }

    cout << "Vector Addition:" << endl;

    for (int i = 0; i < SIZE; i++)
    {
        cout << A[i] << " + "
             << B[i] << " = "
             << C[i] << endl;
    }

    return 0;
}
*/
/* #include <iostream>
#include <omp.h>

using namespace std;

int main()
{
    const int SIZE = 10;

    int A[SIZE];
    int B[SIZE];
    int C[SIZE];

    // Initialize arrays
    for (int i = 0; i < SIZE; i++)
    {
        A[i] = i + 1;
        B[i] = (i + 1) * 2;
    }

    // Parallel array multiplication
    #pragma omp parallel for
    for (int i = 0; i < SIZE; i++)
    {
        C[i] = A[i] * B[i];
    }

    cout << "Array Multiplication:" << endl;

    for (int i = 0; i < SIZE; i++)
    {
        cout << A[i] << " * "
             << B[i] << " = "
             << C[i] << endl;
    }

    return 0;
}
*/
#include <iostream>
#include <omp.h>

using namespace std;

int main()
{
    const int ROWS = 3;
    const int COLS = 3;

    int A[ROWS][COLS] =
    {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    int B[ROWS][COLS] =
    {
        {10, 20, 30},
        {40, 50, 60},
        {70, 80, 90}
    };

    int C[ROWS][COLS];

    // Parallel matrix addition
    #pragma omp parallel for collapse(2)
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            C[i][j] = A[i][j] + B[i][j];
        }
    }

    cout << "Matrix Addition:" << endl;

    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            cout << C[i][j] << "\t";
        }

        cout << endl;
    }

    return 0;
}