#include <iostream>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <fstream>
#include <string>

using namespace std;
typedef long long ll;

class SortingVisualizer
{
private:
    ll comparisons;
    ll swaps;

public:
    SortingVisualizer() : comparisons(0), swaps(0) {}

    void resetCounters()
    {
        comparisons = 0;
        swaps = 0;
    }

    void storeResult(string algo, ll n, double time_taken)
    {
        ofstream file("store.csv", ios::app);
        file << algo << "," << n << "," << comparisons << "," << swaps << "," << time_taken << "\n";
        file.close();
    }


    void bubbleSort(vector<ll> arr)
    {
        resetCounters();
        clock_t start = clock();

        ll n = arr.size();
        for (ll i = 0; i < n - 1; i++)
            for (ll j = 0; j < n - i - 1; j++)
            {
                comparisons++;
                if (arr[j] > arr[j + 1])
                {
                    swap(arr[j], arr[j + 1]);
                    swaps++;
                }
            }

               double time_taken = double(clock() - start) * 1000 / CLOCKS_PER_SEC;
        cout << "\nBubble Sort:\n";
        cout << "Comparisons: " << comparisons << endl;
        cout << "Swaps: " << swaps << endl;
        cout << "Time (ms): " << time_taken << endl;
        storeResult("Bubble", n, time_taken);
    }

    void selectionSort(vector<ll> arr)
    {
        resetCounters();
        clock_t start = clock();

        ll n = arr.size();
        for (ll i = 0; i < n - 1; i++)
        {
            ll minIdx = i;
            for (ll j = i + 1; j < n; j++)
            {
                comparisons++;
                if (arr[j] < arr[minIdx])
                    minIdx = j;
            }
            if (minIdx != i)
            {
                swap(arr[i], arr[minIdx]);
                swaps++;
            }
        }

        double time_taken = double(clock() - start) * 1000 / CLOCKS_PER_SEC;
        cout << "\nSelection Sort:\n";
        cout << "Comparisons: " << comparisons << endl;
        cout << "Swaps: " << swaps << endl;
        cout << "Time (ms): " << time_taken << endl;
        storeResult("Selection", n, time_taken);
    }

    void insertionSort(vector<ll> arr)
    {
        resetCounters();
        clock_t start = clock();

        ll n = arr.size();
        for (ll i = 1; i < n; i++)
        {
            ll key = arr[i];
            ll j = i - 1;

            while (j >= 0 && arr[j] > key)
            {
                comparisons++;
                arr[j + 1] = arr[j];
                swaps++;
                j--;
            }
            comparisons++;
            arr[j + 1] = key;
        }

        double time_taken = double(clock() - start) * 1000 / CLOCKS_PER_SEC;
        cout << "\nInsertion Sort:\n";
        cout << "Comparisons: " << comparisons << endl;
        cout << "Swaps: " << swaps << endl;
        cout << "Time (ms): " << time_taken << endl;
        storeResult("Insertion", n, time_taken);
    }

    void merge(vector<ll> &arr, ll l, ll m, ll r)
    {
        ll n1 = m - l + 1;
        ll n2 = r - m;

        vector<ll> L(n1), R(n2);

        for (ll i = 0; i < n1; i++)
            L[i] = arr[l + i];
        for (ll j = 0; j < n2; j++)
            R[j] = arr[m + 1 + j];

        ll i = 0, j = 0, k = l;

        while (i < n1 && j < n2)
        {
            comparisons++;
            if (L[i] <= R[j])
            {
                arr[k++] = L[i++];
            }
            else
            {
                arr[k++] = R[j++];
            }
            swaps++;
        }

        while (i < n1)
        {
            arr[k++] = L[i++];
            swaps++;
        }

        while (j < n2)
        {
            arr[k++] = R[j++];
            swaps++;
        }
    }

    void mergeSortHelper(vector<ll> &arr, ll l, ll r)
    {
        if (l < r)
        {
            ll m = l + (r - l) / 2;
            mergeSortHelper(arr, l, m);
            mergeSortHelper(arr, m + 1, r);
            merge(arr, l, m, r);
        }
    }

    void mergeSort(vector<ll> arr)
    {
        resetCounters();
        clock_t start = clock();

        mergeSortHelper(arr, 0, arr.size() - 1);

        double time_taken = double(clock() - start) * 1000 / CLOCKS_PER_SEC;

        cout << "\nMerge Sort:\n";
        cout << "Comparisons: " << comparisons << endl;
        cout << "Swaps: " << swaps << endl;
        cout << "Time (ms): " << time_taken << endl;

        storeResult("Merge", arr.size(), time_taken);
    }


    void heapify(vector<ll> &arr, ll n, ll i)
    {
        ll largest = i;
        ll left = 2 * i + 1;
        ll right = 2 * i + 2;

        if (left < n)
        {
            comparisons++;
            if (arr[left] > arr[largest])
                largest = left;
        }

        if (right < n)
        {
            comparisons++;
            if (arr[right] > arr[largest])
                largest = right;
        }

        if (largest != i)
        {
            swap(arr[i], arr[largest]);
            swaps++;
            heapify(arr, n, largest);
        }
    }

    void heapSort(vector<ll> arr)
    {
        resetCounters();
        clock_t start = clock();

        ll n = arr.size();

        for (ll i = n / 2 - 1; i >= 0; i--)
            heapify(arr, n, i);

        for (ll i = n - 1; i > 0; i--)
        {
            swap(arr[0], arr[i]);
            swaps++;
            heapify(arr, i, 0);
        }

        double time_taken = double(clock() - start) * 1000 / CLOCKS_PER_SEC;

        cout << "\nHeap Sort:\n";
        cout << "Comparisons: " << comparisons << endl;
        cout << "Swaps: " << swaps << endl;
        cout << "Time (ms): " << time_taken << endl;

        storeResult("Heap", n, time_taken);
    }
};

int main()
{

    ofstream header("store.csv");
    header << "Algorithm,ArraySize,Comparisons,Swaps,Time(ms)\n";
    header.close();

    SortingVisualizer sorter;

    char choice = 'y';

    while (choice == 'y' || choice == 'Y')
    {
        ll n;
        cout << "Enter array size: ";
        cin >> n;

        vector<ll> data(n);
        srand(time(0));

        for (ll i = 0; i < n; i++)
            data[i] = rand() % 10000;

        sorter.bubbleSort(data);
        sorter.selectionSort(data);
        sorter.insertionSort(data);
        sorter.mergeSort(data);
        sorter.heapSort(data);

        cout << "Add another data point? (y/n): ";
        cin >> choice;
    }
    return 0;
}

    // cout << "\nData saved to store.csv\n";
    // cout << "Now run: python plot.py\n";

//     return 0;
// }