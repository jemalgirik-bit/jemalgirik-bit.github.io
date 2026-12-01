/************************************************************
 CMP2003 - Data Structures
 LAB 9 - Sorting

 Build & run:
 g++ -Wall --std=c++17 MainProgram.cpp -o main && ./main
************************************************************/

#include <iostream>
#include <string>
#include <stdexcept>
#include <chrono>

using namespace std;

// ==========================================================
// GIVEN HELPERS
// ==========================================================

void swapItems(int list[], int i, int j)
{
    int temp = list[i];
    list[i] = list[j];
    list[j] = temp;
}

void printList(const int list[], int length)
{
    cout << "{";

    for (int i = 0; i < length; i++)
    {
        if (i > 0)
            cout << ", ";

        cout << list[i];
    }

    cout << "}" << endl;
}

// ==========================================================
// PART A - SIMPLE SORTS
// ==========================================================

// Q1 - Selection sort
void selectionSort(int list[], int length)
{
    for (int i = 0; i < length - 1; i++)
    {
        int smallest = i;

        for (int j = i + 1; j < length; j++)
        {
            if (list[j] < list[smallest])
            {
                smallest = j;
            }
        }

        swapItems(list, i, smallest);
    }
}

// Q2 - Insertion sort
void insertionSort(int list[], int length)
{
    for (int i = 1; i < length; i++)
    {
        int key = list[i];
        int j = i - 1;

        while (j >= 0 && list[j] > key)
        {
            list[j + 1] = list[j];
            j--;
        }

        list[j + 1] = key;
    }
}

// ==========================================================
// PART B - FAST SORTS
// ==========================================================

// Q3 - Merge two sorted halves
void merge(int list[], int first, int mid, int last)
{
    int size = last - first + 1;
    int* temp = new int[size];

    int i = first;
    int j = mid + 1;
    int k = 0;

    while (i <= mid && j <= last)
    {
        if (list[i] <= list[j])
        {
            temp[k] = list[i];
            i++;
        }
        else
        {
            temp[k] = list[j];
            j++;
        }

        k++;
    }

    while (i <= mid)
    {
        temp[k] = list[i];
        i++;
        k++;
    }

    while (j <= last)
    {
        temp[k] = list[j];
        j++;
        k++;
    }

    for (k = 0; k < size; k++)
    {
        list[first + k] = temp[k];
    }

    delete[] temp;
}

// Given: recursive merge sort
void mergeSort(int list[], int first, int last)
{
    if (first >= last)
        return;

    int mid = (first + last) / 2;

    mergeSort(list, first, mid);
    mergeSort(list, mid + 1, last);

    merge(list, first, mid, last);
}

void mergeSort(int list[], int length)
{
    mergeSort(list, 0, length - 1);
}

// Q4 - Partition using the last item as pivot
int partition(int list[], int first, int last)
{
    int pivot = list[last];
    int i = first - 1;

    for (int j = first; j < last; j++)
    {
        if (list[j] <= pivot)
        {
            i++;
            swapItems(list, i, j);
        }
    }

    swapItems(list, i + 1, last);

    return i + 1;
}

// Given: recursive quick sort
void quickSort(int list[], int first, int last)
{
    if (first >= last)
        return;

    int p = partition(list, first, last);

    quickSort(list, first, p - 1);
    quickSort(list, p + 1, last);
}

void quickSort(int list[], int length)
{
    quickSort(list, 0, length - 1);
}

// ==========================================================
// EXAMPLE MAIN
// ==========================================================

#ifndef AUTOGRADING

static void fillRandom(int list[], int length, unsigned seed)
{
    for (int i = 0; i < length; i++)
    {
        seed = seed * 1103515245u + 12345u;
        list[i] = (int)((seed / 65536u) % 100000u);
    }
}

static bool isSorted(const int list[], int length)
{
    for (int i = 1; i < length; i++)
    {
        if (list[i - 1] > list[i])
            return false;
    }

    return true;
}

static void demo(const char* name,
                 void (*sortFunction)(int[], int))
{
    int list[] = {29, 10, 14, 37, 13, 5, 22, 10};
    const int n = 8;

    cout << name << endl;

    cout << "  before: ";
    printList(list, n);

    try
    {
        sortFunction(list, n);

        cout << "  after : ";
        printList(list, n);
    }
    catch (const exception& e)
    {
        cout << "  " << e.what() << endl;
    }
}

static void timeIt(const char* name,
                   void (*sortFunction)(int[], int))
{
    const int N = 20000;
    int* list = new int[N];

    fillRandom(list, N, 2024);

    cout << "  " << name << ": ";

    try
    {
        auto start = chrono::steady_clock::now();

        sortFunction(list, N);

        auto stop = chrono::steady_clock::now();

        long ms = (long)chrono::duration_cast<
            chrono::milliseconds>(stop - start).count();

        cout << ms << " ms   (sorted: "
             << (isSorted(list, N) ? "yes" : "NO")
             << ")" << endl;
    }
    catch (const exception& e)
    {
        cout << e.what() << endl;
    }

    delete[] list;
}

int main()
{
    cout << "=== Q1-Q2: simple sorts on a small list ==="
         << endl;

    demo("selectionSort", selectionSort);
    demo("insertionSort", insertionSort);

    cout << "\n=== Q3: merge two sorted halves ==="
         << endl;

    try
    {
        int a[] = {2, 8, 15, 3, 9, 20};

        cout << "before (halves {2, 8, 15} and {3, 9, 20}): ";
        printList(a, 6);

        merge(a, 0, 2, 5);

        cout << "after merge(a, 0, 2, 5)                  : ";
        printList(a, 6);

        int b[] = {29, 10, 14, 37, 13, 5, 22, 10};

        mergeSort(b, 8);

        cout << "mergeSort of {29, 10, 14, 37, 13, 5, 22, 10}: ";
        printList(b, 8);
    }
    catch (const exception& e)
    {
        cout << e.what() << endl;
    }

    cout << "\n=== Q4: partition around the last item ==="
         << endl;

    try
    {
        int p[] = {8, 3, 9, 1, 7, 5};

        cout << "before (pivot = 5): ";
        printList(p, 6);

        int where = partition(p, 0, 5);

        cout << "after partition   : ";
        printList(p, 6);

        cout << "the pivot is at index "
             << where << endl;

        int q[] = {29, 10, 14, 37, 13, 5, 22, 10};

        quickSort(q, 8);

        cout << "quickSort of {29, 10, 14, 37, 13, 5, 22, 10}: ";
        printList(q, 8);
    }
    catch (const exception& e)
    {
        cout << e.what() << endl;
    }

    cout << "\n=== Speed: 20000 random numbers "
         << "(your times will differ) ===" << endl;

    timeIt("selectionSort", selectionSort);
    timeIt("insertionSort", insertionSort);
    timeIt("mergeSort    ", mergeSort);
    timeIt("quickSort    ", quickSort);

    cout << "\n=== DONE ===  (push to GitHub to see your score)"
         << endl;

    return 0;
}

#endif
