
/* #include <iostream>
#include <omp.h>

using namespace std;

int main()
{
    int counter = 0;
    int numberOfThreads = 4;
    int increments = 1000000;

    #pragma omp parallel num_threads(numberOfThreads) shared(counter)
    {
        for (int i = 0; i < increments; i++)
        {
            counter = counter + 1;
        }
    }

    cout << "Without Synchronization" << endl;
    cout << "Expected Counter Value: "
         << numberOfThreads * increments << endl;
    cout << "Actual Counter Value: " << counter << endl;

    return 0;
}
*/


#include <iostream>
#include <omp.h>

using namespace std;

int main()
{
    int counter = 0;
    int numberOfThreads = 4;
    int increments = 1000000;
    int actualThreads = 0;

    #pragma omp parallel num_threads(numberOfThreads) shared(counter, actualThreads)
    {
        #pragma omp single
        {
            actualThreads = omp_get_num_threads();
        }

        for (int i = 0; i < increments; i++)
        {
            #pragma omp critical
            {
                counter = counter + 1;
            }
        }
    }

    cout << "With Synchronization" << endl;
    cout << "Number of Threads: " << actualThreads << endl;
    cout << "Expected Counter Value: "
         << numberOfThreads * increments << endl;
    cout << "Actual Counter Value: " << counter << endl;

    return 0;
}
