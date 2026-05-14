#include <iostream>
#include <vector>
#include <omp.h>
#include <chrono>
#include <climits>

using namespace std;
using namespace chrono;

// SEQUENTIAL MIN

int min_seq(vector<int> &arr)
{
    int mini = INT_MAX;

    int n = arr.size();

    for (int i = 0; i < n; i++)
    {
        if (arr[i] < mini)
        {
            mini = arr[i];
        }
    }

    return mini;
}

// PARALLEL MIN

int min_par(vector<int> &arr)
{
    int mini = INT_MAX;

    int n = arr.size();

    #pragma omp parallel for reduction(min:mini)
    for (int i = 0; i < n; i++)
    {
        if (arr[i] < mini)
        {
            mini = arr[i];
        }
    }

    return mini;
}

// SEQUENTIAL MAX

int max_seq(vector<int> &arr)
{
    int maxi = INT_MIN;

    int n = arr.size();

    for (int i = 0; i < n; i++)
    {
        if (arr[i] > maxi)
        {
            maxi = arr[i];
        }
    }

    return maxi;
}

// PARALLEL MAX

int max_par(vector<int> &arr)
{
    int maxi = INT_MIN;

    int n = arr.size();

    #pragma omp parallel for reduction(max:maxi)
    for (int i = 0; i < n; i++)
    {
        if (arr[i] > maxi)
        {
            maxi = arr[i];
        }
    }

    return maxi;
}

// SEQUENTIAL SUM

long long sum_seq(vector<int> &arr)
{
    long long sum = 0;

    int n = arr.size();

    for (int i = 0; i < n; i++)
    {
        sum += arr[i];
    }

    return sum;
}

// PARALLEL SUM

long long sum_par(vector<int> &arr)
{
    long long sum = 0;

    int n = arr.size();

    #pragma omp parallel for reduction(+:sum)
    for (int i = 0; i < n; i++)
    {
        sum += arr[i];
    }

    return sum;
}

// SEQUENTIAL AVERAGE

double avg_seq(vector<int> &arr)
{
    long long sum = sum_seq(arr);

    return (double)sum / arr.size();
}

// PARALLEL AVERAGE

double avg_par(vector<int> &arr)
{
    long long sum = sum_par(arr);

    return (double)sum / arr.size();
}

int main()
{
    int n;

    cout << "Enter size of random array : ";
    cin >> n;

    vector<int> arr;

    srand(time(0));

    // RANDOM ARRAY GENERATION

    for (int i = 0; i < n; i++)
    {
        arr.push_back(rand() % 100000);
    }

    cout << "\nGenerated Array:\n";

    // for (int x : arr)
    // {
    //     cout << x << " ";
    // }

    cout << endl;

    // MIN TIMING

    auto min_seq_st = high_resolution_clock::now();

    int seq_min = min_seq(arr);

    auto min_seq_ed = high_resolution_clock::now();

    auto min_par_st = high_resolution_clock::now();

    int par_min = min_par(arr);

    auto min_par_ed = high_resolution_clock::now();

    // MAX TIMING

    auto max_seq_st = high_resolution_clock::now();

    int seq_max = max_seq(arr);

    auto max_seq_ed = high_resolution_clock::now();

    auto max_par_st = high_resolution_clock::now();

    int par_max = max_par(arr);

    auto max_par_ed = high_resolution_clock::now();

    // SUM TIMING

    auto sum_seq_st = high_resolution_clock::now();

    long long seq_sum = sum_seq(arr);

    auto sum_seq_ed = high_resolution_clock::now();

    auto sum_par_st = high_resolution_clock::now();

    long long par_sum = sum_par(arr);

    auto sum_par_ed = high_resolution_clock::now();

    // AVERAGE TIMING

    auto avg_seq_st = high_resolution_clock::now();

    double seq_avg = avg_seq(arr);

    auto avg_seq_ed = high_resolution_clock::now();

    auto avg_par_st = high_resolution_clock::now();

    double par_avg = avg_par(arr);

    auto avg_par_ed = high_resolution_clock::now();

    // OUTPUT

    cout << "\n===== RESULTS =====\n";

    cout << "\nSequential Min : " << seq_min;
    cout << "\nParallel Min   : " << par_min;

    cout << "\n\nSequential Max : " << seq_max;
    cout << "\nParallel Max   : " << par_max;

    cout << "\n\nSequential Sum : " << seq_sum;
    cout << "\nParallel Sum   : " << par_sum;

    cout << "\n\nSequential Avg : " << seq_avg;
    cout << "\nParallel Avg   : " << par_avg;

    // TIME COMPARISON

    cout << "\n\n===== EXECUTION TIME =====\n";

    cout << "\nSequential Min Time : "
         << duration_cast<microseconds>(
                min_seq_ed - min_seq_st).count()
         << " microseconds";

    cout << "\nParallel Min Time   : "
         << duration_cast<microseconds>(
                min_par_ed - min_par_st).count()
         << " microseconds";

    cout << "\n\nSequential Max Time : "
         << duration_cast<microseconds>(
                max_seq_ed - max_seq_st).count()
         << " microseconds";

    cout << "\nParallel Max Time   : "
         << duration_cast<microseconds>(
                max_par_ed - max_par_st).count()
         << " microseconds";

    cout << "\n\nSequential Sum Time : "
         << duration_cast<microseconds>(
                sum_seq_ed - sum_seq_st).count()
         << " microseconds";

    cout << "\nParallel Sum Time   : "
         << duration_cast<microseconds>(
                sum_par_ed - sum_par_st).count()
         << " microseconds";

    cout << "\n\nSequential Avg Time : "
         << duration_cast<microseconds>(
                avg_seq_ed - avg_seq_st).count()
         << " microseconds";

    cout << "\nParallel Avg Time   : "
         << duration_cast<microseconds>(
                avg_par_ed - avg_par_st).count()
         << " microseconds";

    cout << endl;

    return 0;
}

// g++ -fopenmp minmax.cpp -o minmax
// ./minmax

//OMP_NUM_THREADS=4 ./minmax