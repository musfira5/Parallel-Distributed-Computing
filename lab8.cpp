
#include <iostream>
#include <vector>
#include <omp.h>
#include <chrono>
#include <iomanip>

using namespace std;
using namespace chrono;

// Version 1: Sequential Matrix Multiplication
void sequentialMultiply(
    const vector<vector<int>>& A,
    const vector<vector<int>>& B,
    vector<vector<int>>& C,
    int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            C[i][j] = 0;

            for (int k = 0; k < n; k++)
            {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

// Version 2: OpenMP Parallel Matrix Multiplication
void parallelMultiply(
    const vector<vector<int>>& A,
    const vector<vector<int>>& B,
    vector<vector<int>>& C,
    int n)
{
    #pragma omp parallel for schedule(static)
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            C[i][j] = 0;

            for (int k = 0; k < n; k++)
            {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

int main()
{
    int sizes[] = {100, 500, 1000};

    cout << fixed << setprecision(3);

    cout << "Parallel Matrix Multiplication\n";
    cout << "---------------------------------------------\n";

    cout << left << setw(15) << "Matrix Size"
         << setw(15) << "Sequential"
         << setw(15) << "Parallel"
         << setw(15) << "Speedup" << endl;

    for (int n : sizes)
    {
        // Create matrices
        vector<vector<int>> A(n, vector<int>(n));
        vector<vector<int>> B(n, vector<int>(n));
        vector<vector<int>> C(n, vector<int>(n));

        // Initialize matrices
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                A[i][j] = (i + j) % 10 + 1;
                B[i][j] = (i * j) % 10 + 1;
            }
        }

        // Measure sequential execution time
        auto start = high_resolution_clock::now();

        sequentialMultiply(A, B, C, n);

        auto end = high_resolution_clock::now();

        double sequentialTime =
            duration<double, milli>(end - start).count();

        // Measure parallel execution time
        start = high_resolution_clock::now();

        parallelMultiply(A, B, C, n);

        end = high_resolution_clock::now();

        double parallelTime =
            duration<double, milli>(end - start).count();

        // Calculate speedup
        double speedup = sequentialTime / parallelTime;

        // Display results
        cout << left << setw(15) << (to_string(n) + "x" + to_string(n))
             << setw(15) << sequentialTime
             << setw(15) << parallelTime
             << setw(15) << speedup << endl;
    }

    cout << "\nNumber of OpenMP threads: "
         << omp_get_max_threads() << endl;

    return 0;
}
