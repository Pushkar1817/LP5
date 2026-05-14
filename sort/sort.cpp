#include <iostream>
#include <vector>
#include <omp.h>
#include <chrono>

using namespace std;
using namespace chrono;

class Sort {

private:
    int n;
    vector<int> arr;

public:

    Sort(int n) {

        this->n = n;

        arr.resize(n);

        cout << "Enter array elements:\n";

        for (int i = 0; i < n; i++) {

            cin >> arr[i];
        }
    }

    Sort(vector<int> temp) {

        arr = temp;

        n = arr.size();
    }

    // DISPLAY
    

    void display(vector<int>& temp) {

        for (int i = 0; i < n; i++) {

            cout << temp[i] << " ";
        }

        cout << endl;
    }

    // SEQUENTIAL BUBBLE SORT

    void sequentialBubbleSort() {

        vector<int> temp = arr;

        for (int i = 0; i < n; i++) {

            for (int j = 0; j < n - i - 1; j++) {

                if (temp[j] > temp[j + 1]) {

                    swap(temp[j], temp[j + 1]);
                }
            }
        }

        // cout << "\nSequential Bubble Sort : ";
        // display(temp);
    }

    // PARALLEL BUBBLE SORT

    void parallelBubbleSort() {

        vector<int> temp = arr;

        for (int i = 0; i < n; i++) {

            #pragma omp parallel for
            for (int j = (i % 2); j < n - 1; j += 2) {

                if (temp[j] > temp[j + 1]) {

                    swap(temp[j], temp[j + 1]);
                }
            }
        }

        // cout << "\nParallel Bubble Sort : ";
        // display(temp);
    }

    // MERGE FUNCTION

    void merge(vector<int>& temp,
               int left,
               int mid,
               int right) {

        vector<int> merged;

        int i = left;
        int j = mid + 1;

        while (i <= mid && j <= right) {

            if (temp[i] <= temp[j]) {

                merged.push_back(temp[i]);
                i++;
            }
            else {

                merged.push_back(temp[j]);
                j++;
            }
        }

        while (i <= mid) {

            merged.push_back(temp[i]);
            i++;
        }

        while (j <= right) {

            merged.push_back(temp[j]);
            j++;
        }

        for (int k = 0; k < merged.size(); k++) {

            temp[left + k] = merged[k];
        }
    }

    // SEQUENTIAL MERGE SORT

    void mergeSortSequentialUtil(vector<int>& temp,
                                 int left,
                                 int right) {

        if (left >= right)
            return;

        int mid = left + (right - left) / 2;

        mergeSortSequentialUtil(temp, left, mid);

        mergeSortSequentialUtil(temp, mid + 1, right);

        merge(temp, left, mid, right);
    }

    void sequentialMergeSort() {

        vector<int> temp = arr;

        mergeSortSequentialUtil(temp, 0, n - 1);

        // cout << "\nSequential Merge Sort : ";
        // display(temp);
    }

    // PARALLEL MERGE SORT

    void mergeSortParallelUtil(vector<int>& temp,
                               int left,
                               int right) {

        if (left >= right)
            return;

        if (right - left < 1000) {

            mergeSortSequentialUtil(temp, left, right);
            return;
        }

        int mid = left + (right - left) / 2;

        #pragma omp task shared(temp)
        mergeSortParallelUtil(temp, left, mid);

        #pragma omp task shared(temp)
        mergeSortParallelUtil(temp, mid + 1, right);

        #pragma omp taskwait
        merge(temp, left, mid, right);
    }

    void parallelMergeSort() {

        vector<int> temp = arr;

        #pragma omp parallel
        {
            #pragma omp single
            {
                mergeSortParallelUtil(temp, 0, n - 1);
            }
        }

        // cout << "\nParallel Merge Sort : ";
        // display(temp);
    }
};

int main() {

    int n;

    cout << "Enter size of random array : ";
    cin >> n;

    // RANDOM ARRAY CREATION

    vector<int> randomArray;

    srand(time(0));

    for (int i = 0; i < n; i++) {

        randomArray.push_back(rand() % 10000);
    }

    // cout << "\nGenerated Random Array : ";

    // for (int x : randomArray) {

    //     cout << x << " ";
    // }

    cout << endl;

    Sort s(randomArray);

    // BUBBLE SORT TIMING

    auto seq_bubble_st = high_resolution_clock::now();

    s.sequentialBubbleSort();

    auto seq_bubble_ed = high_resolution_clock::now();

    auto par_bubble_st = high_resolution_clock::now();

    s.parallelBubbleSort();

    auto par_bubble_ed = high_resolution_clock::now();

    // MERGE SORT TIMING

    auto seq_merge_st = high_resolution_clock::now();

    s.sequentialMergeSort();

    auto seq_merge_ed = high_resolution_clock::now();

    auto par_merge_st = high_resolution_clock::now();

    s.parallelMergeSort();

    auto par_merge_ed = high_resolution_clock::now();

    cout << "\n===== Execution Time Comparison =====\n";

    cout << "\nSequential Bubble Sort Time : "
         << duration_cast<microseconds>(
                seq_bubble_ed - seq_bubble_st).count()
         << " microseconds";

    cout << "\nParallel Bubble Sort Time   : "
         << duration_cast<microseconds>(
                par_bubble_ed - par_bubble_st).count()
         << " microseconds";

    cout << "\nSequential Merge Sort Time  : "
         << duration_cast<microseconds>(
                seq_merge_ed - seq_merge_st).count()
         << " microseconds";

    cout << "\nParallel Merge Sort Time    : "
         << duration_cast<microseconds>(
                par_merge_ed - par_merge_st).count()
         << " microseconds";

    cout << endl;

    return 0;
}


// g++ -O2 -fopenmp sort.cpp -o sort
// ./sort
// OMP_NUM_THREADS=4 ./sort