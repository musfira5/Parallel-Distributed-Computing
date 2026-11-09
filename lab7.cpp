
#include <iostream>
#include <omp.h>
using namespace std;

const int N = 1000;

// Function to perform different amounts of work
double calculation(int i)
{
    double x = 1.0;

    for (int j = 0; j < (N - i) * 200; j++)
    {
        x = x * 1.0000001 + 0.0000001;
    }

    return x;
}

int main()
{
    double sum, start, end;

    // Static Scheduling
    sum = 0;
    start = omp_get_wtime();

    #pragma omp parallel for num_threads(4) schedule(static) reduction(+:sum)
    for (int i = 0; i < N; i++)
    {
        sum += calculation(i);
    }

    end = omp_get_wtime();
    cout << "Static Time: " << end - start << " seconds\n";


    // Dynamic Scheduling
    sum = 0;
    start = omp_get_wtime();

    #pragma omp parallel for num_threads(4) schedule(dynamic, 1) reduction(+:sum)
    for (int i = 0; i < N; i++)
    {
        sum += calculation(i);
    }

    end = omp_get_wtime();
    cout << "Dynamic Time: " << end - start << " seconds\n";


    // Guided Scheduling
    sum = 0;
    start = omp_get_wtime();

    #pragma omp parallel for num_threads(4) schedule(guided, 1) reduction(+:sum)
    for (int i = 0; i < N; i++)
    {
        sum += calculation(i);
    }

    end = omp_get_wtime();
    cout << "Guided Time: " << end - start << " seconds\n";

    return 0;
}
